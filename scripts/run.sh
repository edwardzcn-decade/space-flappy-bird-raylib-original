#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$ROOT/build"

cmake -S "$ROOT" -B "$BUILD" -D CMAKE_BUILD_TYPE=Release
cmake --build "$BUILD"

BIN="$BUILD/space-flappy-bird"
if [[ -f "$BIN.exe" ]]; then
  BIN="$BIN.exe"
fi

"$BIN"
