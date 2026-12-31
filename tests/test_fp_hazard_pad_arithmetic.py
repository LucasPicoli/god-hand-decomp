"""The FDIV hazard pad must reach exactly two nops, whatever cc1 already emitted.

Retail's `div.s` sites carry two hazard nops. SN cc1 emits ONE of them itself, so
an all-or-nothing idempotency guard ("are BOTH slots already nops?") answers no,
adds the full pad, and the site ends with THREE. No rule combination could then
reach retail's two — measured on func_0020F3C0.

Both cc-wraps carried the same guard, so both are tested here.
"""
import importlib.util
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]


def _load(name):
    spec = importlib.util.spec_from_file_location(
        name.replace("-", "_"), ROOT / "scripts" / f"{name}.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


WRAPS = ["sn-cc-wrap", "ee-cc-wrap"]


def _pad_count(mod, existing_nops):
    """Nops directly above the div.s after the inserter runs."""
    body = ["\t.set reorder", "\tmtc1 $at,$f1"]
    body += ["\tnop"] * existing_nops
    body += ["\tdiv.s $f0,$f2,$f1"]
    out = mod._insert_ee_fp_hazard_nops("\n".join(body), ["fdiv"]).split("\n")
    div = next(i for i, l in enumerate(out) if l.strip().startswith("div.s"))
    n = 0
    while div - n - 1 >= 0 and out[div - n - 1].strip() == "nop":
        n += 1
    return n


@pytest.mark.parametrize("wrap", WRAPS)
@pytest.mark.parametrize("existing", [0, 1, 2])
def test_pad_reaches_exactly_two(wrap, existing):
    mod = _load(wrap)
    assert _pad_count(mod, existing) == 2, (
        f"{wrap}: {existing} pre-existing nop(s) must still yield exactly 2")


@pytest.mark.parametrize("wrap", WRAPS)
def test_prev_nop_run_counts_up_to_the_limit(wrap):
    mod = _load(wrap)
    lines = ["\tnop", "\tnop", "\tnop", "\tdiv.s $f0,$f2,$f1"]
    assert mod._prev_nop_run(lines, 3, 2) == 2   # capped at the limit
    assert mod._prev_nop_run(lines, 1, 2) == 1   # only one above index 1
    assert mod._prev_nop_run(lines, 0, 2) == 0   # nothing above index 0


if __name__ == "__main__":
    for w in WRAPS:
        m = _load(w)
        for e in (0, 1, 2):
            got = _pad_count(m, e)
            assert got == 2, f"{w}: {e} existing -> {got}"
        print(f"{w}: pad reaches exactly 2 from 0, 1 and 2 existing nops")
    print("OK")


# --- the `sqrt` rule: the mirror of `div` -----------------------------------
#
# `fdiv` pads div.s + sqrt.s + rsqrt.s; `div` pads div.s alone; `sqrt` pads
# sqrt.s + rsqrt.s alone. Four unmatched functions carry a PADDED sqrt.s and a
# BARE div.s in one body, which neither of the older two can express.

_MIXED_ASM = "\n".join([
    "\tmul.s\t$f1,$f1,$f5",
    "\tdiv.s\t$f2,$f2,$f0",
    "\tmov.s\t$f3,$f4",
    "\tsqrt.s\t$f0,$f12",
    "\tadd.s\t$f5,$f5,$f6",
])


def _nops_before(text, mnemonic):
    """Nops directly above the first *mnemonic* site."""
    head = text.split(mnemonic)[0].rstrip().split("\n")
    n = 0
    for line in reversed(head):
        if line.strip() == "nop":
            n += 1
        elif line.strip():
            break
    return n


@pytest.mark.parametrize("wrap", WRAPS)
@pytest.mark.parametrize("rule,want_div,want_sqrt", [
    ("fdiv", 2, 2),
    ("div",  2, 0),
    ("sqrt", 0, 2),
])
def test_rule_selects_the_instruction_class(wrap, rule, want_div, want_sqrt):
    mod = _load(wrap)
    inserter = getattr(mod, "_insert_ee_fp_hazard_nops", None) or \
        getattr(mod, "_insert_sn_fp_hazard_nops")
    out = inserter(_MIXED_ASM, rules=mod._parse_fp_hazard_rules(rule))
    assert _nops_before(out, "div.s") == want_div
    assert _nops_before(out, "sqrt.s") == want_sqrt


@pytest.mark.parametrize("wrap", WRAPS)
def test_sqrt_is_in_the_vocabulary_and_a_typo_still_dies(wrap):
    mod = _load(wrap)
    assert "sqrt" in mod._FP_RULES_KNOWN
    assert mod._parse_fp_hazard_rules("sqrt") == frozenset({"sqrt"})
    with pytest.raises(ValueError):
        mod._parse_fp_hazard_rules("sqrtt")


# --- the `fdivdep` rule: two nops unless the producer writes an operand -------

@pytest.mark.parametrize("wrap", WRAPS)
@pytest.mark.parametrize("before,want", [
    (["\tmul.s\t$f1,$f1,$f5"], 0),            # producer writes an operand
    (["\tcvt.s.w\t$f1,$f1"], 0),              # converts count as producers
    (["\tmul.s\t$f3,$f1,$f5"], 2),            # writes something else
    (["\tmtc1\t$at,$f1"], 2),                 # a move from a GPR is no producer
    (["\tmul.s\t$f1,$f1,$f5", "\tnop"], 1),   # nops are skipped: none added
    (["\tmul.s\t$f1,$f1,$f5", ".L1:"], 2),    # a label starts a new block
])
def test_fdivdep_exempts_only_an_operand_producer(wrap, before, want):
    mod = _load(wrap)
    text = "\n".join(before + ["\tdiv.s\t$f2,$f2,$f1"])
    out = mod._insert_ee_fp_hazard_nops(text, mod._parse_fp_hazard_rules("fdivdep"))
    assert _nops_before(out, "div.s") == want
    assert mod._insert_ee_fp_hazard_nops(
        out, mod._parse_fp_hazard_rules("fdivdep")) == out   # idempotent


@pytest.mark.parametrize("wrap", WRAPS)
def test_fdivdep_leaves_sqrt_and_noreorder_alone(wrap):
    mod = _load(wrap)
    rules = mod._parse_fp_hazard_rules("fdivdep")
    assert _nops_before(mod._insert_ee_fp_hazard_nops(_MIXED_ASM, rules), "sqrt.s") == 0
    text = "\t.set noreorder\n\tmtc1\t$at,$f1\n\tdiv.s\t$f2,$f2,$f1"
    assert mod._insert_ee_fp_hazard_nops(text, rules) == text


# --- the `divrun` rule: a run of divides is padded once ----------------------

def _nop_runs(text, needle="div.s"):
    """Nops directly above each `needle`, in order."""
    lines = [ln.strip() for ln in text.split("\n")]
    runs = []
    for i, ln in enumerate(lines):
        if ln.startswith(needle):
            n = 0
            while i - n > 0 and lines[i - n - 1] == "nop":
                n += 1
            runs.append(n)
    return runs


_DIV_A = "\tdiv.s\t$f12,$f12,$f21"
_DIV_B = "\tdiv.s\t$f13,$f13,$f20"


@pytest.mark.parametrize("wrap", WRAPS)
@pytest.mark.parametrize("rules,lines,want", [
    # func_00147C88 0x00147D08: only the first divide of the run is padded
    ("fdivdep,div1,divrun", ["\tlwc1\t$f13,40($16)", _DIV_A, _DIV_B], [2, 0]),
    ("fdivdep,div1", ["\tlwc1\t$f13,40($16)", _DIV_A, _DIV_B], [2, 2]),
    # func_00147C88 0x00147D30: a divide that reads the neg.s above it, one nop
    ("fdivdep,div1,divrun", ["\tneg.s\t$f12,$f12", _DIV_A, _DIV_B], [1, 0]),
    # func_002F34B0 0x002F3B30: a run of three
    ("fdivdep,divrun", ["\tlwc1\t$f3,12($sp)", _DIV_A, _DIV_B, _DIV_A], [2, 0, 0]),
    ("fdiv,divrun", ["\tlwc1\t$f3,12($sp)", _DIV_A, _DIV_B], [2, 0]),
    # anything between two divides, or a label, ends the run
    ("fdivdep,divrun", [_DIV_A, "\tlwc1\t$f13,40($16)", _DIV_B], [2, 2]),
    ("fdivdep,divrun", [_DIV_A, ".L1:", _DIV_B], [2, 2]),
    # it adds nothing by itself
    ("divrun", ["\tlwc1\t$f13,40($16)", _DIV_A, _DIV_B], [0, 0]),
])
def test_divrun_pads_a_run_of_divides_once(wrap, rules, lines, want):
    mod = _load(wrap)
    parsed = mod._parse_fp_hazard_rules(rules)
    out = mod._insert_ee_fp_hazard_nops("\n".join(lines), parsed)
    assert _nop_runs(out) == want
    assert mod._insert_ee_fp_hazard_nops(out, parsed) == out   # idempotent


@pytest.mark.parametrize("wrap", WRAPS)
def test_divrun_is_off_by_default_and_leaves_sqrt_alone(wrap):
    mod = _load(wrap)
    assert "divrun" in mod._FP_RULES_KNOWN
    assert "divrun" not in mod._FP_RULES_DEFAULT
    text = "\n".join([_DIV_A, "\tsqrt.s\t$f1,$f2", "\tsqrt.s\t$f3,$f4"])
    out = mod._insert_ee_fp_hazard_nops(text, mod._parse_fp_hazard_rules("fdiv,divrun"))
    assert _nop_runs(out, "sqrt.s") == [2, 2]


# --- the `divli` rule: a divide fed by the li.s above it takes one nop -------

_LI = "\tli.s\t$f1,1.0"
_DIV_LI = "\tdiv.s\t$f1,$f1,$f2"
_BRANCH = ["\t.set\tnoreorder", "\tbc1f\t$L62", "\tl.s\t$f4,16($sp)", "\t.set\treorder"]


@pytest.mark.parametrize("wrap", WRAPS)
@pytest.mark.parametrize("rules,lines,want", [
    # func_00300EF8 0x00301C08: only the load's own nop
    ("fdiv,divli", ["\tadd.s\t$f3,$f3,$f4", _LI, _DIV_LI], [1]),
    ("fdivdep,divli", [_LI, "\tdiv.s\t$f2,$f2,$f1"], [1]),
    ("fdiv", ["\tadd.s\t$f3,$f3,$f4", _LI, _DIV_LI], [2]),
    # cPartner_moveHover 0x00100DCC: the first instruction after a branch
    ("fdiv,divli", _BRANCH + [_LI, _DIV_LI], [2]),
    ("fdiv,divli", ["\tbc1f\t$L62", _LI, _DIV_LI], [2]),
    # func_00307B28 0x00308250: a label between the branch and the li.s
    ("fdiv,divli", _BRANCH + ["$L70:", _LI, _DIV_LI], [1]),
    # the li.s is the second instruction after the branch
    ("fdiv,divli", _BRANCH + ["\tadd.s\t$f3,$f3,$f4", _LI, _DIV_LI], [1]),
    # the li.s doesn't feed the divide, or isn't right above it
    ("fdiv,divli", ["\tli.s\t$f5,1.0", _DIV_LI], [2]),
    ("fdiv,divli", [_LI, "\tadd.s\t$f3,$f3,$f4", _DIV_LI], [2]),
    # it adds nothing by itself
    ("divli", [_LI, _DIV_LI], [0]),
])
def test_divli_gives_a_divide_fed_by_li_s_one_nop(wrap, rules, lines, want):
    mod = _load(wrap)
    parsed = mod._parse_fp_hazard_rules(rules)
    out = mod._insert_ee_fp_hazard_nops("\n".join(lines), parsed)
    assert _nop_runs(out) == want
    assert mod._insert_ee_fp_hazard_nops(out, parsed) == out
