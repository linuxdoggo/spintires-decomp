#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tools="$PWD/.tools"
export PATH="$tools/python/cmake/data/bin:$tools/python/bin:$PATH"
platform="${1:-linux}"
dest="build/$platform"
sdl="$tools/sdl/x86_64-w64-mingw32"
args=()
case "$platform" in
    linux)
        if ! command -v g++ >/dev/null; then
            for compiler in /nix/store/*-gcc-wrapper-*/bin/g++; do
                if [[ -x "$compiler" ]]; then
                    export PATH="$(dirname "$compiler"):$PATH"
                    break
                fi
            done
        fi
        if [[ -f /usr/lib64/libSDL3.so.0 && ! -f /usr/include/SDL3/SDL.h ]]; then
            args+=(-DSDL_HEADERS="$sdl/include" -DSDL_RUNTIME=/usr/lib64/libSDL3.so.0)
        fi ;;
    windows)
        prefix="$tools/llvm-mingw/bin/x86_64-w64-mingw32"
        args+=(-DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=x86_64
               -DCMAKE_C_COMPILER="$prefix-clang" -DCMAKE_CXX_COMPILER="$prefix-clang++"
               -DCMAKE_RC_COMPILER="$prefix-windres" -DSDL3_DIR="$sdl/lib/cmake/SDL3") ;;
    *) echo "usage: $0 linux|windows" >&2; exit 1 ;;
esac
cmake -S . -B "$dest" -G Ninja -DCMAKE_BUILD_TYPE=Release "${args[@]}"
cmake --build "$dest" --parallel 5
if [[ "$platform" == linux && -x "$tools/elf/bin/patchelf" && -e /lib64/ld-linux-x86-64.so.2 ]]; then
    elf="$tools/elf/bin/patchelf"
    if [[ "$("$elf" --print-interpreter "$dest/spin-native")" == /nix/store/* ]]; then
        "$elf" --set-interpreter /lib64/ld-linux-x86-64.so.2 --remove-rpath "$dest/spin-native"
    fi
fi
