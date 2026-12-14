#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$ROOT_DIR/build"
JOBS="$(sysctl -n hw.ncpu 2>/dev/null || nproc)"

if [[ $# -ne 1 || ( "$1" != "run" && "$1" != "comp" ) ]]; then
    printf 'Usage: %s {run|comp}\n' "$0" >&2
    exit 2
fi

if [[ -L "$BUILD_DIR" ]]; then
    printf 'Erreur : %s ne doit pas être un lien symbolique.\n' "$BUILD_DIR" >&2
    exit 1
fi

case "$1" in
    run)
        if [[ ! -d "$BUILD_DIR" ]]; then
            printf "Erreur : le dossier build n'existe pas. Lancez d'abord %s comp.\n" "$0" >&2
            exit 1
        fi
        make -C "$BUILD_DIR" -j"$JOBS"
        (cd "$BUILD_DIR" && ./application)
        ;;
    comp)
        mkdir -p "$BUILD_DIR"
        find "$BUILD_DIR" -mindepth 1 -maxdepth 1 -exec rm -rf -- {} +
        cd "$BUILD_DIR"
        cmake -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Release ..
        make -j"$JOBS"
        ;;
esac