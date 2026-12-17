#!/usr/bin/env bash
set -euo pipefail
F="module2-242776/CMakeLists.txt"
grep -q 'MODULE2_M5_M6_TARGETS' "$F" && { echo "M5/M6 targets already added"; exit 0; }
cat >> "$F" <<'CMAKE'

# MODULE2_M5_M6_TARGETS
add_executable(circulation_sync_scheduler_test
    tests/sync_scheduler_test.cpp
    src/sync/BorrowLimiter.cpp
    src/algorithms/Scheduler.cpp
)
target_include_directories(circulation_sync_scheduler_test PRIVATE src)
target_link_libraries(circulation_sync_scheduler_test PRIVATE Threads::Threads)
add_test(NAME circulation_sync_scheduler_test COMMAND circulation_sync_scheduler_test)

add_executable(circulation_scheduling_experiment
    src/algorithms/scheduling_experiment.cpp
    src/algorithms/Scheduler.cpp
)
target_include_directories(circulation_scheduling_experiment PRIVATE src)
CMAKE
echo "M5/M6 targets added."
