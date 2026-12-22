#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/analysis-env.sh"
case "${1:-}" in
    Game.dll|SpinTires.exe)
        export REA_GHIDRA_PROJECT_PATH="$root/analysis/$1/original.gpr"
        shift ;;
esac
exec rea "$@"
