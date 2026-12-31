#!/usr/bin/env python3
"""ee-gcc 2.96 driver replacement for matching decompilation of God Hand.

The SCE PS2 SDK 3.0.20 ``ee-gcc`` driver shipped in
``decompme/compilers / ee-gcc2.96.tar.xz`` segfaults on this host's kernel
during its fork+exec to ``cc1``.  The crash happens inside the forked child
*before* ``execve("cc1", …)`` is called, so the parent driver mis-reports it
as "Internal error: Segmentation fault (program cc1)".

The fix is to invoke the sub-binaries directly:

    cpp0  → preprocesses .c/.cc into .i  (preserves comments and #line info)
    cc1   → compiles .i into .s          (cc1 for C, cc1plus for C++)
    ee-as → assembles .s into .o         (SCE EE assembler, produces eabi64)

This script mirrors a small subset of the ``gcc`` command-line interface,
sufficient for the matching-decomp build:

    ee-cc-wrap.py [-x c|c++] -c [-o OUT.o] [-O0|-O2|...] [-g] [-G N]
                  [-Dname[=val]]... [-Iincludedir]... [--print-stage]...
                  [--compiler {cygnus-2.96,sn-2.95.3-136}]
                  INPUT.c

If ``--print-stage`` is given, prints the intermediate file paths instead of
deleting them — handy when diffing assembly during matching work.

``--compiler`` selects which cc1 frontend is invoked.
Default = ``cygnus-2.96`` (this wrapper's native path, back-compat with
every existing TU).  ``sn-2.95.3-136`` re-execs ``scripts/sn-cc-wrap.py``
with equivalent arguments — the SN ee-gcc cc1 (Win32 PE, runs under
wibo) emits the ``sq`` callee-save shape retail needs for the
``sq``-prologue group.  Both wrappers share
the Cygnus 2.96 cpp0 preprocessor and the Cygnus ee-as 2.10 assembler so
the resulting .o ELF flags (0x20924001, eabi64) match retail regardless
of which cc1 produced the intermediate .s.
"""
from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
COMPILER = ROOT / "compiler" / "linux" / "ee" / "gcc"
GCCLIB_PREFIX = COMPILER / "lib" / "gcc-lib" / "ee" / "2.96-ee-001003-1"

CPP0 = GCCLIB_PREFIX / "cpp0"
CC1 = GCCLIB_PREFIX / "cc1"
CC1PLUS = GCCLIB_PREFIX / "cc1plus"
# Older Sony/Cygnus ee-gcc 2.9-991111-01 cc1 (Linux native).  This is the
# compiler the PS2 SDK used to build its statically-linked newlib: it emits
# 64-bit `sd` callee-saves in 16-byte (quadword) stack slots, the prologue
# shape retail's mprec/dtoa functions need — which neither cygnus-2.96 (sd /
# 8-byte slots) nor SN 2.95.3-136 (sq / 16-byte slots) reproduces.  Shares
# this wrapper's cpp0 + ee-as backends; emits cygnus-style numeric register
# names, so no numerize stage is required (unlike sn-cc-wrap.py).
CC1_991111 = COMPILER / "lib" / "gcc-lib" / "ee" / "2.9-ee-991111-01" / "cc1"
# C++ sibling of CC1_991111 (same archive).  The retail C++ iostream/streambuf/
# filebuf runtime carries the same sd-in-16-byte-slot prologue as the newlib C
# group, so its cc1plus is the correct-lineage C++ compiler (cygnus-2.96 cc1plus
# emits sd/8-byte slots, SN cc1plus emits sq/16-byte — both wrong shape).
CC1PLUS_991111 = COMPILER / "lib" / "gcc-lib" / "ee" / "2.9-ee-991111-01" / "cc1plus"
# Sibling-lineage variant cc1s (decompme/compilers release bucket). Same
# cpp0 + ee-as backends as the three primary compilers; only the cc1 stage
# differs. Used to screen scheduler/reg-alloc near-miss ties that resist
# all three primaries — the retail build may have used a sibling SN BUILD
# or ee-2.9 snapshot. Keys map to a gcc-lib dir holding cc1/cc1plus.
# (2.9-ee-991111-dtls13010's cc1 is a shell shim exec'ing cc1.bin through
# its bundled ld-2.3.6.so; the loader + libc live in gcc/lib/.)
_GCCLIB_EE = COMPILER / "lib" / "gcc-lib" / "ee"
CC1_VARIANT_DIRS = {
    "ee-2.9-990721": _GCCLIB_EE / "2.9-ee-990721",
    "ee-2.9-991111-plain": _GCCLIB_EE / "2.9-ee-991111",
    "ee-2.9-991111a": _GCCLIB_EE / "2.9-ee-991111a",
    "ee-2.9-991111-dtls": _GCCLIB_EE / "2.9-ee-991111-dtls13010",
    "ee-3.2-030926": _GCCLIB_EE / "3.2-ee-030926",
    "ee-3.2-040921": _GCCLIB_EE / "3.2-ee-040921",
}
# SN sibling builds (Win32 PE, run via wibo like sn-2.95.3-136). Values are
# the gcc-lib dir names under compiler/windows/ee/gcc/lib/gcc-lib/ee/;
# forwarded to sn-cc-wrap.py via the GH_SN_GCCLIB environment variable.
SN_VARIANT_DIRS = {
    "sn-2.95.3-114": "2.95.3-sn-114",
    "sn-2.95.3-107": "2.95.3-sn-107",
    "sn-2.95.2-273a": "2.95.2-sn-273a",
    "sn-2.95.2-274": "2.95.2-sn-274",
}
# gcc 2.9-lineage cc1s all predate -freorder-blocks (exit 33 "Invalid
# option"); the flag must be dropped for every member, exactly as the
# primary ee-2.9-991111 path already does. gcc 3.2 accepts the flag.
_NO_FREORDER_COMPILERS = frozenset(
    {"ee-2.9-991111"} | {k for k in CC1_VARIANT_DIRS if k.startswith("ee-2.9-")}
)
EE_AS = COMPILER / "bin" / "ee-as"
EE_DVP_AS = COMPILER / "bin" / "ee-dvp-as"

# SN Systems' PS2 EE assembler (Win32 PE, run under wibo like the SN cc1.exe
# builds).  Reached only by `--assembler sn` / compile_units[].as == "sn".
# 2.95.3-sn-114/ps2eeas.exe is behaviourally identical on every probe run against
# it (dli expansion, section bytes, e_flags — notes/110), so this is pinned
# rather than configurable: one assembler binary, one answer.
WIBO = ROOT / "tools" / "wibo"
PS2EEAS = (ROOT / "compiler" / "windows" / "ee" / "gcc" / "lib" / "gcc-lib" /
           "ee" / "2.95.2-sn-273a" / "ps2eeas.exe")

# Capture the cwd at import time.  compile.py invokes us with cwd=repo root,
# which is splat's `base_path` — the directory that splat's auto-generated
# `.include "include/<file>.inc"` paths in `include/include_asm.h` are
# resolved relative to.  We pass this as an -I to ee-as below so its
# `.include` resolver finds those files even though we run ee-as from a
# tempdir (for `.mdebug` determinism).  Doing it here, before any tempdir
# chdir, keeps the value stable regardless of subprocess plumbing.
LAUNCH_CWD = Path.cwd().resolve()

# Match the predefined macros the original SCE ee-gcc driver passes to cc1.
# Sourced from `ee-gcc -v -c trivial.c` on this very host before the driver
# crashed; verified with `cpp0 -dM -E /dev/null`.
SCE_EE_PREDEFINES = [
    "-D__GNUC__=2",
    "-D__GNUC_MINOR__=96",
    "-D__GNUC_PATCHLEVEL__=0",
    "-Dmips",
    "-DMIPSEL",
    "-DR5900",
    "-D_mips",
    "-D_MIPSEL",
    "-D_R5900",
    "-D__ee__",
    "-D__mips__",
    "-D__MIPSEL__",
    "-D__R5900__",
    "-D__mips",
    "-D__MIPSEL",
    "-D__R5900",
    "-D__LANGUAGE_C",
    "-D_LANGUAGE_C",
    "-DLANGUAGE_C",
    "-D__SIZE_TYPE__= unsigned int",
    "-D__PTRDIFF_TYPE__= int",
    "-D__LONG_MAX__=9223372036854775807L",
    "-U__mips",
    "-D__mips=3",
    "-D__mips64",
    "-D__mips_eabi",
    "-D__mips_single_float",
]


def die(msg: str, code: int = 1) -> None:
    print(f"ee-cc-wrap: {msg}", file=sys.stderr)
    sys.exit(code)


_HAZARD_FP_CMP_RE = re.compile(r"^\s*c\.[a-z]+\.[sd]\b")
# The `libm` rule's two halves (see _FP_RULE_LIBM).  An `mfc1` naming the FPR
# an FP->integer convert just wrote is the only producer/consumer pair retail's
# libm objects pad; `mfc1` after an FP *arithmetic* op is NOT padded there.
_HAZARD_MFC1_RE = re.compile(r"^\s*d?mfc1\s+\$\w+\s*,\s*(\$f\d+)\b")
_HAZARD_FTOI_RE = re.compile(
    r"^\s*(?:cvt|trunc|round|ceil|floor)\.w\.[sd]\s+(\$f\d+)\b")


def _is_ee_fp_hazard_producer(line: str) -> bool:
    """True if *line* is an EE FP op whose result a following op stalls on.

    Two R5900 hazards need a nop that cc1 only emits as a commented ``#nop``:
    a GPR->COP1 move (``mtc1``/``ctc1``) feeding an FP op, and an FP compare
    (``c.<cond>.s``) feeding a ``bc1*`` branch.  FP *loads* (lwc1/l.s) and
    integer loads interlock on the R5900, so their ``#nop`` hints are NOT
    materialised (retail didn't) — restricting to these two producers keeps
    every already-matched function byte-identical.
    """
    op = line.strip()
    return op.startswith(("mtc1", "ctc1", "li.s", "li.d")) or bool(_HAZARD_FP_CMP_RE.match(line))


_HAZARD_BC1_RE = re.compile(r"^\s*bc1[tf]l?\b")


_SET_REORDER_RE = re.compile(r"^\s*\.set\s+(no)?reorder\b")


def _compare_branch_slot(lines, i):
    """Delay-slot state of the ``bc1*`` that consumes the compare at *i*.

    Returns ``"full"``, ``"empty"``, or ``None`` when no ``bc1*`` follows the
    compare immediately (an intervening real instruction -- a nop this pass
    already materialised included -- gives ``None``).

    THE STAGE THIS READS IS ee-as, NOT the pre-assembly ``.s``.  That
    distinction is the whole fix: cc1 emits a branch in one of two forms and
    only one of them shows its delay slot in the ``.s`` at all.

      * FENCED -- ``.set noreorder`` before the branch.  cc1 filled the slot
        itself, so the next real line IS the slot: a ``nop`` there is an EMPTY
        slot, anything else is a FULL one.
      * REORDER -- a bare ``bc1*`` with no fence.  The slot is not in the
        ``.s``.  ee-as fills it, and the only instruction it may hoist is the
        one immediately BEFORE the branch -- the compare itself, or this pass's
        own hazard pad.  Neither can move, because the compare writes the
        condition code the branch reads, so ee-as emits a nop and the slot is
        EMPTY.

    Measured 2026-09-07 by assembling all three shapes with the tracked ee-as
    2.10.  Unfenced ``c.eq.s / nop / bc1t / mov.s`` assembles to ``c.eq.s /
    nop / bc1t / nop / mov.s`` -- ee-as inserted the slot nop and did NOT hoist
    the ``mov.s``.  The same input fenced assembles to ``c.eq.s / nop / bc1t /
    mov.s``.  Unfenced with no pad at all assembles to ``c.eq.s / bc1t / nop /
    mov.s``: ee-as adds no hazard nop of its own either.

    The predicates below read this state.  Before 2026-09-07 both walked the
    raw ``.s`` looking for a literal ``nop`` two real lines on, which under
    every installed cc1 is the fall-through instruction and never the slot.
    ``_libm_compare_slot_is_empty`` could therefore never fire and
    ``_compare_slot_is_full``, its complement, fired at every pair.

    SCOPE of the rule these serve, unchanged by the fix. A full decode of all
    3,212 `c.<cond>.[sd]` sites in retail says the empty-slot predicate holds
    27 of 27 inside 0x3A0000-0x3B0000 and FAILS 388 times outside it -- 368
    game-code sites are padded with an empty slot, across 172 functions. And
    2,673 of 2,693 full-slot pairs ARE padded, so dropping that pad globally
    would delete a real word at every one. Both stay per-TU opt-in.
    """
    reorder = True
    seen_branch = False
    for ln in lines[i + 1:]:
        s = ln.strip()
        if not s:
            continue
        if s.startswith("."):
            m = _SET_REORDER_RE.match(s)
            if m:
                reorder = m.group(1) is None
            continue
        if s.startswith("#") or s.endswith(":"):
            continue
        if not seen_branch:
            if not _HAZARD_BC1_RE.match(s):
                return None
            seen_branch = True
            if reorder:
                # ee-as owns the slot and can only fill it with a nop.
                return "empty"
            continue
        return "empty" if s == "nop" else "full"
    return None


def _libm_compare_slot_is_empty(lines, i) -> bool:
    """True if the `bc1*` consuming this compare gets an EMPTY delay slot.

    Retail's libm objects pad a `c.<cond>.s` -> `bc1*` pair only when the branch
    delay slot holds real work. With an EMPTY slot they carry the nop IN the slot
    and none before the branch: `c.eq.s / bc1t / nop` is three words, and
    `c.eq.s / nop / bc1t / nop` is four.  See :func:`_compare_branch_slot` for
    which stage decides that and why the pre-assembly text cannot.
    """
    return _compare_branch_slot(lines, i) == "empty"


def _compare_slot_is_full(lines, i) -> bool:
    """True if the `bc1*` consuming this compare gets a NON-empty delay slot.

    The complement of :func:`_libm_compare_slot_is_empty`, and NOT its negation:
    this one also requires that a `bc1*` actually follows.  A `c.<cond>.s` whose
    next instruction is something else returns False from both.

    The twenty sites it was measured on sit in EIGHT functions, none of which
    mixes the two forms:

        func_0032A1B0 2  func_0032DD70 1  ADX_GetCoefficient 3  func_00343C18 1
        SFTIM_IsExecTime 1  sftim_IsGrExecTime 4  CFT_MakeArgb8888Alp3110Tbl 4  CFT_MakeArgb8888Alp3211Tbl 4

    Census: `.scratch/decomp-velocity/findings/wave-2026-08-31/cmpfull_census.py`.
    """
    return _compare_branch_slot(lines, i) == "full"


def _materialize_hazard_nops(s_path: Path, rules=None) -> None:
    """Turn cc1's commented ``#nop`` EE FP hazard hints into real nops.

    The EE cc1 (cygnus-2.96, sn-2.95.3-136, 2.9-991111) emits a bare ``#nop``
    comment wherever the pipeline needs a stall but defers materialisation to a
    reorder-capable assembler.  Our ee-as does not reorder, so the nop is lost
    — fine for everything except functions with a real mtc1->FPU or
    FP-compare->branch hazard (currently left as INCLUDE_ASM).  We uncomment
    only the ``#nop`` whose *preceding* instruction is one of those two EE FP
    hazard producers, reproducing retail's nops without touching anything else.

    ``rules`` is the parsed ``--fp-hazard-rules`` set, or ``None`` for a TU
    that did not opt in.  Only ``libm`` changes this pass; see _FP_RULE_LIBM.
    """
    text = s_path.read_text()
    if "#nop" not in text:
        return
    libm = rules is not None and any(r in rules
                                     for r in _FP_RULES_LIBM_ANY)
    # The FTOI half is `libm` ONLY. `libm-mtc1` is the same rule without it:
    # a convert feeding an adjacent `mfc1` is padded at 3 of the 419 sites in
    # the whole binary and 3 of the 9 inside 0x3A0000-0x3B0000, and those three
    # are exactly the three landed TUs. It is a per-OBJECT policy, not an
    # archive one -- see the _FP_RULE_LIBM_MTC1 note.
    libm_ftoi = rules is not None and _FP_RULE_LIBM in rules
    cmpfull = rules is not None and _FP_RULE_CMPFULL in rules
    lines = text.split("\n")
    out = []
    last_instr = None
    mfc1_pend = False
    for _i, line in enumerate(lines):
        stripped = line.strip()
        if stripped == "#nop" and last_instr is not None:
            if _is_ee_fp_hazard_producer(last_instr):
                if (libm and _HAZARD_FP_CMP_RE.match(last_instr)
                        and _libm_compare_slot_is_empty(lines, _i)):
                    # libm, empty slot: retail carries the nop IN the slot.
                    last_instr = None
                    continue
                if (cmpfull and _HAZARD_FP_CMP_RE.match(last_instr)
                        and _compare_slot_is_full(lines, _i)):
                    # cmpfull: retail does NOT pad a compare whose branch slot
                    # holds real work. Eight functions, twenty sites, none mixed.
                    last_instr = None
                    continue
                if libm and not _HAZARD_FP_CMP_RE.match(last_instr):
                    # libm: drop the FIRST nop after the mtc1 family.  Setting
                    # last_instr to None keeps a following nop -- the div.s
                    # template pad -- which retail carries.
                    last_instr = None
                    continue
                out.append("\tnop")
                continue
            if mfc1_pend:
                out.append("\tnop")
                mfc1_pend = False
                continue
        out.append(line)
        if stripped and not stripped.startswith((".", "#")) \
                and not stripped.endswith(":"):
            m = _HAZARD_MFC1_RE.match(line)
            p = _HAZARD_FTOI_RE.match(last_instr) if (libm_ftoi and last_instr) else None
            mfc1_pend = bool(m and p and m.group(1) == p.group(1))
            last_instr = line
    s_path.write_text("\n".join(out))


# --- Opt-in EE FP hazard-nop INSERTER (--fp-hazard-nops) ---------------------
# Twin of the helper in sn-cc-wrap.py; the two must agree byte-for-byte so the
# same source matches under either cc1 frontend.  Unlike _materialize_hazard_nops
# (which only uncomments a #nop cc1 already placed), this pass INSERTS the nops
# our cc1 frontends omit entirely, for a TU that opted in.  See
# .private/tests/test_fp_hazard_insert.py for the full spec.
_FPR_RE = re.compile(r"\$f\d+")
_MTC1_DEST_RE = re.compile(r"^\s*d?mtc1\s+\$\w+\s*,\s*(\$f\d+)\b")
_CVT_DEST_RE = re.compile(r"^\s*cvt\.[a-z0-9.]+\s+(\$f\d+)\b")
_DIV_SRC_RE = re.compile(r"^\s*div\.[sd]\s+\$f\d+\s*,\s*(\$f\d+)\s*,\s*(\$f\d+)")
# The whole divide class the vendor EE cc1 pads.  The template lives in the cc1
# binary as `%(nop / nop / div.s %0,%1,%2%)`, with the same pair for `sqrt.s`,
# `rsqrt.s %0,%2` and `rsqrt.s %0,%1,%2` (`%(`/`%)` are gcc's MIPS operand codes
# for `.set noreorder`/`.set reorder`).  Single precision ONLY: retail holds 966
# `div.s` and 155 `sqrt.s` sites and ZERO `div.d`/`sqrt.d`, because the R5900
# FPU has no double unit.
_FDIV_CLASS_RE = re.compile(r"^\s*(?:div|sqrt|rsqrt)\.s\b")
# `div`: the same pad, but on `div.s` ALONE. Four functions in 0x156794-0x15A954
# carry a PADDED `div.s` and a BARE `sqrt.s` in one body (5 of the binary's 155
# `sqrt.s` sites), which `fdiv` cannot express. Measured by worker F3 of wave
# 2026-08-18 across 9 installed builds: every one pads both or neither.
_DIV_ONLY_CLASS_RE = re.compile(r"^\s*div\.s\b")
# `sqrt`: the mirror of `div` — the same pad on `sqrt.s`/`rsqrt.s` ALONE.
# Four unmatched functions carry a PADDED `sqrt.s` and a BARE `div.s` in one
# body, which neither `fdiv` (over-pads the divide) nor `div` (under-pads the
# root) can express.  Measured over all 1,121 divide-class sites in
# retail.
_SQRT_ONLY_CLASS_RE = re.compile(r"^\s*(?:sqrt|rsqrt)\.s\b")
# `fpfence`: the FP ARITHMETIC class ee-as will hoist into a delay slot.
# Deliberately excludes the COP1 moves and the FP loads/stores: ee-as already
# refuses to hoist `mtc1` (measured -- retail 0x003A2B84 `mtc1 v1,$f0 / jr ra /
# nop` reproduces with no fence), and an `lwc1` in a delay slot is a legitimate
# retail shape that this must never touch.
_FP_ARITH_RE = re.compile(
    r"^\s*(?:abs|neg|sqrt|rsqrt|mov|cvt|trunc|round|ceil|floor|add|sub|mul"
    r"|div|madd|msub|nmadd|nmsub|max|min|rint)\.[a-z0-9.]+\s")
_FP_CONSUMER_RE = re.compile(
    r"^\s*(abs|neg|sqrt|rsqrt|mov|cvt|trunc|round|ceil|floor"
    r"|add|sub|mul|div|madd|msub|max|min|rint|c)\.[a-z0-9.]*\b(.*)$")
# Every FP-*writing* form our cc1 frontends emit, all of which name the written
# FPR as their first FPR operand (`mtc1 $r,$fN` included).  Deliberately
# conservative — a mnemonic missing here only ever costs Rule B a firing, while
# a wrong entry would fabricate nops, which is the failure this exists to stop.
# Two families are excluded on purpose: `c.<cond>.s` writes only the condition
# flag, and the R5900 accumulator forms (`adda.s`, `suba.s`, `mula.s`,
# `madda.s`, `msuba.s`) take a *source* first — neither carries the literal `.`
# immediately after the mnemonic stem that this pattern demands, so neither can
# match by accident.
_FP_DEST_RE = re.compile(
    r"^\s*(?:"
    r"(?:abs|neg|sqrt|rsqrt|mov|cvt|trunc|round|ceil|floor|add|sub|mul|div"
    r"|madd|msub|nmadd|nmsub|max|min|rint)\.[a-z0-9.]+"
    r"|li?\.[sd]|lwc1|ldc1|lwxc1|ldxc1|d?mtc1"
    r")\s+[^#]*?(\$f\d+)")

# --- rule selection ----------------------------------------------------------
# The two halves of this pass are not the same kind of thing, so they are
# selected separately (`--fp-hazard-rules`):
#
#   mtc1    Rule A.  One nop after `mtc1`/`dmtc1 $r,$fN` whose next real
#           instruction reads $fN.  MECHANICAL, and `ps2eeas.exe` emits exactly
#           this nop by itself — a TU on the `as: "sn"` route may not need it.
#   fdiv    The divide-class pad.  Two nops before EVERY `div.s`, `sqrt.s` and
#           `rsqrt.s`, unconditionally.  This is NOT a hazard predicate: it
#           reproduces a fixed cc1 OUTPUT TEMPLATE that the vendor EE gcc line
#           carries behind the target switch `-mhandle-ee-div-pipeline-bug`
#           (on by default).  The template reads no operand and no producer.
#   div1    The one-nop mirror of `fdiv`: exactly ONE nop before every
#           `div.s`, `sqrt.s` and `rsqrt.s`, on the same instruction class.
#           Retail holds 62 divide-class sites at pad depth 1, and 10 unmatched
#           functions (8,536 B) carry that depth at EVERY one of their sites.
#           A two-nop rule wins on any site it also claims.
#   fdivdep Two nops before a `div.s` UNLESS the previous real instruction in
#           the same block is FP arithmetic (`mov`/`cvt` included) that writes
#           one of the divide's operands; then none.  A label starts a new
#           block, so a divide right after a label is always padded.  It
#           never emits one nop: the 62 retail sites at pad depth 1 are
#           outside it (use `div1` for a TU whose divides all carry one).
#           This is a FIT, NOT THE MECHANISM.  Of retail's 966 `div.s` sites
#           it matches 743 (76.9%) when labels are ignored and 754 (78.1%)
#           with the label rule.  The 780 given in issue #23 does not
#           reproduce.  `fdiv`
#           matches 627 (64.9%).  The bare/padded split by previous
#           instruction is 170/54 for FP arithmetic writing a divide operand
#           and 59/100 for FP arithmetic writing something else.  Of the
#           functions that mix padded and bare divides, it fits every site in
#           18 of 51 (18 of 48 when only two-nop sites count as padded).
#           With `cvtdiv` it pads an exempt divide whose operand a `cvt`
#           produced; with `div1` an exempt divide gets one nop.  Like
#           every named rule it replaces the default `mtc1`+`cvtdiv` set.
#           Opt-in per TU, byte-verified on every TU that selects it.
#   sqrt    The mirror of `div`: the same pad on `sqrt.s`/`rsqrt.s` ALONE, for
#           a TU whose square roots are padded and whose divides are bare.
#   divrun  A run of divides is padded once: a `div.s` whose previous real
#           instruction in the same block is another `div.s` gets none from
#           `fdiv`, `div`, `div1` or `fdivdep`.  It adds no nops of its own and
#           leaves `sqrt.s`/`rsqrt.s` alone, so it is used beside `fdivdep`
#           (and `div1`).  Retail shows it in func_00147C88 (div.s at
#           0x00147D08 padded, 0x00147D0C bare) and in func_002F34B0
#           (0x002F3B30 padded, 0x002F3B34 and 0x002F3B38 bare).
#   divli   One nop, not two, before a `div.s` whose operand the `li.s` right
#           above it loads: `fdiv`, `div` and `fdivdep` leave such a site at
#           one, the load's own nop.  The exception is a `li.s` that is the
#           first instruction after a conditional branch, with no label between
#           them: that divide keeps both nops.  Retail's game code has 83
#           divides fed by the `li.s` right above, and the rule fits 82: 67 of
#           the 68 after a branch carry two (`if (len > eps) 1.0f / len`), all
#           15 others carry one (func_00300EF8 at 0x00301C08).  ChkLine at
#           0x00131F78 is the one it misses.  It adds nothing by itself.
#   libm    The retail libm objects' policy, and ONLY theirs.  Two changes to
#           _materialize_hazard_nops: DELETE the first nop after the
#           `mtc1`/`ctc1`/`li.s`/`li.d` family (the later nops of the run are
#           the div.s template pad and must survive), and MATERIALIZE the nop
#           after an `mfc1` reading the FPR an FP->integer convert just wrote.
#           The `c.<cond>.s` -> `bc1*` nop is untouched: retail pads 3,041 of
#           3,066 such sites.  Per-TU because the two edits invert the binary's
#           own base rates -- `mtc1` is padded at 22.0% (3,074/13,945) and
#           `mfc1` after an FP op at 0.7% (3/432).
#   libm-mtc1
#           `libm` WITHOUT its FTOI half: the mtc1-family drop and the
#           compare-slot policy, and no `mfc1`-after-convert pad.  The FTOI
#           pad is a per-OBJECT policy, not an archive one -- a convert feeding
#           an adjacent `mfc1` occurs 419 times in the whole binary and is
#           padded 3 times; inside 0x3A0000-0x3B0000 it occurs 9 times and is
#           padded 3, and those 3 sites are exactly the 3 landed TUs that carry
#           the `libm` key.  Six in-block sites, in three other objects, are
#           bare.  Measured by wave-23 lane D3 (`ftoi_census.py`).
#   cmppad  INSERT one nop after a `c.<cond>.[sd]` whose `bc1*` follows
#           IMMEDIATELY and whose delay slot ee-as will leave FULL.  The
#           mirror of `cmpfull`, and the one shape `_materialize_hazard_nops`
#           cannot reach: where a LABEL sits between the compare and the
#           branch, cc1 emits no `#nop` hint at all, so there is nothing to
#           uncomment.  Retail pads such a site (func_003A3DD8 at 0x003A4238).
#   fpfence Fence an FP ARITHMETIC op that is IMMEDIATELY followed by a jump
#           or branch, in `.set push`/`.set noreorder` ... `.set pop`, so
#           ee-as cannot hoist it into the delay slot.  Same failure the
#           `fdiv` pad already fences, on an op that carries no pad: retail
#           ends func_003A28F8 `mtc1 v1,$f1 / mul.s $f0,$f1,$f0 / jr ra / nop`
#           and ee-as gives `mtc1 / jr / mul.s`, ONE WORD SHORT.  Measured
#           with the tracked ee-as 2.10 on both spellings.
#   cvtdiv  The legacy Rule B (cvt -> div, two nops).  Kept ONLY so the bare
#           `--fp-hazard-nops` flag keeps the meaning the four TUs carrying
#           `fp_hazard_nops: true` were byte-verified under.  Its own trigger is
#           the LEAST padded producer in retail — 31.6% of `cvt.s.w` sites carry
#           a pad against a 69.3% base rate — so it is inverted, not merely
#           inaccurate.  Do not select it for new work.
#
# Every rule stays per-TU opt-in and byte-verified.  `fdiv` agrees with retail
# at 772 of the 1,121 sites; the 344 over-insertions are translation units
# compiled with the switch OFF, and no predicate can see a compile flag.
_FP_RULE_MTC1 = "mtc1"
_FP_RULE_FDIV = "fdiv"
_FP_RULE_DIV = "div"
_FP_RULE_DIV1 = "div1"
_FP_RULE_SQRT = "sqrt"
_FP_RULE_FDIVDEP = "fdivdep"
_FP_RULE_DIVRUN = "divrun"
_FP_RULE_DIVLI = "divli"
_FP_RULE_CVTDIV = "cvtdiv"
_FP_RULE_LIBM = "libm"
_FP_RULE_LIBM_MTC1 = "libm-mtc1"
_FP_RULE_CMPFULL = "cmpfull"
_FP_RULE_CMPPAD = "cmppad"
_FP_RULE_FPFENCE = "fpfence"
# Either name selects the mtc1-drop and compare-slot halves; only `libm` also
# selects the FTOI->mfc1 pad.
_FP_RULES_LIBM_ANY = frozenset((_FP_RULE_LIBM, _FP_RULE_LIBM_MTC1))
_FP_RULES_KNOWN = (_FP_RULE_MTC1, _FP_RULE_FDIV, _FP_RULE_DIV,
                   _FP_RULE_DIV1, _FP_RULE_SQRT, _FP_RULE_CVTDIV,
                   _FP_RULE_LIBM, _FP_RULE_LIBM_MTC1,
                   _FP_RULE_CMPFULL, _FP_RULE_CMPPAD, _FP_RULE_FPFENCE,
                   _FP_RULE_FDIVDEP, _FP_RULE_DIVRUN, _FP_RULE_DIVLI)
# `fdivdep`'s exemption: FP arithmetic (moves and converts included) whose
# destination is a source of the `div.s` right after it.  `c.<cond>` writes
# no FPR and the `mula.s`-style forms write ACC, so neither is a producer.
_FDIVDEP_PRODUCER_RE = re.compile(
    r"^\s*(?:abs|neg|sqrt|rsqrt|mov|cvt|trunc|round|ceil|floor|add|sub|mul|div"
    r"|madd|msub|nmadd|nmsub|max|min)\.[a-z0-9.]+\s+(\$f\d+)")
# The FPR a `li.s` loads (`divli`).
_LI_S_DEST_RE = re.compile(r"^\s*li\.s\s+(\$f\d+)\s*,")
# What the bare `--fp-hazard-nops` flag has always meant.  Do not change it.
_FP_RULES_DEFAULT = frozenset((_FP_RULE_MTC1, _FP_RULE_CVTDIV))


def _parse_fp_hazard_rules(spec: str | None) -> frozenset[str]:
    """Parse a ``--fp-hazard-rules`` value; ``None`` gives the bare flag's set.

    Raises ``ValueError`` on an unknown name, so a typo cannot silently disable
    a rule the caller asked for.
    """
    if spec is None:
        return _FP_RULES_DEFAULT
    names = [t.strip() for t in spec.replace("+", ",").split(",") if t.strip()]
    if not names:
        raise ValueError("--fp-hazard-rules needs at least one rule name; "
                         "known rules: " + ", ".join(_FP_RULES_KNOWN))
    unknown = [n for n in names if n not in _FP_RULES_KNOWN]
    if unknown:
        raise ValueError("unknown FP hazard rule(s): %s; known rules: %s"
                         % (", ".join(unknown), ", ".join(_FP_RULES_KNOWN)))
    return frozenset(names)


def _fp_dest(line: str) -> str | None:
    """The FPR *written* by *line*, or ``None`` if it writes no FPR."""
    m = _FP_DEST_RE.match(line)
    return m.group(1) if m else None


def _fp_op_reads(line: str, fpr: str) -> bool:
    """True if FP op *line* reads *fpr* as a SOURCE operand.

    For a compare (``c.<cond>.s $fs,$ft``) every FPR operand is a source; for
    every other FP op the first FPR is the destination and the rest are
    sources.  ``cvt.s.w $f0,$f0`` reads $f0; ``mov.s $f0,$f12`` does not.
    """
    m = _FP_CONSUMER_RE.match(line)
    if not m:
        return False
    mnem, rest = m.group(1), m.group(2)
    regs = _FPR_RE.findall(rest)
    if not regs:
        return False
    sources = regs if mnem == "c" else regs[1:]
    return fpr in sources


def _is_asm_instr(stripped: str) -> bool:
    return (bool(stripped) and not stripped.startswith((".", "#"))
            and not stripped.endswith(":"))


def _is_branch_or_jump(stripped: str) -> bool:
    """True if the instruction is a control transfer (basic-block boundary).

    Any MIPS branch (``b``/``beq``/``beqz``/``bc1t``/``bnel`` …) or jump
    (``j``/``jr``/``jal``/``jalr``) — every such mnemonic starts with ``b`` or
    ``j``.  ``break`` is the one ``b*`` mnemonic that is not a branch.
    """
    mnem = stripped.split(None, 1)[0]
    return mnem[:1] in ("b", "j") and mnem != "break"


_SET_DIRECTIVE_RE = re.compile(r"^\.set\b\s*(.*)$")


def _set_directive_tokens(stripped: str) -> list[str] | None:
    """The operand tokens of a ``.set`` directive, or ``None`` for other lines.

    Exact tokens, on purpose.  ``"noreorder" in line`` is substring-fragile: it
    is only ever correct because the negative form happens to be tested first,
    and it answers *nothing* for ``.set push`` / ``.set pop``.  A ``.set``
    assignment (``.set sym, expr``) yields tokens that match no state name, so
    it changes nothing.
    """
    m = _SET_DIRECTIVE_RE.match(stripped)
    if m is None:
        return None
    body = m.group(1).split("#", 1)[0]
    return [t.strip() for t in body.split(",") if t.strip()]


def _apply_set_directive(tokens: list[str], reorder: bool,
                         stack: list[bool]) -> bool:
    """Fold one ``.set`` directive into the reorder state; return the new state.

    ``.set push`` saves the reorder state and ``.set pop`` restores it, and
    ``stack`` is mutated in place.  ``godhand/vu0.h`` brackets EVERY COP2 macro
    that way — ``.set push / .set noreorder / <op> / .set pop`` — so a tracker
    that reads only the ``reorder``/``noreorder`` pair latches noreorder at the
    first macro and never leaves it.  Every later insertion in the function is
    then dropped in silence, until cc1 happens to emit an explicit
    ``.set reorder``, which it does after some branches.  That made the failure
    intermittent.  ``findings/23_setpop_defect.py`` reproduces it.
    """
    for tok in tokens:
        if tok == "push":
            stack.append(reorder)
        elif tok == "pop":
            if stack:
                reorder = stack.pop()
        elif tok == "reorder":
            reorder = True
        elif tok == "noreorder":
            reorder = False
    return reorder


def _prev_nop_run(lines: list[str], i: int, limit: int) -> int:
    """How many bare ``nop`` sit directly above *i*, counted up to *limit*."""
    n = 0
    while n < limit and i - n - 1 >= 0 and lines[i - n - 1].strip() == "nop":
        n += 1
    return n


def _block_has_cvt_producing(lines: list[str], div_idx: int, srcs: set[str]) -> bool:
    """Scan backward from *div_idx* within the same straight-line block for a
    ``cvt.*`` writing one of *srcs*.  Stop at a label, branch/jump, or ``.set
    noreorder`` — any basic-block / hand-scheduled boundary.  Retail's
    ``(float)a / (float)b`` divide feeds the div from a cvt in the same block.

    The scan stops tracing a register at its **producer**: the first instruction
    writing it ends that register's search, whatever that instruction is.  Only
    a ``cvt.*`` may answer True; any other writer merely drops the register, and
    the scan gives up once every source is accounted for.  Walking *past* a
    redefinition would credit the div to a cvt whose value it never reads —
    ``cvt.s.w $f0,$f0`` … ``sub.s $f0,$f1,$f0`` … ``div.s $f2,$f0,$f1``, the
    func_001D4258 shape, where retail carries one nop and not the FDIV pair.

    This serves the legacy ``cvtdiv`` rule only.  ``.set push``/``.set pop`` are
    NOT unwound here: a ``vu0.h`` macro always carries a ``.set noreorder``
    inside its push/pop bracket, so the scan stops on that line anyway.
    """
    srcs = set(srcs)
    for j in range(div_idx - 1, -1, -1):
        s = lines[j].strip()
        if s.endswith(":"):            # label = block start
            return False
        toks = _set_directive_tokens(s)
        if toks is not None:
            if "noreorder" in toks:
                return False           # left the reorder region
            continue
        if not _is_asm_instr(s):
            continue
        if _is_branch_or_jump(s):      # control edge = block boundary
            return False
        dest = _fp_dest(lines[j])
        if dest is None or dest not in srcs:
            continue                   # writes no FPR we are tracing
        if _CVT_DEST_RE.match(lines[j]):
            return True                # the producer IS a cvt → Rule B applies
        srcs.discard(dest)             # producer found, and it is not a cvt
        if not srcs:
            return False
    return False


def _insert_ee_fp_hazard_nops(text: str, rules=None) -> str:
    """Insert the R5900 FP nops cc1 omits, for a --fp-hazard-nops TU.

    *rules* is an iterable of rule names (see ``_FP_RULES_KNOWN``); ``None``
    means ``_FP_RULES_DEFAULT``, which is exactly what the bare
    ``--fp-hazard-nops`` flag has always done.

    ``mtc1`` (Rule A): after ``mtc1``/``dmtc1 $r,$fN`` whose *immediately
    following* real instruction is an FP op reading ``$fN`` as a source, emit
    one nop (GPR->COP1 move latency).

    ``fdiv``: two nops before every ``div.s``, ``sqrt.s`` and ``rsqrt.s``.
    Unconditional, because the cc1 template it reproduces is unconditional.
    When it fires, Rule A is suppressed on the same instruction — the pair
    already separates the ``mtc1`` from its reader, so a third nop would be
    fabricated length.

    ``div1``: one nop before every ``div.s``, ``sqrt.s`` and ``rsqrt.s`` -
    the same instruction class as ``fdiv``, at pad depth 1.  ``fdiv``,
    ``div`` and ``sqrt`` win on any site they also claim.

    ``cvtdiv`` (legacy Rule B): two nops before a ``div.s``/``div.d`` whose FP
    source operand was produced by a ``cvt.*`` earlier in the same straight-line
    block.  ``fdiv`` subsumes it: when both are selected the site takes one
    pair, never two.

    Delay-slot (``.set noreorder``) regions are left untouched, and ``.set
    push``/``.set pop`` are tracked as a stack.  Idempotent.
    """
    rules = _FP_RULES_DEFAULT if rules is None else frozenset(rules)
    want_mtc1 = _FP_RULE_MTC1 in rules
    want_fdiv = _FP_RULE_FDIV in rules
    want_div1 = _FP_RULE_DIV1 in rules
    want_div = _FP_RULE_DIV in rules
    want_sqrt = _FP_RULE_SQRT in rules
    want_fdivdep = _FP_RULE_FDIVDEP in rules
    want_divrun = _FP_RULE_DIVRUN in rules
    want_divli = _FP_RULE_DIVLI in rules
    want_cvtdiv = _FP_RULE_CVTDIV in rules
    want_cmppad = _FP_RULE_CMPPAD in rules
    want_fpfence = _FP_RULE_FPFENCE in rules
    lines = text.split("\n")
    insert_before = [0] * len(lines)
    insert_after = [0] * len(lines)
    fence_site = [False] * len(lines)
    reorder = True
    set_stack: list[bool] = []
    prev_mtc1_dest: str | None = None
    prev_real: str | None = None  # last real instruction of the current block (fdivdep)
    # `divli`: "slot" while the next instruction is a conditional branch's delay
    # slot, "first" while it is the first one after the branch, else "".
    after_branch = ""
    prev_opens_block = False  # prev_real is the first instruction after a branch
    for i, line in enumerate(lines):
        s = line.strip()
        toks = _set_directive_tokens(s)
        if toks is not None:
            reorder = _apply_set_directive(toks, reorder, set_stack)
            prev_mtc1_dest = None
            prev_real = None
            continue
        if not _is_asm_instr(s):
            if s.endswith(":"):  # label = basic-block boundary, breaks adjacency
                prev_mtc1_dest = None
                prev_real = None
                after_branch = ""
            continue
        if reorder:
            pad = 0
            two_nop_site = ((want_fdiv and bool(_FDIV_CLASS_RE.match(line)))
                            or (want_div
                                and bool(_DIV_ONLY_CLASS_RE.match(line)))
                            or (want_sqrt
                                and bool(_SQRT_ONLY_CLASS_RE.match(line))))
            # `div1` is the one-nop mirror of `fdiv` over the same class.
            # A two-nop rule wins on any site it also claims, so this stays
            # inert unless the TU names `div1`.
            one_nop_site = (want_div1
                            and bool(_FDIV_CLASS_RE.match(line)))
            if (not two_nop_site and want_fdivdep
                    and _DIV_ONLY_CLASS_RE.match(line)):
                dm = _DIV_SRC_RE.match(line)
                pm = (_FDIVDEP_PRODUCER_RE.match(prev_real)
                      if prev_real is not None else None)
                two_nop_site = not (dm and pm and pm.group(1) in
                                    (dm.group(1), dm.group(2)))
            if (want_divrun and prev_real is not None
                    and _DIV_ONLY_CLASS_RE.match(line)
                    and _DIV_ONLY_CLASS_RE.match(prev_real)):
                two_nop_site = one_nop_site = False
            if (want_divli and two_nop_site and prev_real is not None
                    and not prev_opens_block):
                dm = _DIV_SRC_RE.match(line)
                lm = _LI_S_DEST_RE.match(prev_real)
                if dm and lm and lm.group(1) in (dm.group(1), dm.group(2)):
                    two_nop_site, one_nop_site = False, True
            is_fdiv_site = two_nop_site or one_nop_site
            if two_nop_site:
                pad = 2
            elif one_nop_site:
                pad = 1
            elif want_cvtdiv:
                dm = _DIV_SRC_RE.match(line)
                if dm and _block_has_cvt_producing(
                        lines, i, {dm.group(1), dm.group(2)}):
                    pad = 2
            # Idempotency guard: pad UP TO the required count, never BY it.
            # SN cc1 emits one of retail's two fdiv nops itself. The old
            # all-or-nothing test asked "are BOTH slots already nops", found
            # one, added two, and the site got THREE — a shape no rule
            # combination could reach (measured on func_0020F3C0). Subtract
            # what is already there instead.
            # Both endpoints are unchanged: 0 existing nops -> full pad,
            # 2 existing nops -> no pad.
            pad -= _prev_nop_run(lines, i, pad)
            if (want_mtc1 and not is_fdiv_site and prev_mtc1_dest is not None
                    and _fp_op_reads(line, prev_mtc1_dest)):
                insert_before[i] += 1  # Rule A
            insert_before[i] += pad
            if pad > 0 and is_fdiv_site:
                fence_site[i] = True
            # `cmppad`: the compare pad cc1 never hinted.  _compare_branch_slot
            # returns "full" only when a `bc1*` follows IMMEDIATELY (any real
            # instruction in between, an already-materialised nop included,
            # gives None), so this cannot double-insert and is idempotent.
            if (want_cmppad and _HAZARD_FP_CMP_RE.match(line)
                    and _compare_branch_slot(lines, i) == "full"):
                insert_after[i] += 1
            # `fpfence`: no pad, fence only.  The `if reorder:` gate makes this
            # idempotent -- a second pass sees the line inside the fence.
            if (want_fpfence and not fence_site[i]
                    and _FP_ARITH_RE.match(line)):
                fence_site[i] = True
        m = _MTC1_DEST_RE.match(line)
        prev_mtc1_dest = m.group(1) if (m and reorder) else None
        if s != "nop":
            prev_real = line if reorder else None
            prev_opens_block = after_branch == "first"
        if s.split()[0] in _COND_BRANCHES:
            after_branch = "first" if reorder else "slot"
        elif after_branch == "slot":
            after_branch = "first"
        elif s != "nop":
            after_branch = ""

    out: list[str] = []
    for i, line in enumerate(lines):
        # `fence_site` already implies a pad for the divide-class rules, so
        # dropping the old `insert_before[i] and` guard is behaviour-preserving
        # and lets `fpfence` fence an op that carries no pad at all.
        fence = fence_site[i] and _fence_divide_before_branch(lines, i)
        if fence:
            out.append("\t.set\tpush")
            out.append("\t.set\tnoreorder")
        out.extend(["\tnop"] * insert_before[i])
        out.append(line)
        out.extend(["\tnop"] * insert_after[i])
        if fence:
            out.append("\t.set\tpop")
    return "\n".join(out)

def _fence_divide_before_branch(lines, i) -> bool:
    """True if the divide-class op at *i* is IMMEDIATELY followed by a branch.

    The pad this pass inserts is a bare ``nop`` inside a ``.set reorder``
    region, but the vendor cc1 template that it reproduces is fenced. So where
    retail reads ``<div.s|sqrt.s|rsqrt.s> ; <branch> ; nop``, ee-as is free to
    hoist the divide-class op into the branch delay slot, and the body comes out
    ONE WORD SHORT. 38 such sites sit in 27 unmatched functions.

    The fence is narrow ON PURPOSE. It fires only where a branch follows the op,
    which is the only shape ee-as can rewrite this way, so every already-matched
    TU that carries the pad in straight-line code is untouched.
    """
    for ln in lines[i + 1:]:
        s = ln.strip()
        if not s or s.startswith((".", "#")) or s.endswith(":"):
            continue
        return _is_branch_or_jump(s)
    return False


def _insert_ee_fp_hazard_nops_file(s_path: Path, rules=None) -> None:
    """In-place application of :func:`_insert_ee_fp_hazard_nops` to ``s_path``."""
    s_path.write_text(_insert_ee_fp_hazard_nops(s_path.read_text(), rules))


# --- Opt-in R5900 short-loop errata-pad INSERTER (--call-loop-pad) -----------
# Twin of the helper in sn-cc-wrap.py; the two must agree byte-for-byte
# (tests/test_call_loop_pad.py checks it).
#
# ee-as pads a backward-conditional loop until it holds at least
# _SHORT_LOOP_MIN_PRE instructions before the branch (the R5900 short-loop
# errata; patches/ee-as/02 pins the minimum to retail's 4).  But it SKIPS that
# pad whenever the loop body contains a call or any other branch -- proven with
# .set noreorder probes: a call-free body pads, a body holding a %hi relocation
# pads, a body holding jal or jalr does not, a body holding the epilogue `j $31`
# does not either (cCoreSave_ckGodReel), nor does one holding any other branch
# (func_002BAE98's loop, 0x2BAEDC).  Retail's assembler padded them in game code,
# so those functions are unmatchable no matter what C we write.
#
# This pass inserts the missing pad for a TU that opted in.  ee-as still sees
# the call or branch and still declines to pad, so there is no double-pad: it
# merely fixes up the branch displacement around our nops.  A loop that holds
# another loop is left alone: the inner one gets its own pad, from ee-as or from
# this pass, and that makes the outer one long enough.  ee-as doesn't pad an
# inner loop that holds a COP1 compare or an mtc1, so that nest stays as it is.
# Checked against ee-as output.
#
# ps2eeas (`as: sn`) pads no loop at all, not even a plain one that ee-as pads
# (func_002022D0's at 0x207D28), so on that route this pass pads those too.
_SHORT_LOOP_MIN_PRE = 4

# Conditional branches only.  An unconditional `b` backward is not the
# single-block conditional loop the errata concerns.  The branch-and-link forms
# (bltzal/bgezal) are deliberately absent: in a body, one is treated like any
# other branch.  cc1 never emits them.
_COND_BRANCHES = frozenset({
    "beq", "bne", "beqz", "bnez", "bgez", "bgtz", "blez", "bltz",
    "beql", "bnel", "beqzl", "bnezl", "bgezl", "bgtzl", "blezl", "bltzl",
    "bc1t", "bc1f", "bc1tl", "bc1fl",
})

_LOCAL_LABEL_RE = re.compile(r"^(\$L\w+|\.L\w+):")
# `0($4)`, `-8($sp)`, `0x10($3)` -> one word.  A symbol (`glob`, `glob+4($3)`)
# makes the op a .set macro expansion (lui + op) -> two words.
_REG_OFFSET_RE = re.compile(r"^[-+]?(?:0[xX][0-9a-fA-F]+|\d+)?\(\$\w+\)$")
_MEM_OPS = frozenset({
    "lb", "lbu", "lh", "lhu", "lw", "lwu", "lwl", "lwr", "ld", "ldl", "ldr",
    "lq", "sb", "sh", "sw", "swl", "swr", "sd", "sdl", "sdr", "sq",
    "lwc1", "swc1", "ldc1", "sdc1",
})


def _strip_comment(line: str) -> str:
    """Drop cc1's trailing `# 0x4`-style comment and surrounding whitespace."""
    return line.split("#", 1)[0].strip()


def _insn_words(stripped: str, macro_on: bool) -> int:
    """How many machine words *stripped* assembles to.

    ee-as counts emitted instructions, not source lines, when it applies the
    short-loop pad, and cc1 leaves loop bodies in a ``.set macro`` region where
    a few forms expand to two words.  Counting lines would silently mis-pad a
    body holding, say, ``lw $2,glob``.  Unknown mnemonics cost one word.
    """
    if not macro_on:
        return 1  # macros are disabled; every line is one instruction
    parts = stripped.split(None, 1)
    if not parts:
        return 0
    mnem, rest = parts[0], (parts[1] if len(parts) > 1 else "")
    if mnem in ("la", "dla"):
        return 2  # lui + addiu
    if mnem in ("li", "dli"):
        val = rest.split(",")[-1].strip()
        try:
            n = int(val, 0)
        except ValueError:
            return 2  # li of a symbol -> lui + ori
        # one word iff it fits a single addiu (signed 16) or ori (unsigned 16)
        return 1 if -0x8000 <= n <= 0xFFFF else 2
    if mnem in _MEM_OPS:
        addr = rest.split(",", 1)[1].strip() if "," in rest else ""
        return 1 if _REG_OFFSET_RE.match(addr) else 2
    return 1


def _plan_call_loop_pads(lines: list[str], plain: bool = False) -> dict[int, int]:
    """Map {index of a branch line -> how many nops to insert before it}.

    A loop qualifies when its body (target label .. branch, exclusive) contains
    a call or a branch that ee-as declines to pad over (jal/jalr, an epilogue
    `j $31`, or any branch, each with its explicit delay slot) and assembles to
    fewer than _SHORT_LOOP_MIN_PRE words.  A branch without an explicit slot
    counts only as the loop's first instruction, where its slot is always a nop;
    anywhere else ee-as may fill it, so the size isn't known and the loop is left.
    So is a loop whose body holds another loop: once the inner one has its pad,
    from ee-as or from this pass, the outer one is long enough.
    With *plain*, a loop without a call or branch qualifies too (ps2eeas).
    """
    labels: dict[str, int] = {}
    macro_at: list[bool] = []
    reorder_at: list[bool] = []
    macro_on = True
    reorder_on = True  # cc1 emits code in .set reorder by default
    for i, line in enumerate(lines):
        s = _strip_comment(line)
        if s.startswith(".set"):
            if "nomacro" in s:
                macro_on = False
            elif "macro" in s:
                macro_on = True
            # "noreorder" contains "reorder"; test the negative form first.
            if "noreorder" in s:
                reorder_on = False
            elif "reorder" in s:
                reorder_on = True
        macro_at.append(macro_on)
        reorder_at.append(reorder_on)
        m = _LOCAL_LABEL_RE.match(s)
        if m:
            labels[m.group(1)] = i

    plan: dict[int, int] = {}
    for i, line in enumerate(lines):
        s = _strip_comment(line)
        if not _is_asm_instr(s):
            continue
        parts = s.split(None, 1)
        if parts[0] not in _COND_BRANCHES or len(parts) < 2:
            continue
        target = parts[1].split(",")[-1].strip()
        start = labels.get(target)
        if start is None or start >= i:
            continue  # forward branch, or a target we cannot see

        words = 0
        tail: list[str] = []  # since the last label or `.set noreorder` block
        fenced = False  # the instruction before the tail is in such a block
        has_branch = False  # a call counts too
        multi_block = False
        for j in range(start + 1, i):
            body = _strip_comment(lines[j])
            if not _is_asm_instr(body):
                if body.endswith(":") and tail:
                    tail = []
                    fenced = False
                continue
            mnem = body.split(None, 1)[0]
            if _is_branch_or_jump(body) and start <= labels.get(
                    body.split(",")[-1].split()[-1], -1) < j:
                multi_block = True  # the body holds another loop
                break
            if reorder_at[j]:
                tail.append(mnem)
            else:
                tail = []
                fenced = True
            if _is_branch_or_jump(body) and not reorder_at[j]:
                has_branch = True
            elif _is_branch_or_jump(body) and words == 0:
                # First in the loop: nothing before it to move into
                # its slot, so ee-as fills the slot with a nop.
                has_branch = True
                words += 1
            elif _is_branch_or_jump(body):
                multi_block = True
                break
            words += _insn_words(body, macro_at[j])

        # A branch emitted in a `.set reorder` region carries no explicit delay
        # slot: ee-as fills it, and does so by pulling in the nop immediately
        # before the branch — stealing one of our pads. Retail's call-loops of
        # this shape (single-arg list walks `while(p){f(p); p=*p;}`, arg-busy
        # loops `while(f(0)==0)`) still carry the errata pad, so plan one extra
        # nop for ee-as to consume as the delay slot, leaving _SHORT_LOOP_MIN_PRE
        # real words before the branch. The matched noreorder loops (cc1 emits
        # their delay slot explicitly, so nothing is stolen) keep min_pre = 4 and
        # are unaffected — proven by the retail-ELF byte-identity gate.
        #
        # ee-as moves nothing across a label or out of a `.set noreorder` block,
        # and leaves a single nop that follows such a block where it is
        # (probed), so no extra nop there.  Any other pad is moved, and the next
        # sweep of _insert_call_loop_pads adds the extra.
        # It moves nothing at all into the slot of a `bc1*` or a branch-likely.
        steals = (reorder_at[i] and bool(tail)
                  and not (fenced and tail == ["nop"])
                  and not parts[0].startswith("bc1") and parts[0][-1] != "l")
        min_pre = _SHORT_LOOP_MIN_PRE + (1 if steals else 0)
        if multi_block or not (has_branch or plain) or words >= min_pre:
            continue
        plan[i] = min_pre - words
    return plan


def _insert_call_loop_pads(text: str, plain: bool = False) -> str:
    """Insert the R5900 short-loop pad ee-as omits for loops that hold a branch
    or a call, or for every short loop with *plain*.

    Idempotent: the nops this adds are themselves counted on a second pass, so
    an already-padded loop is at the minimum and gets nothing more.

    Sweeps until nothing changes: the first sweep's pads can leave a loop one
    short (see `steals` in _plan_call_loop_pads).
    *plain* is for ps2eeas, which pads no loop.
    """
    lines = text.split("\n")
    for _ in range(16):
        plan = _plan_call_loop_pads(lines, plain)
        if not plan:
            break
        out: list[str] = []
        for i, line in enumerate(lines):
            out.extend(["\tnop"] * plan.get(i, 0))
            out.append(line)
        lines = out
    return "\n".join(lines)


def _insert_call_loop_pads_file(s_path: Path, plain: bool = False) -> None:
    """In-place application of :func:`_insert_call_loop_pads` to ``s_path``."""
    s_path.write_text(_insert_call_loop_pads(s_path.read_text(), plain))


def _strip_cxx_frame_block(text: str) -> str:
    """Remove ee-gcc 2.9's per-TU DWARF frame block from a cc1plus ``.s``.

    ee-gcc 2.9 cc1plus emits, as the *last* thing in the assembly, an
    unconditional EH/unwind frame block.  Its shape is always::

        .data                       # its own section re-entry
        .align 2
        .globl _GLOBAL_$F$<sym>
    _GLOBAL_$F$<sym>:
    __FRAME_BEGIN__:
        ...CIE + one FDE per function...
        .4byte 0x0                  # frame-table terminator
        .align 0

    The block is identified by its ``__FRAME_BEGIN__`` anchor and is the
    final emission of the TU (all real program ``.data`` — initialized
    globals, vtables, typeinfo, string literals — is emitted *earlier*).
    We cut from the block's introducing ``.data`` (the section-switch that
    immediately precedes the ``_GLOBAL_$F$``/``__FRAME_BEGIN__`` labels)
    through end-of-file, preserving every earlier line.  This is surgical:
    unlike ``objcopy --remove-section .data`` it keeps real program ``.data``.

    Returns the input unchanged if no frame block is present (no-op for any
    ``.s`` without ``__FRAME_BEGIN__``).
    """
    lines = text.split("\n")
    begin = next(
        (i for i, ln in enumerate(lines) if ln.strip() == "__FRAME_BEGIN__:"),
        None,
    )
    if begin is None:
        return text  # no frame block to strip
    # Walk backwards from __FRAME_BEGIN__ over the frame's preamble to the
    # section-switch directive that introduces it, so we don't leave a
    # dangling `.globl`/label or an empty `.data` re-entry behind.
    start = begin
    j = begin - 1
    while j >= 0:
        s = lines[j].strip()
        if s == "":
            j -= 1
            continue
        if s == ".data" or (s.startswith(".section") and ".data" in s):
            start = j  # the frame block's introducing section directive
            break
        if (
            (s.startswith("_GLOBAL_$F$") and s.endswith(":"))
            or (s.startswith(".globl") and "_GLOBAL_$F$" in s)
            or s.startswith(".align")
        ):
            start = j
            j -= 1
            continue
        break  # hit real content — stop; don't over-consume program data
    del lines[start:]  # the frame block is always last → cut to EOF
    return "\n".join(lines).rstrip("\n") + "\n"


# One cc1-emitted switch jump table: a `.rdata` block holding the table
# label and its `.word $Ln` case entries, closed by the switch-back to the
# text section — plain `.text`, or `.section .text.<fn>,...` when the
# function carries a section attribute (every carved TU does). gcc 2.9x
# (cygnus and SN alike) emits exactly this shape on MIPS.
_JTBL_BLOCK_RE = re.compile(
    r"\n\t\.rdata\n\t\.align\t\d+\n(\$L\d+):\n(?:\t\.word\t\$L\d+\n)+"
    r"\t\.(?:text\n|section \.text[^\n]*\n)")


# The compiler's own table or constant is deleted above and retail's is linked
# instead, so the .text alone would match a body whose case labels or constant
# differ from retail. Keep the compiler's copy in a non-loaded section: ld
# relocates it, compile.py compares it with the retail bytes at SYM, and
# elf_postprocess drops it with everything past the LOAD segment.
RETAIL_CHECK_SECTION = ".gh_retail_check"


def _retail_check_record(sym: str, items: list[str], directive: str = ".word") -> str:
    size = {".word": 4, ".double": 8}[directive] * len(items)
    body = "".join(f"\t{directive}\t{x}\n" for x in items)
    # `,""`: with no flag string ps2eeas makes the section ALLOC. `.align 3`:
    # a `.double` aligns to 8, so align the header too and keep the payload whole.
    return (f"\n\t.section\t{RETAIL_CHECK_SECTION},\"\"\n\t.align\t3\n"
            f"\t.word\t{sym}\n\t.word\t{size}\n{body}")


def _externalize_jump_tables(s_path: Path, syms: list[str]) -> list[str]:
    """Replace cc1-emitted switch jump tables with the split rodata blob's
    retail symbols (``--extern-jtbl``, in table-emission order).

    The split blob already carries every dispatcher's table bytes as raw
    ``.word`` retail addresses; letting the TU link its own copy would
    append 4*N bytes to ``.rodata`` and shift everything behind it. So the
    emitted ``.rdata`` block is deleted and every ``%hi/%lo($Ln)`` of the
    table label in the remaining text is redirected to the blob symbol —
    the dispatcher's lui/addiu then resolve to the retail table address.
    The function's case labels stay local; nothing else changes, so the
    ``.text`` bytes are exactly what the scorer already byte-verified.
    Twin of the helper in sn-cc-wrap.py.
    """
    text = s_path.read_text()
    idx = 0
    checks: list[str] = []
    while True:
        m = _JTBL_BLOCK_RE.search(text)
        if not m:
            break
        if idx >= len(syms):
            die(f"--extern-jtbl: cc1 emitted more jump tables than symbols "
                f"given (table {idx + 1} has no mapping)")
        checks.append(_retail_check_record(
            syms[idx], re.findall(r"\t\.word\t(\$L\d+)", m.group(0))))
        label = re.escape(m.group(1))
        text = text[:m.start()] + "\n" + text[m.end():]
        text = re.sub(r"(%(?:hi|lo)\()" + label + r"(\))",
                      r"\g<1>" + syms[idx] + r"\g<2>", text)
        # cygnus cc1 references the table as a bare macro operand
        # (`lw $3,$L12($2)`) instead of a %hi/%lo pair; ee-as expands that
        # macro into the lui+lw pair itself. Redirect the bare token too
        # (the table block is already deleted, so any surviving reference
        # is a table ref; the lookahead keeps $L120 etc. intact).
        text = re.sub(r"(?<![\w$])" + label + r"(?![\d:])", syms[idx], text)
        idx += 1
    if idx < len(syms):
        die(f"--extern-jtbl: {len(syms)} symbol(s) given but cc1 emitted "
            f"only {idx} jump table(s)")
    # Postcondition: no switch-table entry may survive. The count-check above
    # can't catch a table the block regex MISSES while the emitted count still
    # lines up with the symbol list (an extra or differently-formatted table).
    # A residual `.word $L<n>` is exactly that — refuse rather than emit a TU
    # that would link its own table copy and shift .rodata.
    if re.search(r"\n\t\.word\t\$L\d+\n", text):
        die("--extern-jtbl: a `.word $L` jump-table entry survived externalization "
            "(the switch-table regex missed a block — likely a new switch-back / "
            "section format); refusing to emit a TU that would relink its own table")
    s_path.write_text(text)
    return checks


# One cc1-emitted `li.d` double-immediate load.  In this toolchain doubles
# live in GPRs (the EE soft-float ABI), so ee-as expands `li.d $rt,<val>`
# into a TU-local `.rodata` copy of the 8-byte constant plus
# `lui $at,%hi(.rodata); ld $rt,%lo(.rodata)($at)`.  cc1 (cygnus and SN
# alike) emits the pseudo-op as a single `\tli.d\t$rt,<value>` line.
_LID_RE = re.compile(r"^\tli\.d\t(\$\w+),([^\n]*)$", re.M)


def _externalize_fp_literals(s_path: Path, syms: list[str]) -> list[str]:
    """Redirect each cc1-emitted ``li.d`` double-immediate load to a symbol
    in the split rodata blob (``--extern-double``, in emission order).

    The data analogue of ``_externalize_jump_tables``.  Retail loads a
    double constant from a fixed address inside the contiguous 31B580
    rodata blob (e.g. ``D_00458140`` = the ``0.8`` at vaddr 0x458140) via
    ``lui $at,%hi(D_..); ld $rt,%lo(D_..)($at)``.  A compiled TU that
    writes the same constant with ``li.d`` instead gets its OWN
    ``.rodata`` copy, which (a) duplicates the bytes and (b) — living in
    the linker's ``*(.rodata .rodata.*)`` catch-all AFTER the blob — can
    never land at the blob-interior address retail used, so the emitted
    %hi/%lo never match.  We delete the pseudo-op and re-emit the SAME
    ``$at``-form load pointed at the blob symbol: no TU ``.rodata`` is
    produced (the pseudo-op was its only source) and the %hi/%lo resolve
    to the blob's copy — byte-identical to retail.

    The explicit ``$at`` (wrapped in ``.set noat``/``.set at``) reproduces
    ee-as's own ``li.d`` expansion register choice.  A bare-symbol macro
    load (``ld $rt, SYM``) would instead pick ``$rt`` as the address temp
    (``lui $rt``) — wrong bytes.  Symbols are applied in ``li.d`` emission
    order, one per load (order-sensitive, like ``--extern-jtbl``).

    Pass ``-`` for a load that must stay a ``li.d``.  Only a constant ee-as
    cannot synthesise inline needs a blob symbol: it expands ``li.d $2,1.0``
    and ``li.d $2,0.5`` to an immediate chain and emits no ``.rodata`` at all,
    and rewriting one of those into a memory load is wrong bytes.  A TU that
    mixes the two (func_003A1F38 emits five ``li.d``, of which the second and
    fourth are the only ones that reach ``.rodata``) could not use this route
    before the placeholder existed.  The count must still match exactly, so a
    miscount is still an error rather than a silent skip.
    """
    text = s_path.read_text()
    matches = list(_LID_RE.finditer(text))
    if len(matches) != len(syms):
        die(f"--extern-double: {len(syms)} symbol(s) given but cc1 emitted "
            f"{len(matches)} `li.d` double-immediate load(s) — give exactly "
            f"one blob symbol per li.d, in emission order (`-` leaves one "
            f"alone)")
    checks = [_retail_check_record(sym, [m.group(2).strip()], ".double")
              for m, sym in zip(matches, syms) if sym != "-"]
    # Splice right-to-left so earlier match spans stay valid as we edit.
    for m, sym in reversed(list(zip(matches, syms))):
        if sym == "-":
            continue
        reg = m.group(1)
        repl = (f"\t.set\tnoat\n"
                f"\tlui\t$at,%hi({sym})\n"
                f"\tld\t{reg},%lo({sym})($at)\n"
                f"\t.set\tat")
        text = text[:m.start()] + repl + text[m.end():]
    s_path.write_text(text)
    return checks


def _strip_eh_table_from_s(s_path: Path) -> None:
    """Remove cc1plus's emitted ``.gcc_except_table`` block(s) from the .s
    (``--strip-eh-table``). Retail's per-function EH entries already live
    in the split 360C00.gcc_except_table blob; a TU copy would be appended
    by the lcf wildcard and shift the section away from retail. The
    ``$LEHB/$LEHE/$L`` labels the deleted block referenced remain in .text
    as byte-free locals. Blob entries that point INTO a carved function's
    span (``.word $LEH_<addr>``) are separately converted to raw retail
    words via config/jtbl_extern_words.txt (same mechanism as the
    extern_jtbl jump tables)."""
    text = s_path.read_text()
    out: list[str] = []
    skip = False
    for line in text.split("\n"):
        ls = line.strip()
        if ls.startswith(".section") and ".gcc_except_table" in ls:
            skip = True
            continue
        if skip and (ls.startswith(".section") or
                     ls in (".text", ".data", ".rdata", ".sdata")):
            skip = False
        if not skip:
            out.append(line)
    s_path.write_text("\n".join(out))


def _strip_cxx_vtable_block(text: str) -> str:
    """Remove cc1plus's emitted ``_vt$<class>`` vtable objects from a C++ ``.s``.

    ee-gcc 2.9 cc1plus emits one WEAK vtable object per class in the TU's
    inheritance chain, each in ``.rdata``::

        .weak   _vt$8iostream$3ios
        .rdata
        .align  3
        .type    _vt$8iostream$3ios,@object
        .size    _vt$8iostream$3ios,16
    _vt$8iostream$3ios:
        .half   -16
        ...
        .word   _$_8iostream
        .weak   _vt$7istream$3ios       # the next object, same run
        ...
        .text                           # the run's closing section switch

    Retail contributes each vtable ONCE, from the split ``.rodata`` blob, so a
    carve TU's copy is a duplicate that the lcf wildcard appends and that shifts
    every later ``.rodata`` byte away from retail. ``score_candidate`` cannot see
    it: ``compare()`` reads ``.text.<name>`` only. Measured on
    ``__8iostreamiP9streambufP7ostream``: ``.rodata`` 0xEE with no key, 0x40 with
    ``-f=-fno-rtti`` alone (the residue is exactly the four vtables), 0 with this
    strip.

    The pass is CONSERVATIVE. It deletes the run only when every line between the
    first ``.weak _vt$`` and the closing section switch belongs to a ``_vt$``
    object or is one of the directives above. Any other content returns the input
    unchanged, so a TU that mixes real ``.rdata`` into the run is never damaged.
    """
    lines = text.split("\n")
    begin = next((i for i, ln in enumerate(lines)
                  if ln.strip().startswith(".weak") and "_vt$" in ln), None)
    if begin is None:
        return text                                   # no vtable to strip
    # `.rdata` OPENS the run (it follows the first `.weak`), so it is not a
    # closer. Listing it as one made the pass delete exactly one line.
    CLOSE = (".text", ".data", ".sdata", ".sbss", ".bss")
    OK = (".weak", ".rdata", ".align", ".type", ".size", ".half", ".word",
          ".byte", ".2byte", ".4byte", ".8byte", ".space", ".globl")
    end = None
    for i in range(begin + 1, len(lines)):
        ls = lines[i].strip()
        if ls == "" or ls.startswith("#"):
            continue
        if ls in CLOSE or (ls.startswith(".section") and ".text" in ls):
            end = i                                   # exclusive: keep the switch
            break
        if ls.startswith("_vt$") and ls.endswith(":"):
            continue
        if any(ls.startswith(d) for d in OK):
            continue
        return text                                   # real content: no-op
    if end is None:
        return text                                   # unterminated run: no-op
    del lines[begin:end]
    return "\n".join(lines)


def _strip_cxx_vtable_from_s(s_path: Path) -> None:
    """In-place surgical strip of the C++ ``_vt$`` vtable run from ``s_path``."""
    s_path.write_text(_strip_cxx_vtable_block(s_path.read_text()))


def _strip_cxx_frame_from_s(s_path: Path) -> None:
    """In-place surgical strip of the C++ DWARF frame block from ``s_path``."""
    s_path.write_text(_strip_cxx_frame_block(s_path.read_text()))


def run(cmd: list[str], stage: str, cwd: Path | None = None) -> None:
    """Run a subprocess and abort on non-zero exit.

    *cwd*: optional working directory.  Used by the cpp0/cc1/ee-as path
    to invoke each stage with a stable basename input so the .mdebug
    section ee-as writes into the .o doesn't capture the random tempdir
    path (which would break build reproducibility).
    """
    try:
        result = subprocess.run(cmd, check=False, cwd=str(cwd) if cwd else None)
    except FileNotFoundError as exc:
        die(f"{stage}: missing binary {exc.filename!r}")
    if result.returncode != 0:
        die(
            f"{stage} failed (exit {result.returncode}): "
            + " ".join(shlex_safe(arg) for arg in cmd),
            result.returncode,
        )


def shlex_safe(arg: str) -> str:
    """Shell-quote *arg* for diagnostic printing only."""
    if not arg or any(c in arg for c in " \t\n\"'$`\\"):
        return "'" + arg.replace("'", "'\\''") + "'"
    return arg


def parse_args(argv: list[str]) -> argparse.Namespace:
    p = argparse.ArgumentParser(
        prog="ee-cc-wrap",
        description="ee-gcc 2.96 driver replacement (matching-decomp build glue)",
    )
    p.add_argument("input", type=Path, help="Input .c / .cc / .cpp / .i / .s file")
    p.add_argument("-c", action="store_true", help="Compile to .o (the only mode supported)")
    p.add_argument("-o", dest="output", type=Path, default=None, help="Output .o path")
    p.add_argument(
        "-x",
        choices=("c", "c++"),
        default=None,
        help="Source language override (default: from extension)",
    )
    p.add_argument("-O", dest="optlevel", default="2", help="Optimization level (default: 2)")
    p.add_argument("-g", action="store_true", help="Emit debug info (-gstabs)")
    p.add_argument(
        "-G",
        dest="sdata_thresh",
        type=int,
        default=0,
        help="Small-data threshold (default: 0 — matches original SLUS build)",
    )
    p.add_argument("-D", dest="defines", action="append", default=[], help="Add a -D macro")
    p.add_argument("-U", dest="undefines", action="append", default=[], help="Add a -U macro")
    p.add_argument("-I", dest="includes", action="append", default=[], help="Add an include dir")
    p.add_argument(
        "-W",
        dest="warnings",
        action="append",
        default=[],
        help="Pass a -W warning flag to cc1 (e.g. -Wall, -Werror)",
    )
    p.add_argument(
        "-f",
        dest="features",
        action="append",
        default=[],
        help="Pass a -f compiler feature flag to cc1",
    )
    p.add_argument(
        "--print-stage",
        action="append",
        default=[],
        choices=("i", "s"),
        help="Save .i (preprocessed) and/or .s (assembly) next to the output",
    )
    p.add_argument(
        "--no-line-info",
        action="store_true",
        help="Strip absolute paths from cpp0 #line directives (for reproducible builds)",
    )
    p.add_argument(
        "--strip-cxx-frame",
        action="store_true",
        help=(
            "Surgically remove ONLY the DWARF frame block ee-gcc 2.9 appends "
            "unconditionally to a C++ TU's .s (the __FRAME_BEGIN__/_GLOBAL_$F$ "
            "span), preserving any real program .data (globals, vtables, "
            "typeinfo, string literals). Use for a carved C++ TU whose frame "
            "data is already provided by the data splat (otherwise the duplicate "
            "shifts downstream sections). No-op for C TUs and for .s with no "
            "frame block."
        ),
    )
    p.add_argument(
        "--strip-eh-table",
        action="store_true",
        help=(
            "Remove cc1plus's emitted .gcc_except_table block from the .s "
            "(the retail EH entries come from the split blob; a TU copy "
            "would shift the section). C++ TUs only; pair the blob's "
            "$LEH_ refs into the carved span with raw-word entries in "
            "config/jtbl_extern_words.txt."
        ),
    )
    p.add_argument(
        "--strip-cxx-vtable",
        action="store_true",
        help=(
            "Remove the WEAK `_vt$<class>` vtable objects cc1plus emits into "
            ".rdata for a C++ TU. Retail contributes each vtable once from the "
            "split .rodata blob, so a carve TU's copy is a duplicate the lcf "
            "wildcard appends and that shifts every later .rodata byte. Opt-in "
            "per TU via compile_units strip_cxx_vtable."
        ),
    )
    p.add_argument(
        "--fp-hazard-nops", dest="fp_hazard_nops", action="store_true",
        help=(
            "Insert the R5900 FP hazard nops our cc1 frontends omit: one after "
            "an mtc1/dmtc1 whose next FP op reads the moved reg (GPR->COP1 "
            "latency), and two before a div.s/div.d fed by a cvt in the same "
            "block (the legacy 'cvtdiv' rule). Opt-in per-TU and byte-verified. "
            "Forwarded to sn-cc-wrap.py for SN TUs. Use --fp-hazard-rules to "
            "pick a different rule set. See compile_units[].fp_hazard_nops."
        ),
    )
    p.add_argument(
        "--fp-hazard-rules", dest="fp_hazard_rules", default=None,
        metavar="RULES",
        help=(
            "Comma-separated rule set for the FP hazard inserter; implies "
            "--fp-hazard-nops. 'mtc1' = one nop after an mtc1/dmtc1 whose next "
            "instruction reads the moved FPR (mechanical; ps2eeas.exe emits it "
            "itself, so an as:'sn' TU may not need it). 'fdiv' = two nops "
            "before EVERY div.s/sqrt.s/rsqrt.s, which reproduces the vendor "
            "cc1 output template behind -mhandle-ee-div-pipeline-bug and "
            "agrees with retail at 772 of 1121 sites. 'div1' = ONE nop "
            "before the same class, for the 62 retail divide sites at "
            "pad depth 1. 'cvtdiv' = the legacy "
            "cvt->div rule, kept only for the TUs already byte-verified under "
            "it; its trigger is retail's LEAST padded producer, so do not pick "
            "it for new work. 'libm-mtc1' = 'libm' without its "
            "mfc1-after-convert pad, which is a per-OBJECT policy (3 padded "
            "sites of 419 in the binary, 3 of 9 inside the libm block). "
            "'cmppad' = INSERT one nop after a c.<cond>.s whose bc1* follows "
            "immediately and whose delay slot ee-as leaves full -- the shape "
            "where a label between the compare and the branch stops cc1 "
            "emitting a #nop hint at all. 'fpfence' = fence an FP arithmetic "
            "op that immediately precedes a jump or branch so ee-as cannot "
            "hoist it into the delay slot. Default (the bare flag): "
            "mtc1,cvtdiv."
        ),
    )
    p.add_argument(
        "--call-loop-pad", dest="call_loop_pad", action="store_true",
        help=(
            "Insert the R5900 short-loop errata pad ee-as omits for backward "
            "loops whose body contains a call (jal/jalr) or any other branch "
            "(b, a conditional exit, an epilogue j $31): pad to 4 instructions "
            "before the branch, and leave a loop that holds another loop alone. "
            "With --assembler=sn, plain loops too: ps2eeas pads none. "
            "Retail's assembler emitted these pads; ee-as does not, so no C "
            "matches such a function without them. "
            "Never global -- the prebuilt-library band at 0x32xxxx-0x33xxxx is "
            "genuinely unpadded -- so opt-in per-TU and byte-verified. "
            "Forwarded to sn-cc-wrap.py for SN TUs. "
            "See compile_units[].call_loop_pad."
        ),
    )
    p.add_argument(
        "--extern-jtbl", dest="extern_jtbl", action="append", default=[],
        metavar="SYM",
        help="Externalize the Nth cc1-emitted switch jump table to SYM "
             "(repeatable, applied in table-emission order): delete the "
             ".rdata table block and redirect its %%hi/%%lo references to "
             "SYM. The split rodata blob supplies the retail table bytes; "
             "a duplicate TU copy would shift .rodata. Forwarded to "
             "sn-cc-wrap.py for SN TUs. See compile_config "
             "compile_units[].extern_jtbl.",
    )
    p.add_argument(
        "--extern-double", dest="extern_double", action="append", default=[],
        metavar="SYM",
        help="Externalize the Nth cc1-emitted `li.d` double-immediate load "
             "to SYM (repeatable, in emission order; `-` leaves that load "
             "alone, for a constant ee-as synthesises inline): replace the li.d "
             "pseudo-op with an $at-form `ld` from SYM and drop the TU-local "
             ".rodata copy of the constant. The split rodata blob supplies "
             "the retail bytes at SYM's address; a TU copy would both "
             "duplicate them and link after the blob (never at the "
             "blob-interior address retail used). Data analogue of "
             "--extern-jtbl. See compile_config compile_units[].extern_double.",
    )
    p.add_argument(
        "--assembler",
        dest="assembler",
        choices=("ee", "gnu", "sn"),
        default="ee",
        help=(
            "Which assembler runs stage 3. 'ee' (default) uses the SCE "
            "ee-as 2.10 (today's behaviour for every TU). 'gnu' routes the "
            "cc1 .s through scripts/mipsel-as-wrap.py (mipsel-linux-gnu-as, "
            "the same GNU assembler the ASM-splat path uses): GNU as's "
            ".set-reorder scheduler swaps a same-register load into a jr "
            "delay slot where ee-as 2.10 refuses to (e.g. cygnus reorder-mode "
            "getter macros like `lw $2,D_xxx($4); j $31`). 'sn' routes it "
            "through SN Systems' ps2eeas.exe under wibo, whose `dli` "
            "expansion is MSB-first (`ori rX,$zero,hi; dsll rX,n; ori "
            "rX,rX,lo`) where ee-as emits lui/ori + fixed dsll16 steps — "
            "retail matches ps2eeas at all 551 strict-chain sites. Both are "
            "opt-in per-TU via compile_units[].as; neither is implied by "
            "--compiler."
        ),
    )
    p.add_argument(
        "--as-flag",
        dest="as_flags",
        action="append",
        default=[],
        metavar="FLAG",
        help=(
            "Append FLAG to the stage-3 assembler argv (repeatable; write it "
            "GLUED, --as-flag=-g, since the value starts with '-'). Forwarded "
            "verbatim on every --assembler route and to sn-cc-wrap.py. "
            "compile.py closes the vocabulary (SUPPORTED_AS_FLAGS); today it "
            "is `-g`, ee-as 2.10's 'do not remove unneeded NOPs or swap "
            "branches', which keeps the nop in a jal delay slot the default "
            "reorder pass fills. See compile_units[].as_flags."
        ),
    )
    p.add_argument(
        "--compiler",
        choices=("cygnus-2.96", "sn-2.95.3-136", "ee-2.9-991111",
                 *CC1_VARIANT_DIRS, *SN_VARIANT_DIRS),
        default="cygnus-2.96",
        help=(
            "Which cc1 frontend to invoke. 'cygnus-2.96' "
            "(default) keeps today's behaviour; 'sn-2.95.3-136' dispatches "
            "to scripts/sn-cc-wrap.py for the sq-prologue group; "
            "'ee-2.9-991111' uses the older Sony/Cygnus cc1 for the newlib "
            "sd-in-16-byte-slot group (mprec/dtoa). cpp0 + ee-as stages "
            "stay shared."
        ),
    )
    return p.parse_args(argv)


def detect_language(src: Path, override: str | None) -> str:
    if override:
        return override
    ext = src.suffix.lower()
    if ext in (".cc", ".cpp", ".cxx", ".c++"):
        return "c++"
    if ext in (".c", ".i"):
        return "c"
    if ext in (".ii",):
        return "c++"
    die(f"cannot detect language for {src!r} (use -x c or -x c++)")
    return "c"  # unreachable, satisfies type checker


def _dispatch_sn(argv: list[str], assembler: str = "ee") -> int:
    """Re-exec scripts/sn-cc-wrap.py with the same args (minus our
    ``--compiler`` flag, which sn-cc-wrap.py doesn't understand).

    The per-TU override lives in compile_config.json and is
    forwarded to *this* wrapper by ``compile.py::_cc``.  When the TU
    asks for SN, the cleanest dispatch is to hand the whole invocation
    to sn-cc-wrap.py — it already runs the same Cygnus cpp0 + Cygnus
    ee-as backend this wrapper does, and the cc1 stage is the only
    real difference (SN cc1.exe via wibo vs. Cygnus cc1).  Keeping the
    two wrappers separate (rather than inlining SN here) preserves
    sn-cc-wrap.py as the canonical SN entry point that
    ``scripts/setup_toolchain.sh`` § 5b's smoke test exercises.
    """
    sn_wrap = ROOT / "scripts" / "sn-cc-wrap.py"
    if not sn_wrap.exists():
        die(f"sn-cc-wrap.py missing at {sn_wrap} — run toolchain setup")
    # Strip --compiler=... / --compiler X before forwarding (sn-cc-wrap.py
    # doesn't understand it — the SN build is selected by *being* dispatched
    # here, plus GH_SN_GCCLIB for the sibling builds).
    #
    # --assembler is different: it names a stage-3 route that sn-cc-wrap.py
    # also has to honour, because it runs its OWN assemble stage.  Forward
    # 'sn' (sn-cc-wrap implements ps2eeas too) and drop the no-op default
    # 'ee'.  'gnu' has no SN implementation — silently dropping it would
    # assemble with ee-as while the caller believes it got GNU as, so it
    # dies with a named reason instead.  No TU pairs them today (the one
    # gnu-as TU, src/cod/00348938.c, is cygnus).
    if assembler == "gnu":
        die("--assembler gnu is a cygnus/ee-2.9 stage-3 route and has no SN "
            "implementation; an SN compiler assembles via sn-cc-wrap.py. Use "
            "as: 'ee' or as: 'sn' on an SN-compiler TU.")
    forwarded: list[str] = []
    skip = False
    for tok in argv:
        if skip:
            skip = False
            continue
        if tok in ("--compiler", "--assembler"):
            skip = True
            continue
        if tok.startswith("--compiler=") or tok.startswith("--assembler="):
            continue
        forwarded.append(tok)
    if assembler != "ee":
        forwarded += ["--assembler", assembler]
    # --as-flag=<f> tokens are not stripped above, so they reach sn-cc-wrap.py
    # verbatim; it appends them to its own stage-4 argv.
    try:
        result = subprocess.run(
            [sys.executable, str(sn_wrap), *forwarded], check=False,
        )
    except FileNotFoundError as exc:
        die(f"sn-cc-wrap dispatch: missing binary {exc.filename!r}")
    return result.returncode


def main(argv: list[str]) -> int:
    args = parse_args(argv)

    # --fp-hazard-rules implies --fp-hazard-nops, and a typo must die here
    # rather than silently drop the rule the caller asked for.  Validate BEFORE
    # the SN dispatch so the message names this wrapper either way.
    if args.fp_hazard_rules is not None:
        args.fp_hazard_nops = True
    try:
        fp_hazard_rules = _parse_fp_hazard_rules(args.fp_hazard_rules)
    except ValueError as exc:
        die(str(exc))

    if args.compiler == "sn-2.95.3-136" or args.compiler in SN_VARIANT_DIRS:
        # Dispatch the SN path before any Cygnus-specific argument
        # validation so a TU opted into SN never trips this wrapper's
        # cygnus-flavoured checks. Variant SN builds forward their
        # gcc-lib dir via GH_SN_GCCLIB (sn-cc-wrap.py reads it; default
        # is 2.95.3-sn-136).
        if args.compiler in SN_VARIANT_DIRS:
            os.environ["GH_SN_GCCLIB"] = SN_VARIANT_DIRS[args.compiler]
        return _dispatch_sn(argv, args.assembler)

    if not args.c:
        die("only -c (compile-only) is supported; linking is handled by compile.py")

    if not args.input.exists():
        die(f"input not found: {args.input}")

    output = args.output or args.input.with_suffix(".o")
    output.parent.mkdir(parents=True, exist_ok=True)

    if not COMPILER.is_dir():
        die(f"toolchain missing: {COMPILER} (run scripts/setup_toolchain.sh)")

    language = detect_language(args.input, args.x)
    if args.compiler == "ee-2.9-991111":
        cc1_bin = CC1PLUS_991111 if language == "c++" else CC1_991111
    elif args.compiler in CC1_VARIANT_DIRS:
        vdir = CC1_VARIANT_DIRS[args.compiler]
        cc1_bin = vdir / ("cc1plus" if language == "c++" else "cc1")
        if not cc1_bin.exists():
            die(f"variant compiler {args.compiler} not installed at {vdir} "
                "(fetch from decompme/compilers releases)")
    else:
        cc1_bin = CC1PLUS if language == "c++" else CC1

    src_ext = args.input.suffix.lower()
    is_assembly = src_ext == ".s"
    is_preprocessed = src_ext in (".i", ".ii")

    with tempfile.TemporaryDirectory(prefix="ee-cc-wrap.") as td:
        td_path = Path(td)
        stem = args.input.stem

        i_name = f"{stem}.i"
        s_name = f"{stem}.s"
        i_path = td_path / i_name
        s_path = td_path / s_name

        # We invoke cc1 and ee-as with cwd=td_path and pass *basenames*
        # (i_name, s_name) instead of absolute paths.  ee-as embeds the
        # .s filename into the .o's `.mdebug` section as a .file directive;
        # any path component (e.g. the random tempdir suffix) becomes part
        # of the .o byte stream and breaks build reproducibility across
        # invocations.  Passing a stable basename keeps `.mdebug` content
        # deterministic so `--reseed-expected` produces a stable baseline.
        # (Discovered when src/cod/000000.o diverged from its
        # expected/build mirror at offset 0x14d on every clean rebuild.)

        # Stage 1: preprocess (skipped for .s and .i inputs)
        if not is_assembly and not is_preprocessed:
            cpp_cmd = [
                str(CPP0),
                f"-lang-{language}",
                *SCE_EE_PREDEFINES,
                *(f"-D{d}" for d in args.defines),
                *(f"-U{u}" for u in args.undefines),
                *(f"-I{i}" for i in args.includes),
            ]
            if args.no_line_info:
                cpp_cmd.append("-P")
            cpp_cmd += [str(args.input), i_name]
            run(cpp_cmd, "cpp0", cwd=td_path)
        elif is_preprocessed:
            shutil.copy2(args.input, i_path)

        # Stage 2: compile (skipped for .s input)
        if not is_assembly:
            features = args.features
            if args.compiler in _NO_FREORDER_COMPILERS:
                # gcc 2.9 cc1 predates -freorder-blocks (exit 33 "Invalid
                # option"); drop it, exactly as sn-cc-wrap.py does for the
                # SN cc1.  The newlib sd-prologue group never needs it.
                features = [f for f in features if f != "-freorder-blocks"]
            cc1_cmd = [
                str(cc1_bin),
                "-quiet",
                f"-lang-{language}",
                "-mips3",
                f"-O{args.optlevel}",
                f"-G{args.sdata_thresh}",
                *args.warnings,
                *features,
            ]
            if args.g:
                cc1_cmd.append("-gstabs")
            cc1_cmd += [i_name, "-o", s_name]
            run(cc1_cmd, "cc1", cwd=td_path)
            retail_checks: list[str] = []
            if args.extern_jtbl:
                retail_checks += _externalize_jump_tables(s_path, args.extern_jtbl)
            if args.extern_double:
                retail_checks += _externalize_fp_literals(s_path, args.extern_double)
            _materialize_hazard_nops(
                s_path, fp_hazard_rules if args.fp_hazard_nops else None)
            # Opt-in FP hazard-nop INSERTER, after materialize so an
            # already-materialised nop breaks Rule A's mtc1->consumer adjacency
            # (no double insertion). Per-TU via compile_units fp_hazard_nops.
            if args.fp_hazard_nops:
                _insert_ee_fp_hazard_nops_file(s_path, fp_hazard_rules)
            # Opt-in call-loop errata pad, LAST: it counts loop-body
            # instructions, so it must run after every pass that can add one.
            if args.call_loop_pad:
                _insert_call_loop_pads_file(s_path, args.assembler == "sn")
            # ee-gcc 2.9 cc1plus appends an unconditional per-TU DWARF frame
            # block to the C++ ``.s``.  For a carved C++ TU whose frame data is
            # already provided by the data splat, that block is a duplicate
            # that shifts downstream sections away from retail.  Strip it at the
            # ``.s`` level (surgically — only the frame block, NOT real program
            # ``.data``) before ee-as assembles, so the splat copy stays the
            # single source.  Opt-in per-TU via compile_units strip_cxx_frame.
            # The vtable strip runs FIRST. A weak vtable run that ends the
            # ``.s`` is closed only by the frame block's ``.data``; stripping
            # the frame first leaves the run unterminated and the vtable pass
            # returns the text unchanged (measured on ``_$_3ios``, wave 31).
            if language == "c++" and args.strip_cxx_vtable:
                _strip_cxx_vtable_from_s(s_path)
            # C units too: -fexceptions gives them the same block.
            if args.strip_cxx_frame:
                _strip_cxx_frame_from_s(s_path)
            if language == "c++" and args.strip_eh_table:
                _strip_eh_table_from_s(s_path)
            # Last, so no pass above reads the check records as code.
            if retail_checks:
                s_path.write_text(s_path.read_text() + "".join(retail_checks))
        else:
            shutil.copy2(args.input, s_path)

        # Stage 3: assemble
        if args.assembler == "gnu":
            # Route the cc1 .s through the GNU assembler (mipsel-linux-gnu-as
            # via scripts/mipsel-as-wrap.py) instead of ee-as 2.10.  GNU as's
            # .set-reorder delay-slot scheduler swaps a same-register load into
            # a `jr $31` delay slot where ee-as 2.10 refuses to (cygnus
            # reorder-mode getter macros: `lw $2,D_xxx($4); j $31`).  These are
            # the SAME flags the ASM-splat path assembles the monolithic
            # fragments with (compile_config as_flags), so the .text bytes match
            # retail exactly; mipsel-as-wrap rewrites -mabi=eabi -> -mabi=o64
            # and patches the .o's EF_MIPS_ABI back to eabi64 (0x4000).  Opt-in
            # per-TU only — GNU as would reschedule OTHER TUs that ee-as (and
            # retail) left unscheduled, so the default stays ee-as.
            mipsel_wrap = ROOT / "scripts" / "mipsel-as-wrap.py"
            if not mipsel_wrap.exists():
                die(f"--assembler gnu: mipsel-as-wrap.py missing at {mipsel_wrap}")
            as_cmd = [
                sys.executable,
                str(mipsel_wrap),
                "-EL",
                "-march=r5900",
                "-mabi=eabi",
                f"-G{args.sdata_thresh}",
                "--no-pad-sections",
            ]
            as_stage = "gnu-as"
        elif args.assembler == "sn":
            # Route the cc1 .s through SN Systems' ps2eeas.exe (under wibo)
            # instead of ee-as 2.10.  The one behaviour that matters is the
            # `dli` 64-bit-immediate expansion: ps2eeas chunks the constant
            # MSB-first (`ori rX,$zero,hi ; dsll rX,n ; ori rX,rX,lo ...`)
            # where ee-as emits lui/ori followed by fixed dsll16 steps.  Retail
            # matches ps2eeas at every one of the 551 strict-chain sites in the
            # monolith, and no *compiler* decision reaches this — 11 of the 13
            # cc1 builds emit a bare `dli` pseudo-op (notes/110; notes/64's
            # "different immediate-synth path" was an assembler, not a
            # compiler).  Opt-in per-TU only: on `.set noreorder` input the two
            # assemblers agree byte-for-byte except on reorder, where they
            # differ on 1 of 60 already-matched TUs (m2vlib_InitHn: ee-as
            # hoists `sdr` into a jal delay slot, ps2eeas will not split the
            # sdl/sdr pair, and retail matches ee-as there).
            if not PS2EEAS.exists():
                die(f"--assembler sn: ps2eeas.exe missing at {PS2EEAS} — "
                    f"run scripts/setup_toolchain.sh")
            if not WIBO.exists():
                die(f"--assembler sn: wibo missing at {WIBO} — "
                    f"run scripts/setup_toolchain.sh")
            # ps2eeas cannot parse `.pushsection`, which is how
            # include/include_asm.h's INCLUDE_ASM brackets each carved
            # function.  Detect it on the generated `.s` rather than on the C
            # source, so it catches the directive whatever emitted it
            # (INCLUDE_ASM, a raw __asm__ block, a hand-written .s input).
            # Dying here is deliberate: falling back to ee-as would assemble
            # the TU with the WRONG `dli` expansion and present it as this
            # route's output, which reads as "the C is wrong".
            if ".pushsection" in s_path.read_text():
                die("--assembler sn: ps2eeas cannot parse .pushsection; this "
                    "TU still contains INCLUDE_ASM. Carve the function "
                    "standalone, or use as: ee.")
            # -EL and -mabi= are BOTH rejected by ps2eeas (exit 3), which reads
            # as a crash rather than a rejected flag — do not add them.  They
            # are unnecessary anyway: ps2eeas emits e_flags 0x20924001 on
            # `.set noreorder` input, matching retail's ELF header exactly.
            # Deliberately do NOT touch WIBO_DEBUG: wibo tests for the
            # variable's PRESENCE, not its value, so setting it to "0" turns
            # its 326-line debug trace ON. Left unset, wibo is silent and
            # ps2eeas's own `file.s(N) : Error : ...` reaches the stderr run()
            # inherits — which is the whole ask in
            # notes/110.
            as_cmd = [str(WIBO), str(PS2EEAS), f"-G{args.sdata_thresh}"]
            as_stage = "ps2eeas"
        else:
            as_cmd = [
                str(EE_AS),
                "-EL",
                "-mips3",
                "-mcpu=5900",
                # -mabi=eabi makes ee-as emit ELF flag 0x4000 (eabi64), matching
                # the original SLUS_215.03 main ELF header flags (0x20924001).
                # Without this we get 0x20920001 (no eabi64 bit) and objdiff
                # scoring drifts.
                "-mabi=eabi",
                f"-G{args.sdata_thresh}",
            ]
            as_stage = "ee-as"
        # Forward -I include search paths to the assembler too.  INCLUDE_ASM(
        # folder, name) expands to `.include "folder/name.s"`; ee-as resolves
        # that through its own -I list (same as cpp0's -I list for #include).
        # Standard gcc-driver behaviour; needed for carving where
        # `.include "nonmatching/<name>.s"` resolves under build/asm/.
        for inc in args.includes:
            as_cmd.append(f"-I{inc}")
        # Additionally pass the *launch cwd* (= compile.py's cwd, i.e. the
        # repo root) as an -I to ee-as only.  splat's auto-generated
        # `include/include_asm.h` emits `.include "include/labels.inc"` and
        # `.include "include/macro.inc"` — paths that assume the assembler
        # runs with cwd=base_path (the splat convention).  We deliberately
        # run ee-as with cwd=tempdir to stabilize `.mdebug`'s `.file`
        # directive, which breaks that cwd-relative resolution.
        # Adding the launch cwd to ee-as's search path restores splat's
        # assumption without polluting cpp0's #include search path, and
        # without requiring a hand-edit of `include/include_asm.h` that
        # splat would stomp on every `splat split`.
        as_cmd.append(f"-I{LAUNCH_CWD}")
        if args.g:
            as_cmd.append("--gstabs")
        # Per-TU assembler flags (compile_units[].as_flags), every route.
        as_cmd += args.as_flags
        as_cmd += [s_name, "-o", str(output)]
        run(as_cmd, as_stage, cwd=td_path)
        if as_stage == "ps2eeas":
            # ps2eeas writes .symtab's sh_info one short of the first global
            # (it emits gcc2_compiled./__gnu_compiled_c as LOCAL *after* the
            # index it declares), which GNU ld rejects outright: ".symtab
            # local symbol at index 2 (>= sh_info of 2) / error adding
            # symbols: bad value".  Section contents are correct — this is
            # header metadata — so recomputing the field from the symbols'
            # own bindings is lossless and is what makes the route linkable
            # rather than merely scorable.  Same shape as mipsel-as-wrap.py
            # patching EF_MIPS_ABI on the gnu route.
            # Imported here rather than at module scope: it is shared with
            # sn-cc-wrap.py (one copy, not two), and the default route must
            # not fail to start because an unused sibling is absent.
            sys.path.insert(0, str(Path(__file__).resolve().parent))
            import ps2eeas_objfix
            try:
                ps2eeas_objfix.repair_symtab_info(output)
            except ps2eeas_objfix.ObjFixError as exc:
                die(f"ps2eeas: {exc}")

        # Optional: side-export intermediates for diff sessions
        if "i" in args.print_stage and not is_assembly:
            shutil.copy2(i_path, output.with_suffix(".i"))
        if "s" in args.print_stage and not is_assembly:
            shutil.copy2(s_path, output.with_suffix(".s"))

    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
