#!/usr/bin/env bash
# Generate progress/report.json via objdiff-cli, then print a one-screen
# headline summary suitable for commit messages or the session-end
# retail gate check.
#
# Usage:
#     scripts/progress.sh           # regenerate + print summary
#     scripts/progress.sh --quiet   # regenerate, print only matched_code_percent
#     scripts/progress.sh --no-regen   # use existing progress/report.json
#
# Wraps `tools/objdiff-cli report generate`.  No other state mutated; the
# outputs on disk are progress/report.json, unit_part_funcs.json and
# code_views.json.  All scoring conventions
# (NON_MATCHING markers, byte-level invariant elsewhere) are stable.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

OBJDIFF_CLI="$ROOT/tools/objdiff-cli"
REPORT="$ROOT/progress/report.json"
QUIET=0
REGEN=1

for arg in "$@"; do
    case "$arg" in
        --quiet)    QUIET=1 ;;
        --no-regen) REGEN=0 ;;
        -h|--help)
            sed -n '2,18p' "$0"
            exit 0
            ;;
        *)
            echo "unknown flag: $arg" >&2
            exit 2
            ;;
    esac
done

if [[ $REGEN -eq 1 ]]; then
    if [[ ! -x "$OBJDIFF_CLI" ]]; then
        echo "error: $OBJDIFF_CLI missing or not executable." >&2
        echo "  run scripts/setup_toolchain.sh to install it." >&2
        exit 1
    fi
    if [[ ! -f "$ROOT/objdiff.json" ]]; then
        echo "error: objdiff.json missing." >&2
        echo "  run: python compile.py --setup" >&2
        exit 1
    fi
    # A unit scores from its own .o, so that .o must be in the ELF's link.
    python3 - <<'PY' || exit 1
import json, re, sys
units = json.load(open("objdiff.json"))["units"]
linked = set(re.findall(r"build/\S+?\.o\b", open("build/SLUS_215.03.map").read()))
lost = [u["base_path"] for u in units if u.get("base_path")
        and not u["base_path"].startswith("build/rel/") and u["base_path"] not in linked]
if lost:
    sys.exit(f"error: {len(lost)} objdiff unit(s) score an object the link never used, "
             f"first {lost[0]}; run compile.py, or drop the unit")
PY
    mkdir -p "$(dirname "$REPORT")"
    # Keep objdiff's stderr: on a failure it is the only account of the cause.
    if ! err=$("$OBJDIFF_CLI" report generate -o "$REPORT" -f json-pretty 2>&1 >/dev/null); then
        echo "objdiff-cli report generate failed:" >&2
        printf '%s\n' "$err" | tail -20 >&2
        exit 1
    fi
    # Derive the "fully linked" (objdiff complete) axis into the report.
    python3 "$ROOT/scripts/mark_complete.py" >/dev/null \
        || { echo "mark_complete failed" >&2; exit 1; }
    # Score the progress categories per function (library vs engine).
    python3 "$ROOT/scripts/report_categories.py" >/dev/null \
        || { echo "report_categories failed" >&2; exit 1; }
    # decomp.dev labels each asm part unit from this manifest; carves renumber the parts.
    python3 "$ROOT/scripts/gen_part_funcs.py" >/dev/null \
        || { echo "gen_part_funcs failed" >&2; exit 1; }
    # The public code views render in CI from this file, since CI has no asm/.
    python3 "$ROOT/scripts/code_views.py" --save-data "$ROOT/progress/code_views.json" >/dev/null \
        || { echo "code_views failed" >&2; exit 1; }
    # The lint also runs in CI; run it here so a bad report is never committed.
    python3 "$ROOT/scripts/checks/report_lint.py" "$REPORT" >&2 \
        || { echo "report_lint failed" >&2; exit 1; }
fi

if [[ ! -f "$REPORT" ]]; then
    echo "error: $REPORT does not exist (re-run without --no-regen)." >&2
    exit 1
fi

# Pull headline numbers via python -- jq isn't a guaranteed dep here.
# Treat missing matched_* fields as 0 (objdiff omits them when nothing
# matches, which is exactly the zero-match baseline state).
read -r MATCHED_CODE TOTAL_CODE MATCHED_DATA TOTAL_DATA UNITS FUNCS \
    < <(python3 - "$REPORT" <<'PY'
import json, sys
with open(sys.argv[1]) as fh:
    m = json.load(fh).get("measures", {})
def num(k): return int(m.get(k, 0))
print(num("matched_code"), num("total_code"),
      num("matched_data"), num("total_data"),
      num("total_units"), num("total_functions"))
PY
)

pct() { python3 -c "n, d = $1, $2; print(f'{0.0 if d == 0 else 100.0 * n / d:.4f}')"; }

CODE_PCT="$(pct "$MATCHED_CODE" "$TOTAL_CODE")"
DATA_PCT="$(pct "$MATCHED_DATA" "$TOTAL_DATA")"

if [[ $QUIET -eq 1 ]]; then
    echo "$CODE_PCT"
    exit 0
fi

cat <<EOF
objdiff progress @ $(date -u +%Y-%m-%dT%H:%M:%SZ)
  units                 : $UNITS
  functions             : $FUNCS
  matched_code          : $MATCHED_CODE / $TOTAL_CODE bytes  ($CODE_PCT %)
  matched_data          : $MATCHED_DATA / $TOTAL_DATA bytes  ($DATA_PCT %)
  report                : $(realpath --relative-to="$ROOT" "$REPORT")
EOF
