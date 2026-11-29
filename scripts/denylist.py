"""Shared regex patterns for the project's source-quality lint checks.

Defined once here so every check that uses them stays in agreement instead of
each carrying its own copy that can drift. Each entry is a structural shape; the
checks import the compiled patterns from this module. Storage, not policy — the
patterns are byte-for-byte what the checks used inline before centralization.
"""
from __future__ import annotations

import re

# --- forced-register pin ----------------------------------------------------- #
# A GCC explicit-register local (`register <type> x __asm__("$N")`). Matched
# anywhere on a line (NOT anchored) so a mid-line declaration cannot evade the
# check; callers strip comments first so prose mentions never count.
# GCC accepts three interchangeable spellings of the binding keyword —
# `__asm__`, `__asm`, and plain `asm` — all codegen-identical, so all three
# must be caught. The plain `asm` form in particular evaded BOTH this gate and
# the inline-asm gate (which deliberately exempts register bindings, deferring
# to this checker) until the alternation was added. The `\b` before the group
# stops an identifier that merely ends in `asm` (`foo_asm(`) from matching, and
# `[^;{}]` keeps the `register` and the `asm(` inside one statement so a bare
# `register` storage class on a preceding statement can't fuse with a later call.
FORCED_REG_RE = re.compile(r"\bregister\b[^;{}]*?\b(?:__asm__|__asm|asm)\s*\(")

# --- inline-asm keywords ----------------------------------------------------- #
# Each is anchored or word-bounded so it does not match identifiers that merely
# contain the substring `asm`. Order matters for the error message: the first
# match wins, so the more-specific patterns come first.
# The bare tokens, not the token plus `(`: GCC takes qualifiers between the
# keyword and the paren (`asm __volatile__ (`, `__asm volatile (`), and those
# spellings passed the old `asm\s*\(` patterns. `asm` is a keyword in gnu89 and
# string contents are stripped first, so a bare-token match is never an
# identifier.
INLINE_ASM_PATTERNS: tuple[tuple[str, "re.Pattern[str]"], ...] = (
    ("__asm__", re.compile(r"\b__asm__\b")),
    ("__asm", re.compile(r"\b__asm\b")),
    ("asm", re.compile(r"\basm\b")),
    ("#pragma asm", re.compile(r"^\s*#\s*pragma\s+asm\b", re.MULTILINE)),
)

# --- source normalisation shared by the asm and pin gates --------------------- #
# A backslash-newline splices two physical lines into one before tokenising, so
# `__as\<newline>m__` is the keyword `__asm__`. Scan the spliced text.
def join_line_splices(text: str) -> str:
    return re.sub(r"\\\r?\n", "", text)


# One left-to-right lexer pass: a `//` inside a string literal is not a comment,
# so comments and literals must be matched by the same alternation.
_COMMENT_OR_LITERAL_RE = re.compile(
    r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*', re.DOTALL)


def strip_c_comments_and_strings(text: str, keep_strings: bool = False) -> str:
    """Blank comments and literal contents; keep newlines so line numbers hold."""
    def blank(m: "re.Match[str]") -> str:
        s = m.group(0)
        if s[0] in "\"'":
            if keep_strings:
                return s
            return s[0] + re.sub(r"[^\n]", " ", s[1:-1]) + s[-1]
        return re.sub(r"[^\n]", " ", s)
    return _COMMENT_OR_LITERAL_RE.sub(blank, text)


# --- token pasting --------------------------------------------------------------- #
# `#define C(a,b) a##b` then `C(__as,m__)(...)` builds `__asm__` from parts no
# scanner sees whole. Flag a paste whose operands are both macro parameters, or
# whose literal operand is a piece of a keyword the gates look for.
# shortcut: a text heuristic, not a preprocessor; scanning cpp output (or cc1's
# `#APP` markers) is the full fix if a paste ever needs both operands as params.
_PASTE_KEYWORDS = ("__asm__", "__volatile__", "register")
_DEFINE_RE = re.compile(r"^\s*#\s*define\s+\w+\(([^)]*)\)(.*)$", re.MULTILINE)
_PASTE_RE = re.compile(r"(\w+)\s*##\s*(\w+)")


def find_suspicious_paste(text: str) -> str | None:
    """Return the first suspicious `a ## b` in ``text`` (comments stripped)."""
    for m in _DEFINE_RE.finditer(text):
        params = {p.strip().rstrip(".") for p in m.group(1).split(",")}
        params.discard("")
        for a, b in _PASTE_RE.findall(m.group(2)):
            if a in params and b in params:
                return f"{a} ## {b}"
            for lit in (x for x in (a, b) if x not in params):
                if any(lit in kw for kw in _PASTE_KEYWORDS):
                    return f"{a} ## {b}"
    return None

# --- identifier-suffix naming guard ------------------------------------------ #
# A short uppercase-letter + 1-2 digit (+ optional a-f) suffix appended to a
# CamelCase identifier. Two surface variants:
#   CONTENT — scanning free text / diffs: the label may sit mid-identifier
#     (preceded by a lowercase letter, the `<lower>W<NN>` fused form) OR stand
#     alone as its own word (a `W<NN>` token in a commit message). The lead-in
#     therefore accepts a lowercase letter, a word boundary, or string start;
#     it ends on a word boundary. (This comment intentionally uses the `W<NN>`
#     placeholder, never a real `W`+digit literal — otherwise this very file
#     would trip the gate it defines, as the runtime-built test fixtures avoid.)
#   NAME — scanning a single identifier: it may also sit at the very start and
#     ends at end-of-string.
# Case-SENSITIVE (capital `W` only): an uppercase letter + 1-2 digits
# discriminates a real wave label from all-caps acronyms (`HW2`), 3+-digit data
# symbols, and — crucially — ordinary lowercase code (`w2` vars, the vector `.w`
# component), which must never trip the broad net. A bare *lowercase* wave token
# in freeform prose is a deliberate non-catch for that reason; the private
# `snw\d` spelling (denylist_private.PROSE_TOKENS_RE) covers the lowercased form.
WAVE_LABEL_CONTENT_RE = re.compile(r"(?:^|[a-z_]|\b)W\d{1,2}[a-f]?(?=[A-Z]|_|\b)")
WAVE_LABEL_NAME_RE = re.compile(r"(?:^|[a-z_])W\d{1,2}[a-f]?(?=[A-Z]|_|$)")
