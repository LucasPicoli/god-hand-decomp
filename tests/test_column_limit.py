"""scripts/checks/column_limit.py: changed C lines stay within .clang-format's ColumnLimit.

Each test builds a throwaway git repository holding a copy of the check, a
.clang-format and a C file, so it needs nothing but git and Python.
"""
from __future__ import annotations

import os
import shutil
import subprocess
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parent.parent
CHECK = REPO_ROOT / "scripts" / "checks" / "column_limit.py"

LONG = "int x; /* " + "y" * 100 + " */\n"      # over 100 columns
SHORT = "int z;\n"


def git(repo: Path, *args: str) -> str:
    return subprocess.run(["git", *args], cwd=repo, check=True, capture_output=True,
                          text=True).stdout


@pytest.fixture
def repo(tmp_path: Path) -> Path:
    if shutil.which("git") is None:
        pytest.skip("git not installed")
    (tmp_path / "scripts" / "checks").mkdir(parents=True)
    shutil.copy(CHECK, tmp_path / "scripts" / "checks" / "column_limit.py")
    (tmp_path / ".clang-format").write_text("ColumnLimit: 100\nTabWidth: 4\n")
    (tmp_path / "a.c").write_text(LONG + SHORT)       # main already has a long line
    git(tmp_path, "init", "-q", "-b", "main")
    git(tmp_path, "config", "user.email", "t@example.com")
    git(tmp_path, "config", "user.name", "t")
    git(tmp_path, "add", "-A")
    git(tmp_path, "commit", "-q", "-m", "base")
    git(tmp_path, "checkout", "-q", "-b", "change")
    return tmp_path


def run(repo: Path, *args: str, base: str | None = "main") -> subprocess.CompletedProcess:
    env = {k: v for k, v in os.environ.items() if k != "DIFF_BASE"}
    if base is not None:
        env["DIFF_BASE"] = base
    return subprocess.run(["python3", "scripts/checks/column_limit.py", *args], cwd=repo,
                          env=env, capture_output=True, text=True)


def commit(repo: Path, path: str, text: str) -> None:
    (repo / path).write_text(text)
    git(repo, "add", "-A")
    git(repo, "commit", "-q", "-m", "change")


def test_added_long_line_fails(repo: Path) -> None:
    commit(repo, "b.h", SHORT + LONG)
    r = run(repo)
    assert r.returncode == 1, r.stdout + r.stderr
    assert "b.h:2: 113 columns" in r.stdout


def test_existing_long_line_untouched_passes(repo: Path) -> None:
    commit(repo, "a.c", LONG + SHORT + SHORT)
    r = run(repo)
    assert r.returncode == 0, r.stdout + r.stderr


def test_rewrapping_an_old_long_line_passes(repo: Path) -> None:
    commit(repo, "a.c", "int x;\n/* " + "y" * 90 + " */\n" + SHORT)
    assert run(repo).returncode == 0


def test_tabs_count_as_tab_width(repo: Path) -> None:
    commit(repo, "c.cc", "\t" * 25 + "x;\n")        # 102 columns, 27 characters
    assert run(repo).returncode == 1


def test_other_files_are_not_checked(repo: Path) -> None:
    commit(repo, "notes.md", LONG)
    assert run(repo).returncode == 0


def test_degenerate_range_with_explicit_base_is_void(repo: Path) -> None:
    assert run(repo, base="change").returncode == 2


def test_head_on_default_base_skips(repo: Path) -> None:
    git(repo, "checkout", "-q", "main")
    git(repo, "update-ref", "refs/remotes/origin/main", "main")
    assert run(repo, base=None).returncode == 77


def test_unknown_base_is_void(repo: Path) -> None:
    assert run(repo, base="no-such-ref").returncode == 2


def test_no_column_limit_is_void(repo: Path) -> None:
    (repo / ".clang-format").write_text("TabWidth: 4\n")
    assert run(repo).returncode == 2


def test_all_counts_every_long_line(repo: Path) -> None:
    r = run(repo, "--all")
    assert r.returncode == 0
    assert "1 line(s) over 100 columns in 1 of 1 .c/.cc/.h file(s)" in r.stdout


def test_default_base_prefers_upstream(repo: Path) -> None:
    # origin/main is the fork's own main, behind the change; upstream/main has it
    commit(repo, "b.h", LONG)
    git(repo, "update-ref", "refs/remotes/origin/main", "main")
    assert run(repo, base=None).returncode == 1
    git(repo, "update-ref", "refs/remotes/upstream/main", "change")
    assert run(repo, base=None).returncode == 77


def test_added_line_starting_with_plus_plus(repo: Path) -> None:
    commit(repo, "d.c", SHORT + "++ " + "y" * 100 + "\n")
    r = run(repo)
    assert r.returncode == 1
    assert "d.c:2: 103 columns" in r.stdout


def test_non_ascii_path(repo: Path) -> None:
    commit(repo, "é.c", LONG)
    r = run(repo)
    assert r.returncode == 1
    assert "é.c:1: 113 columns" in r.stdout


def test_fix_wraps_only_the_added_long_line(repo: Path) -> None:
    if shutil.which("clang-format") is None:
        pytest.skip("clang-format not installed")
    call = "    f(" + ", ".join(f"arg{i}" for i in range(20)) + ");\n"   # 140 columns
    commit(repo, "b.c", "void g(void) {\n" + call + "}\n")
    r = run(repo, "--fix")
    assert r.returncode == 0, r.stdout + r.stderr
    assert max(len(l) for l in (repo / "b.c").read_text().splitlines()) <= 100
    assert (repo / "a.c").read_text() == LONG + SHORT          # old long line untouched
