"""Evasions of the forced-register and assembly gates found in review. Each case
once passed every scanner, and the gate must now catch it."""
from __future__ import annotations

import sys
from pathlib import Path

import pytest

REPO = Path(__file__).resolve().parent.parent
for p in (str(REPO), str(REPO / "scripts")):
    if p not in sys.path:
        sys.path.insert(0, p)

import check_forced_regs as cfr  # noqa: E402
from scripts import denylist  # noqa: E402

PIN_EVASIONS = {
    "slashes in a string": 'const char *u = "http://x"; register int *v __asm__("$3");',
    "comment opener in a string": 'const char *a = "/*"; register int *v asm("$3"); const char *b = "*/";',
    "splice": 'regis\\\nter int *v __asm__("$3");',
}


@pytest.mark.parametrize("src", PIN_EVASIONS.values(), ids=PIN_EVASIONS.keys())
def test_pin_evasion_counted(src):
    assert len(cfr.PIN_RE.findall(cfr.strip_comments(src))) == 1


def test_pin_in_a_comment_is_not_counted():
    src = '/* register int *v __asm__("$3"); */\n// register int *w asm("$4");\n'
    assert cfr.PIN_RE.findall(cfr.strip_comments(src)) == []


@pytest.mark.parametrize("text", [
    "asm __volatile__(", "__asm volatile(", "__asm __volatile__(", "asm(", "__asm__ volatile("])
def test_every_asm_spelling_matches(text):
    assert any(p.search(text) for _, p in denylist.INLINE_ASM_PATTERNS)


def test_identifiers_that_contain_asm_do_not_match():
    assert not any(p.search("int foo_asm(int asm_x); INCLUDE_ASM") for _, p in denylist.INLINE_ASM_PATTERNS)


def test_line_splice_joins_a_keyword():
    assert denylist.join_line_splices("__as\\\nm__") == "__asm__"


@pytest.mark.parametrize("text,bad", [
    ("#define C(a, b) a##b", True),
    ("#define C(a) a##m__", True),
    ("#define V(self, m) ((self)->m##Delta)", False),
])
def test_token_paste(text, bad):
    assert (denylist.find_suspicious_paste(text) is not None) == bad


def test_hand_written_asm_cannot_own_a_carve(tmp_path, monkeypatch):
    from scripts.checks import registers
    (tmp_path / "src").mkdir()
    (tmp_path / "include").mkdir()
    (tmp_path / "src" / "a.c").write_text(
        '/* INCLUDE_ASM("tools", x) in a comment is fine */\n'
        'INCLUDE_ASM("nonmatching", f);\nINCLUDE_ASM("tools", g);\n'
        '#define D "nonmatching"\nINCLUDE_ASM(D, h);\nINCLUDE_A\\\nSM("tools", k);\n')
    (tmp_path / "compile_config.json").write_text(
        '{"carved_funcs": [{"name": "g", "tu": "src/g.s"}, {"name": "f", "tu": "src/a.c"}]}')
    monkeypatch.setattr(registers, "ROOT", tmp_path)
    folders = registers.include_asm_folders()
    assert len(folders) == 3 and '"tools"' in folders[0] and "D" in folders[1]
    assert len(registers.asm_owned_carves(set())) == 1
    assert registers.asm_owned_carves({"src/g.s"}) == []
