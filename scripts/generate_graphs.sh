#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${BUILD_DIR:-$ROOT/build}"
JOBS="${JOBS:-$(nproc)}"

# The supplied backup may contain a CMake cache made at a different absolute
# path. Remove only that stale build directory, never source or Git history.
if [[ -f "$BUILD_DIR/CMakeCache.txt" ]] && \
   ! grep -Fqx "CMAKE_HOME_DIRECTORY:INTERNAL=$ROOT" "$BUILD_DIR/CMakeCache.txt"; then
  echo "Removing stale CMake cache at $BUILD_DIR (source path changed)."
  rm -rf "$BUILD_DIR"
fi

if [[ ! -f "$BUILD_DIR/CMakeCache.txt" ]]; then
  cmake -S "$ROOT" -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON -DB12_BUILD_GUI=OFF
fi
cmake --build "$BUILD_DIR" --target generate_experiment_graphs --parallel "$JOBS"
echo "Open the SVG charts in graphs/{catalogue,circulation,search,extra-feature}/."
