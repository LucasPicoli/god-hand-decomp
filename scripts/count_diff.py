#!/usr/bin/env python3
"""Count how far one function of a C unit is from retail.

    python3 scripts/count_diff.py <unit> <function> [--variant FILE]

Compiles FILE (default: the unit itself) with the unit's own settings from
compile_config.json, takes `.text.<function>` from the object and compares it
with retail's words for that function in asm/cod/000000.s. Run a full
`python3 compile.py` once first, so INCLUDE_ASM bodies in the unit resolve.

Output, one line:
  - "matches retail": every word equal.
  - "N words differ (of M)": same length, word i compared with word i.
  - "N for M instructions": different length; no word count, because one
    missing instruction shifts every word after it.

Relocated words are compared with the relocation's bits masked (the low 16 for
%hi/%lo, the low 26 for jal/j), so a wrong register in a %lo load still counts.
Main-ELF functions only; functions in a rel are not covered.
"""
from __future__ import annotations

import argparse
import dataclasses
import re
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
import compile as cpy  # noqa: E402

MONOLITHIC = ROOT / "asm" / "cod" / "000000.s"
_WORD_RE = re.compile(r"/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+\*/")
# R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16 -> low bits they fill.
_RELOC_BITS = {4: 26, 5: 16, 6: 16, 7: 16}


def retail_words(name: str, asm_text: str) -> tuple[int, list[int], list[int]]:
    """(vaddr, body words, trailing pad words) for `name` in the monolithic asm."""
    m = re.search(rf"^\s*glabel {re.escape(name)}\s*$", asm_text, re.M)
    if not m:
        sys.exit(f"{name}: no `glabel {name}` in {MONOLITHIC.relative_to(ROOT)}")
    end = asm_text.find(f"endlabel {name}", m.end())
    nxt = re.search(r"^\s*(glabel |\.align|nonmatching )", asm_text[m.end():], re.M)
    stop = end if end != -1 else (m.end() + nxt.start() if nxt else len(asm_text))
    hits = _WORD_RE.findall(asm_text[m.end():stop])
    if not hits:
        sys.exit(f"{name}: no instruction words found")
    pad: list[int] = []
    if end != -1:
        tail = asm_text[end:]
        nxt = re.search(r"^\s*(glabel |\.align|nonmatching )", tail, re.M)
        pad = [int.from_bytes(bytes.fromhex(w), "little")
               for _, w in _WORD_RE.findall(tail[:nxt.start()] if nxt else tail)]
    words = [int.from_bytes(bytes.fromhex(w), "little") for _, w in hits]
    return int(hits[0][0], 16), words, pad


def section_words(obj: bytes, section: str) -> tuple[list[int], dict[int, int]] | None:
    """(words, {word index: masked bits}) of `section` in an ELF32 LE object."""
    (shoff,) = struct.unpack_from("<I", obj, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", obj, 46)
    hdrs = [struct.unpack_from("<IIIIII", obj, shoff + i * shentsize) for i in range(shnum)]
    strtab_off = hdrs[shstrndx][4]

    def name(h):
        start = strtab_off + h[0]
        return obj[start:obj.index(b"\0", start)].decode()

    text = next((h for h in hdrs if name(h) == section), None)
    if text is None:
        return None
    raw = obj[text[4]:text[4] + text[5]]
    words = [int.from_bytes(raw[i:i + 4], "little") for i in range(0, len(raw) - 3, 4)]
    masks: dict[int, int] = {}
    for h in hdrs:
        if h[1] == 9 and name(h) == ".rel" + section:  # SHT_REL
            for off in range(h[4], h[4] + h[5], 8):
                r_offset, r_info = struct.unpack_from("<II", obj, off)
                bits = _RELOC_BITS.get(r_info & 0xFF)
                if bits and r_offset % 4 == 0:
                    masks[r_offset // 4] = bits
    return words, masks


def count(retail: list[int], pad: list[int], got: list[int], masks: dict[int, int]) -> tuple[str, list[int]]:
    """The one-line verdict and the indices of differing words."""
    # The build folds retail's alignment pad into the unit, so a match can
    # compile those pad words longer than the body.
    if pad and len(got) == len(retail) + len(pad) and got[len(retail):] == pad:
        got = got[:len(retail)]
    if len(got) != len(retail):
        return f"{len(got)} for {len(retail)} instructions", []
    diff = []
    for i, (r, g) in enumerate(zip(retail, got)):
        keep = ~((1 << masks.get(i, 0)) - 1) & 0xFFFFFFFF
        if r & keep != g & keep:
            diff.append(i)
    if not diff:
        return "matches retail", []
    noun = "word differs" if len(diff) == 1 else "words differ"
    return f"{len(diff)} {noun} (of {len(retail)})", diff


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("unit", help="the unit's path as compile.py sees it, e.g. src/cod/001ebb78.c")
    ap.add_argument("function", help="the function's name, as in its section attribute")
    ap.add_argument("--variant", type=Path, help="C file to compile in place of the unit")
    args = ap.parse_args()

    cfg = cpy.Config.load(cpy.resolve_config_path(None, None))
    rel = Path(args.unit)
    unit = next((u for u in cpy.discover(cfg) if u.kind == "c" and u.rel == rel), None)
    if unit is None:
        sys.exit(f"{args.unit}: not a C unit of this build")
    src = (args.variant or ROOT / rel).resolve()

    vaddr, retail, pad = retail_words(args.function, MONOLITHIC.read_text())
    with tempfile.TemporaryDirectory(prefix="count_diff-") as td:
        obj = Path(td) / "variant.o"
        try:
            cpy._cc(dataclasses.replace(unit, src=src, obj=obj), cfg, cpy.Logger(verbose=False))
        except cpy.BuildError:
            sys.exit(f"{src}: compile failed (compiler output above)")
        got = section_words(obj.read_bytes(), f".text.{args.function}")
    if got is None:
        sys.exit(f"{src}: no section .text.{args.function}")

    verdict, diff = count(retail, pad, *got)
    print(f"{args.function}: {verdict}")
    if diff:
        print("  at " + " ".join(f"0x{vaddr + 4 * i:X}" for i in diff))


if __name__ == "__main__":
    main()
