#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/analysis-env.sh"
case "${1:-}" in
    SpinTires.exe|Game.dll) name="$1" ;;
    *) echo "usage: $0 SpinTires.exe|Game.dll [export|seed|switches|incremental]" >&2; exit 1 ;;
esac
target="$root/Spintires/$name"
out="$root/analysis/$name"
mkdir -p "$out"
cd "$out"
headless=("$GHIDRA_INSTALL_DIR/support/analyzeHeadless" "$out" original -max-cpu 6)
if [[ ! -e original.gpr ]]; then
    sha256sum "$target" > original.sha256
    "${headless[@]}" -import "$target" > import.log 2>&1 || { tail -50 import.log; exit 1; }
    tail -10 import.log
fi
sha256sum -c original.sha256
if [[ "${2:-}" == seed ]]; then
    python3 "$root/tools/seed.py" "$name" "${3:-}"
    "${headless[@]}" -process "$name" -noanalysis -scriptPath "$root/tools" \
        -postScript SeedFunctions.java "$out/entry-points.tsv" > seed.log 2>&1 || { tail -50 seed.log; exit 1; }
    tail -10 seed.log
    grep -q 'functions; .* unresolved' seed.log
fi
if [[ "${2:-}" == switches ]]; then
    "${headless[@]}" -process "$name" -noanalysis -scriptPath "$root/tools" \
        -postScript RecoverSwitches.java "$out/switches.tsv" > switches.log 2>&1 || { tail -30 switches.log; exit 1; }
    tail -6 switches.log
    grep -q 'Validated .* switch tables' switches.log
fi
if [[ "${2:-}" == export || "${2:-}" == incremental ]]; then
    "${headless[@]}" -process "$name" -noanalysis -readOnly -scriptPath "$root/tools" \
        -postScript ExportFunctions.java "$out" "$2" > export.log 2>&1 || { tail -50 export.log; exit 1; }
    tail -12 export.log
    test -s functions.tsv
fi
