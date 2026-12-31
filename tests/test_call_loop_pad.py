"""`call_loop_pad`: the R5900 short-loop pad for loops ee-as leaves short.

ee-as pads a backward conditional loop to four instructions before the branch,
but not when the loop holds a call or another branch.  A case that names a
function has that loop's body, with the address of retail's pad; the back branch
is a plain `bne` unless the case is about it.
"""
import importlib.util
import pathlib

import pytest

ROOT = pathlib.Path(__file__).resolve().parents[1]


def _load(name, path):
    spec = importlib.util.spec_from_file_location(name, ROOT / path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


WRAPPERS = [_load("sn_cc_wrap", "scripts/sn-cc-wrap.py"),
            _load("ee_cc_wrap", "scripts/ee-cc-wrap.py")]


def _fenced(branch, slot):
    return ["\t.set\tnoreorder", f"\t{branch}", f"\t{slot}", "\t.set\treorder"]


def _pads(wrapper, lines):
    out = wrapper._insert_call_loop_pads("\n".join(lines)).split("\n")
    return sum(ln.strip() == "nop" for ln in out)


BACK = _fenced("bne\t$2,$0,$L1", "move\t$4,$2")

CASES = {
    # func_002BAE98, 0x2BAEE8: an unconditional branch out of the loop
    "b": (["$L1:", "\tsw\t$2,4($3)"] + _fenced("b\t$L9", "sw\t$0,4($16)")
          + ["$L2:"] + BACK, 1),
    # func_002BEBC8, 0x2BEC14: a conditional exit
    "conditional exit": (["$L1:", "\tlhu\t$2,0($17)"]
                         + _fenced("beql\t$2,$3,$L9", "lhu\t$3,2($17)")
                         + BACK, 1),
    # func_001346C8, 0x1346E4: the exit is first and has no explicit slot,
    # so ee-as gives it a nop
    "unfenced first": (["$L1:", "\tbeq\t$4,$0,$L9", "\tlw\t$2,0($4)"]
                       + BACK, 1),
    # ee-as may move the lw into the slot: size unknown, so left alone
    "unfenced later": (["$L1:", "\tlw\t$2,0($4)", "\tbeq\t$4,$0,$L9"]
                       + BACK, 0),
    # already four instructions
    "full": (["$L1:", "\tlw\t$2,0($4)", "\tlw\t$3,4($4)"]
             + _fenced("beq\t$3,$0,$L9", "move\t$5,$3") + BACK, 0),
    # the back branch has no explicit slot and follows a label
    "after label": (["$L1:"] + _fenced("bnel\t$2,$16,$L2", "lw\t$2,4($2)")
                    + _fenced("b\t$L9", "move\t$2,$16")
                    + ["$L2:", "\tbne\t$2,$0,$L1"], 0),
    # an epilogue jump
    "epilogue jump": (["$L1:"] + _fenced("j\t$31", "move\t$2,$0") + BACK, 2),
    # four instructions, the last in a noreorder block, and no label after it:
    # ee-as moves nothing out of the block, so the loop is full
    "full, after a block": (["$L1:", "\tlw\t$2,0($4)", "\tlw\t$3,4($4)"]
                            + _fenced("beq\t$3,$0,$L9", "sw\t$0,4($16)")
                            + ["\tbne\t$2,$0,$L1"], 0),
    # four instructions and a label before the back branch: ee-as moves nothing
    # across the label, so the loop is full
    "full, after a label": (["$L1:"]
                            + _fenced("beq\t$3,$0,$L9", "sw\t$0,4($16)")
                            + ["\tlw\t$2,0($4)", "\tlw\t$3,4($4)", "$L2:",
                               "\tbne\t$2,$0,$L1"], 0),
    # the back branch has no explicit slot: a single pad after a block stays,
    "one pad after a block": (["$L1:", "\tlw\t$2,0($4)"]
                              + _fenced("beq\t$3,$0,$L9", "sw\t$0,4($16)")
                              + ["$L2:", "\tbne\t$2,$0,$L1"], 1),
    # but the last of two goes into the slot, so it takes three
    "two pads after a block": (["$L1:"]
                               + _fenced("beq\t$3,$0,$L9", "sw\t$0,4($16)")
                               + ["\tbne\t$2,$0,$L1"], 3),
    # and so does a single one when the instruction before it is in no block
    "one pad after a label": (["$L1:"]
                              + _fenced("beq\t$3,$0,$L9", "sw\t$0,4($16)")
                              + ["\tlw\t$2,0($4)", "$L2:",
                                 "\tbne\t$2,$0,$L1"], 2),
    # ee-as moves nothing into the slot of a bc1 or a branch-likely
    "bc1 back branch": (["$L1:"] + _fenced("j\t$31", "move\t$2,$0")
                        + ["\tc.lt.s\t$f0,$f1", "\tbc1t\t$L1"], 1),
    "branch-likely back branch": (["$L1:"] + _fenced("j\t$31", "move\t$2,$0")
                                  + ["\tlw\t$2,0($4)", "\tbnel\t$2,$0,$L1"], 1),
    # a call with no explicit slot: as the branch above, first or left alone
    "unfenced call first": (["$L1:", "\tjal\tf"] + BACK, 2),
    "unfenced call later": (["$L1:", "\tlw\t$4,0($16)", "\tjal\tf"] + BACK, 0),
    # an outer loop around a one-instruction inner loop: ee-as pads the inner one,
    # and that makes the outer one long enough
    "inner loop": (["$L1:", "$L2:", "\taddu\t$8,$8,$9"]
                   + _fenced("bne\t$8,$0,$L2", "move\t$5,$3") + BACK, 0),
    # ee-as pads this one itself
    "no branch or call": (["$L1:", "\tlw\t$2,0($4)"] + BACK, 0),
    "call": (["$L1:"] + _fenced("jal\tf", "move\t$4,$16") + BACK, 2),
}


@pytest.mark.parametrize("wrapper", WRAPPERS, ids=["sn", "ee"])
@pytest.mark.parametrize("name", CASES)
def test_pads(wrapper, name):
    lines, want = CASES[name]
    assert _pads(wrapper, lines) == want


def test_wrappers_agree():
    for lines, _ in CASES.values():
        a, b = (w._insert_call_loop_pads("\n".join(lines)) for w in WRAPPERS)
        assert a == b


@pytest.mark.parametrize("wrapper", WRAPPERS, ids=["sn", "ee"])
def test_plain_loop_for_ps2eeas(wrapper):
    # func_002022D0, 0x207D28: ps2eeas pads no loop, so the pass pads a plain one too
    lines = ["$L1:", "\tsw\t$0,0($2)", "\taddu\t$3,$3,-1"] + _fenced("bgez\t$3,$L1", "addu\t$2,$2,-4")
    text = "\n".join(lines)
    padded = wrapper._insert_call_loop_pads(text, True)
    assert padded.count("\tnop") == 2
    assert wrapper._insert_call_loop_pads(padded, True) == padded
    assert wrapper._insert_call_loop_pads(text) == text


def test_wrappers_agree_plain():
    for lines, _ in CASES.values():
        a, b = (w._insert_call_loop_pads("\n".join(lines), True) for w in WRAPPERS)
        assert a == b
