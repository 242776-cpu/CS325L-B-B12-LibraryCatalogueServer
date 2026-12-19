#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${BUILD_DIR:-$ROOT/build}"
JOBS="${JOBS:-2}"

# The supplied backup may contain a CMake cache made at a different absolute
# path. Remove only that stale build directory, never source or Git history.
if [[ -f "$BUILD_DIR/CMakeCache.txt" ]] && \
   ! grep -Fqx "CMAKE_HOME_DIRECTORY:INTERNAL=$ROOT" "$BUILD_DIR/CMakeCache.txt"; then
  echo "Removing stale CMake cache at $BUILD_DIR (source path changed)."
  rm -rf "$BUILD_DIR"
fi

if ! pkg-config --exists Qt5Widgets; then
  echo "ERROR: Qt5 Widgets development files are missing." >&2
  echo "Run: ./scripts/install_ubuntu_deps.sh" >&2
  exit 2
fi

cmake -S "$ROOT" -B "$BUILD_DIR" \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_TESTING=ON \
  -DB12_BUILD_GUI=ON
cmake --build "$BUILD_DIR" --parallel "$JOBS"
ctest --test-dir "$BUILD_DIR" --output-on-failure

echo
echo "Build and tests completed. Launch with: ./scripts/run_app.sh"
bash "$ROOT/run.sh" --test
