#!/usr/bin/env bash
set -euo pipefail
F="module2-242776/CMakeLists.txt"
grep -q 'MODULE2_M3_M4_TARGETS' "$F" && { echo "M3/M4 targets already added"; exit 0; }
cat >> "$F" <<'CMAKE'

# MODULE2_M3_M4_TARGETS
add_executable(circulation_signal_threads_test
    tests/signals_threads_test.cpp
    src/signals/BookDeletionSignal.cpp
    src/circulation/CirculationThreads.cpp
    src/circulation/LoanManager.cpp
)
target_include_directories(circulation_signal_threads_test PRIVATE src)
target_link_libraries(circulation_signal_threads_test PRIVATE Threads::Threads)
add_test(NAME circulation_signal_threads_test COMMAND circulation_signal_threads_test)
CMAKE
echo "M3/M4 targets added."
