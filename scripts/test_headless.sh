#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${BUILD_DIR:-$ROOT/build-headless}"
JOBS="${JOBS:-$(nproc)}"

# The supplied backup may contain a CMake cache made at a different absolute
# path. Remove only that stale build directory, never source or Git history.
if [[ -f "$BUILD_DIR/CMakeCache.txt" ]] && \
   ! grep -Fqx "CMAKE_HOME_DIRECTORY:INTERNAL=$ROOT" "$BUILD_DIR/CMakeCache.txt"; then
  echo "Removing stale CMake cache at $BUILD_DIR (source path changed)."
  rm -rf "$BUILD_DIR"
fi

cmake -S "$ROOT" -B "$BUILD_DIR" \
  -DCMAKE_BUILD_TYPE=Debug \
  -DBUILD_TESTING=ON \
  -DB12_BUILD_GUI=OFF
cmake --build "$BUILD_DIR" --parallel "$JOBS"
ctest --test-dir "$BUILD_DIR" --output-on-failure
