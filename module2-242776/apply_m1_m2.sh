#!/usr/bin/env bash
set -euo pipefail
F="module2-242776/CMakeLists.txt"
grep -q 'MODULE2_M1_M2_TARGETS' "$F" && { echo "M1/M2 targets already added"; exit 0; }
cat >> "$F" <<'CMAKE'

# MODULE2_M1_M2_TARGETS
add_executable(circulation_borrow_worker src/process/borrow_worker.cpp)
add_executable(circulation_process_ipc_test
    tests/process_ipc_test.cpp
    src/process/BorrowProcessWorker.cpp
    src/ipc/GuiWorkerPipe.cpp
    src/ipc/CirculationFifoPublisher.cpp
)
target_include_directories(circulation_process_ipc_test PRIVATE src)
add_test(NAME circulation_process_ipc_test
         COMMAND circulation_process_ipc_test $<TARGET_FILE:circulation_borrow_worker>)
CMAKE
echo "M1/M2 targets added."
