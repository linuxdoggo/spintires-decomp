#!/usr/bin/env bash
# Install the missing matching tools alongside the repo's analysis bootstrap.
set -euo pipefail
cd "$(dirname "$0")/.."
msi=${1:-.tools/downloads/VCForPython27.msi}
if [[ $(uname -sm) != 'Linux x86_64' ]]; then
    echo "These pinned binaries require Linux x86_64." >&2
    exit 1
fi
mkdir -p .tools/{downloads,decomp}
stage=$(mktemp -d .tools/setup.XXXXXXXX)
trap 'rm -r -- "$stage"' EXIT

verify() {
    local actual
    actual=$(sha256sum < "$1")
    if [[ ${actual%% *} != "$2" ]]; then
        echo "Unexpected SHA-256 for $1. Stopping without replacing it." >&2
        exit 1
    fi
}

install_release() {
    local target=".tools/decomp/$1"
    if [[ ! -e $target ]]; then
        curl -fsSL --retry 2 "$2" -o "$stage/$1"
        verify "$stage/$1" "$3"
        install -m 755 "$stage/$1" "$target"
    fi
    verify "$target" "$3"
    "$target" --version
}

if [[ ! -d .tools/msvc9 && -z ${MSVC9_DIR:-} ]]; then
    if [[ ! -f $msi ]]; then
        echo "Pass the path to VCForPython27.msi or configure MSVC9_DIR." >&2
        exit 1
    fi
    verify "$msi" 070474db76a2e625513a5835df4595df9324d820f9cc97eab2a596dcbc2f5cbf
    extract=(msiextract)
    if ! command -v msiextract >/dev/null; then
        extract=(nix shell nixpkgs#msitools --command msiextract)
    fi
    "${extract[@]}" -C "$stage/msi" "$msi" >/dev/null
    vc="$stage/msi/Microsoft/Visual C++ for Python/9.0"
    test -f "$vc/VC/bin/cl.exe"
    test -f "$vc/VC/bin/link.exe"
    mv "$vc" .tools/msvc9
fi
install_release wibo https://github.com/decompals/wibo/releases/download/1.3.0/wibo-x86_64 \
    450e321223362a4c09ddc8606f9d6a5722965c290661be20012a4933740dd3c3
install_release objdiff-cli https://github.com/encounter/objdiff/releases/download/v3.8.3/objdiff-cli-linux-x86_64 \
    e823ae932a56c68dcd86b68d12f2268c953e0c027402162c8a6dfa6a00d65008
PYTHONPATH=tools python3 -c 'import bootstrap; bootstrap.install("llvm-mingw.tar.xz")'
python3 orchestration/agents.py doctor
python3 tools/decomp_build.py --unit game/wheel_listener
