#!/usr/bin/env python3
"""Lines a change adds to .c, .cc and .h files stay within .clang-format's ColumnLimit.

Only added and changed lines are checked: main already has lines over the
limit (`column_limit.py --all` counts them), and they are left to be re-wrapped
when someone touches them. A line counts as changed when the diff against the
base adds it, so re-wrapping an old long line passes, and editing one without
re-wrapping fails.

The base is $DIFF_BASE; unset, it is upstream/main where that remote exists
(a fork's name for this repository) and origin/main otherwise. The lines
checked are those of `git diff BASE...HEAD`, the change since the merge base. Columns are counted
in characters, with tabs expanded to .clang-format's TabWidth (4 if unset).

Usage:
    scripts/checks/column_limit.py          # lines changed since DIFF_BASE
    scripts/checks/column_limit.py --all    # count every line over the limit at HEAD
    scripts/checks/column_limit.py --fix    # clang-format the changed lines that are over

Exit 0 = pass, 1 = a changed line is over the limit, 2 = examined nothing
(the base or the limit could not be determined, or the range is degenerate
while DIFF_BASE was set), 77 = nothing to check (not a git repository, or
HEAD is the default base itself).
"""
import os
import pathlib
import re
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
EXTS = (".c", ".cc", ".h")


def git(*args):
    r = subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    return r.returncode, r.stdout


def style():
    """ColumnLimit and TabWidth from .clang-format, or None when there is no limit."""
    try:
        text = (ROOT / ".clang-format").read_text()
    except OSError:
        return None, 4
    m = re.search(r"^ColumnLimit:\s*(\d+)\s*$", text, re.M)
    t = re.search(r"^TabWidth:\s*(\d+)\s*$", text, re.M)
    return (int(m.group(1)) if m else None), (int(t.group(1)) if t else 4)


def width(line, tab):
    return len(line.rstrip("\r\n").expandtabs(tab))


def count_all(limit, tab):
    rc, out = git("ls-files", "-z", "--", *(f"*{e}" for e in EXTS))
    if rc:
        print("column_limit: git ls-files failed — verdict void.", file=sys.stderr)
        return 2
    files = [f for f in out.split("\0") if f]
    lines = nfiles = 0
    for f in files:
        try:
            text = (ROOT / f).read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        n = sum(1 for l in text.split("\n") if width(l, tab) > limit)
        lines += n
        nfiles += n > 0
    print(f"column_limit: {lines} line(s) over {limit} columns in {nfiles} of "
          f"{len(files)} .c/.cc/.h file(s) at HEAD")
    return 0


def scan(revs, limit, tab):
    """(added lines, [(path, line, width) over the limit]) of `git diff -U0 <revs>`.
    revs (mb, HEAD) is `BASE...HEAD`; (mb,) is the merge base against the working tree."""
    rc, diff = git("-c", "core.quotepath=off", "diff", "-U0", "--no-color", "--no-ext-diff",
                   "--diff-filter=ACMR", *revs, "--", *(f"*{e}" for e in EXTS))
    if rc:
        raise RuntimeError("git diff failed")
    over, nadded, path, ln, prev = [], 0, None, 0, ""
    for l in diff.split("\n"):
        # a file header is "--- a/..." then "+++ b/..."; an added line that starts
        # with "++ " also reads "+++ ", so only the line after "--- " is a header
        header, prev = prev.startswith("--- ") and l.startswith("+++ "), l
        if header:
            path = l[6:] if l.startswith("+++ b/") else None
            continue
        m = re.match(r"@@ -\d+(?:,\d+)? \+(\d+)", l)
        if m:
            ln = int(m.group(1))
            continue
        if path and l.startswith("+"):
            nadded += 1
            w = width(l[1:], tab)
            if w > limit:
                over.append((path, ln, w))
            ln += 1
    return nadded, over


def wrap(over, mb, limit, tab):
    """--fix: clang-format only the over-long lines, then rescan the working tree.

    Wrapping changes whitespace only, so the bytes stay retail; the caller still
    rebuilds before committing to prove it."""
    files = {}
    for path, ln, _ in over:
        files.setdefault(path, []).append(ln)
    for path, lns in files.items():
        r = subprocess.run(["clang-format", "-i", *(f"--lines={n}:{n}" for n in lns), path],
                           cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            print(f"column_limit: clang-format failed on {path}: {r.stderr.strip()}",
                  file=sys.stderr)
    print(f"column_limit: --fix wrapped {len(over)} line(s) in {len(files)} file(s); "
          "rebuild, then commit them")
    return scan((mb,), limit, tab)


def main(argv):
    limit, tab = style()
    if limit is None:
        print("column_limit: .clang-format has no ColumnLimit — no limit to check, "
              "verdict void.", file=sys.stderr)
        return 2
    if git("rev-parse", "--git-dir")[0]:
        print("column_limit: not a git repository — skip.")
        return 77
    if argv[1:] == ["--all"]:
        return count_all(limit, tab)
    fix = argv[1:] == ["--fix"]
    if fix and shutil.which("clang-format") is None:
        print("column_limit: --fix needs clang-format on PATH.", file=sys.stderr)
        return 2
    if argv[1:] and not fix:
        print(__doc__, file=sys.stderr)
        return 2

    explicit = bool(os.environ.get("DIFF_BASE"))
    base = os.environ.get("DIFF_BASE")
    if not base:
        base = "upstream/main" if git("rev-parse", "--verify", "-q",
                                      "upstream/main^{commit}")[0] == 0 else "origin/main"
    rc, base_sha = git("rev-parse", "--verify", "-q", f"{base}^{{commit}}")
    rc2, head_sha = git("rev-parse", "--verify", "-q", "HEAD^{commit}")
    if rc or rc2:
        print(f"column_limit: base '{base}' or HEAD does not resolve to a commit — "
              "verdict void.", file=sys.stderr)
        return 2
    base_sha, head_sha = base_sha.strip(), head_sha.strip()
    rc, mb = git("merge-base", base_sha, head_sha)
    if rc:
        print(f"column_limit: no merge base between '{base}' and HEAD — verdict void.",
              file=sys.stderr)
        return 2
    if mb.strip() == head_sha:
        if explicit:
            print(f"column_limit: degenerate range — merge-base('{base}', HEAD) is HEAD, "
                  "so the diff examines nothing. Verdict void.", file=sys.stderr)
            return 2
        print(f"column_limit: HEAD is on {base}; no change to check — skip.")
        return 77

    mb = mb.strip()
    try:
        nadded, over = scan((mb, head_sha), limit, tab)
    except RuntimeError:
        print(f"column_limit: 'git diff {base}...HEAD' failed — verdict void.",
              file=sys.stderr)
        return 2
    if fix and over:
        nadded, over = wrap(over, mb, limit, tab)

    print(f"column_limit: {nadded} added line(s) in .c/.cc/.h files since "
          f"{base} ({base_sha[:12]}), limit {limit}")
    for path, ln, w in over:
        print(f"  {path}:{ln}: {w} columns")
    if over:
        sys.stdout.flush()
        print(f"\n{len(over)} added line(s) over .clang-format's ColumnLimit ({limit}); "
              f"wrap them. (Base: {base}; set DIFF_BASE to the branch this change "
              "merges into if that is another.)", file=sys.stderr)
        return 1
    print("  all within the limit")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
