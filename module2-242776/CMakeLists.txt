add_executable(circulation_worker src/main.cpp)
target_include_directories(circulation_worker PRIVATE ${PROJECT_SOURCE_DIR}/common/include)
target_link_libraries(circulation_worker PRIVATE Threads::Threads)
target_compile_options(circulation_worker PRIVATE -Wall -Wextra -Wpedantic)
if(BUILD_TESTING)
    add_test(NAME circulation_foundation_self_test COMMAND circulation_worker --self-test)
endif()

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
