#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
CMAKE_FILE="$ROOT/module1-242740/CMakeLists.txt"
MARKER="# MODULE1_M6_M7_TARGETS"
if grep -qF "$MARKER" "$CMAKE_FILE"; then
  echo "M6/M7 CMake targets already added."
  exit 0
fi
cat >> "$CMAKE_FILE" <<'CMAKE'

# MODULE1_M6_M7_TARGETS
add_executable(catalogue_memory_experiment
    src/algorithms/memory_experiment.cpp
    src/algorithms/MemoryAllocator.cpp
)
target_include_directories(catalogue_memory_experiment PRIVATE src/algorithms)

add_executable(catalogue_memory_allocator_test
    tests/memory_allocator_test.cpp
    src/algorithms/MemoryAllocator.cpp
)
target_include_directories(catalogue_memory_allocator_test PRIVATE src)

add_test(NAME catalogue_memory_allocator_test
         COMMAND catalogue_memory_allocator_test)

find_package(Qt5 REQUIRED COMPONENTS Widgets)
add_executable(catalogue_gui
    src/gui/main.cpp
    src/gui/CatalogueWindow.cpp
    src/gui/CatalogueWindow.h
    src/catalogue/Catalogue.cpp
)
target_include_directories(catalogue_gui PRIVATE src)
target_link_libraries(catalogue_gui PRIVATE Qt5::Widgets Threads::Threads)
CMAKE
echo "M6/M7 targets added to module1-242740/CMakeLists.txt"
