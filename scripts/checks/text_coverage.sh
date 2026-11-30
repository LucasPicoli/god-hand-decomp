#!/usr/bin/env bash
# Text coverage gate — thin wrapper.
#
# Fails when retail .text holds code that no objdiff function counts, outside
# the monolith's fragment and dlabel blocks. Logic lives in
# scripts/checks/text_coverage.py.
set -uo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
exec python3 "$ROOT/scripts/checks/text_coverage.py"
