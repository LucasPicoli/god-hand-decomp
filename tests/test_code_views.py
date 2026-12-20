"""Unit tests for ``scripts/code_views.py``, the generator of the code view pages.

The parsers and the graph code take text, so they run without the gitignored
split. The last test needs the real one, and checks that every string in the
pages' data is a name or a label and that no page has a retail word as the split
writes it.
"""
from __future__ import annotations

import re

import pytest

from scripts import code_views
from scripts.code_views import heights, links_by_address, parse_data, parse_distance, parse_text

SPLIT = """\
glabel func_00100000
    /* 0 00100000 DEADBE01 */  jal        func_00100010
    /* 4 00100004 DEADBE02 */  addiu      $a0, $a0, %lo(D_00400000)
    /* 8 00100008 DEADBE03 */  jalr       $v0
    /* C 0010000C DEADBE04 */  j          .L00100000
endlabel func_00100000
    /* 10 0010000C 00000000 */  nop

/* Handwritten function */
glabel func_00100010
    /* 10 00100010 DEADBE05 */  j          func_00100018
endlabel func_00100010

dlabel func_00100018
    /* 18 00100018 DEADBE06 */  j          inner_00100024
dlabel D_0010001C
    /* 1C 0010001C DEADBE07 */  nop
enddlabel func_00100018

dlabel D_00100020
    /* 20 00100020 DEADBE08 */ .word 0x00000001
enddlabel D_00100020

glabel _$_3ios
    /* 24 00100024 DEADBE09 */  lui        $v0, %hi(D_00400010)
  alabel inner_00100024
    /* 28 00100028 DEADBE0A */  addiu      $v0, $v0, %lo(D_00400010)
endlabel _$_3ios
""".splitlines(keepends=True)

DATA = """\
dlabel D_00400000
    /* 0 00400000 10001000 */ .word func_00100010
    /* 4 00400004 00000000 */ .word 0x00000000
    /* 8 00400008 24001000 */ .word _$_3ios
enddlabel D_00400000

dlabel D_00400010
    /* 10 00400010 */ .asciz "5cEm00"
enddlabel D_00400010

dlabel D_00400020
    /* 20 00400020 */ .asciz "4cEm00"
enddlabel D_00400020
""".splitlines(keepends=True)


@pytest.fixture
def funcs():
    return parse_text(SPLIT, scored={"func_00100018"})


def test_parse_text_keeps_scored_dlabels_only(funcs):
    assert list(funcs) == ["func_00100000", "func_00100010", "func_00100018", "_$_3ios"]


def test_parse_text_sizes_exclude_padding_and_include_inner_labels(funcs):
    assert [func.size for func in funcs.values()] == [16, 4, 8, 8]


def test_parse_text_reads_calls_tail_jumps_and_flags(funcs):
    assert funcs["func_00100000"].calls == {"func_00100010"}      # not its own .L label
    assert funcs["func_00100010"].calls == {"func_00100018"}
    assert funcs["func_00100018"].calls == {"_$_3ios"}            # through its inner entry
    assert funcs["func_00100000"].indirect == 1
    assert [func.name for func in funcs.values() if func.handwritten] == ["func_00100010"]


def test_tables_class_names_and_links(funcs):
    tables, classes = parse_data(DATA, funcs)
    assert tables == {"D_00400000": ["func_00100010", "_$_3ios"]}
    assert classes == {"D_00400010": "cEm00"}                     # the wrong length is no class
    assert links_by_address(funcs, tables)["func_00100000"] == {"func_00100010", "_$_3ios"}


def test_vtable_class_is_the_last_name_its_type_info_loads():
    info = code_views.Func("info", refs=dict.fromkeys(["D_base", "D_own"]))
    funcs = {"info": info, "method": code_views.Func("method")}
    classes = {"D_base": "cObj", "D_own": "cEm00"}
    found = code_views.vtable_classes(funcs, {"vtable": ["info", "method"]}, classes)
    assert found == {"info": "cEm00", "method": "cEm00"}


def test_a_function_renamed_since_the_report_keeps_its_score():
    report = {"units": [{"name": "src/cod/a", "functions": [
        {"name": "old", "size": "8", "fuzzy_match_percent": 100}]}]}
    funcs = {"new": code_views.Func("new", addr=0x100000, size=8)}
    scores = code_views.read_scores(report)
    assert code_views.match_status(funcs, scores, {0x100000: "src/cod/a.c"}) == {"new": True}
    with pytest.raises(SystemExit, match="no score for new"):
        code_views.match_status(funcs, scores, {})


def test_heights_share_a_level_inside_a_loop():
    calls = {"top": {"a"}, "a": {"b"}, "b": {"a", "leaf"}, "leaf": set(), "other": {"leaf"}}
    assert heights(calls) == {"leaf": 0, "a": 1, "b": 1, "top": 2, "other": 1}


def test_heights_survive_a_chain_deeper_than_the_recursion_limit():
    calls = {str(n): {str(n + 1)} for n in range(5000)} | {"5000": set()}
    assert heights(calls)["0"] == 5000


@pytest.mark.parametrize("line, distance", [
    ("matches retail", (0, True)),
    ("1 word differs (of 106)", (1, True)),
    ("3 words differ (of 106)", (3, True)),
    ("105 for 106 instructions", (1, False)),
])
def test_parse_distance_takes_count_diff_output(line, distance):
    assert parse_distance(line) == distance


def test_parse_distance_rejects_anything_else():
    with pytest.raises(ValueError):
        parse_distance("98.5%")


@pytest.mark.parametrize("text", [
    "not json", "[]", '{"func_0BAD": {}}', '{"func_00100000": "x"}',
    '{"func_00100000": {"blockers": "x"}}', '{"func_00100000": {"count_diff": 3}}',
    '{"func_00100000": {"count_diff": "98%"}}',
])
def test_a_bad_notes_file_stops_the_run_with_its_name(tmp_path, text):
    path = tmp_path / "notes.json"
    path.write_text(text)
    with pytest.raises(SystemExit, match="notes.json"):
        code_views.read_notes(path, {"func_00100000"})


def test_every_page_has_its_source():
    for name, _ in code_views.PAGES + code_views.NOTES_PAGES:
        assert "<script>" in (code_views.HTML / f"{name}.html").read_text()


@pytest.mark.requires_monolith
def test_pages_agree_with_the_report_and_hold_no_retail_words(tmp_path):
    check_pages(code_views.collect(None), tmp_path)


def test_saved_data_is_current_and_renders_without_the_split(tmp_path):
    """CI publishes the pages from this file; progress.sh writes it with report.json."""
    saved = code_views.ROOT / "progress/code_views.json"
    check_pages(code_views.json.loads(saved.read_text()), tmp_path)


def check_pages(data, tmp_path):
    scores = code_views.read_scores(code_views.read_json("progress/report.json"))
    matched = sum(score.matched for score in scores.values())
    assert data["status"].count(code_views.MATCHED) == matched

    strings = {key for key, values in data.items()
               if isinstance(values, list) and any(isinstance(value, str) for value in values)}
    assert strings == {"name", "unit", "basis", "groups"}
    assert all(re.fullmatch(r"[\w$.]+", name) for name in data["name"])
    assert all(re.fullmatch(r"|[\w./+-]+\.\w+", unit) for unit in data["unit"])

    notes = code_views.noticed(data)
    written = code_views.render(data, notes, tmp_path)
    assert {path.stem for path in written} == {"index", *(name for name, _ in code_views.PAGES)}

    # The split writes each retail word as 8 hex digits. In the pages, only names hold such
    # runs: func_00100000 and src/cod/00100248.c.
    for path in written:
        runs = re.findall(r"(?<![0-9A-Za-z_/])[0-9A-Fa-f]{8}(?![0-9A-Za-z_])", path.read_text())
        assert not runs, path.name
