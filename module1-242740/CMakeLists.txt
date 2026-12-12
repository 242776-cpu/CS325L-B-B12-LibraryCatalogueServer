add_executable(catalogue_server
    src/main.cpp
    src/catalogue/Catalogue.cpp
)
target_include_directories(catalogue_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/common/include
)
target_link_libraries(catalogue_server PRIVATE Threads::Threads)
target_compile_options(catalogue_server PRIVATE -Wall -Wextra -Wpedantic)

add_executable(catalogue_thread_workers_test
    tests/thread_workers_test.cpp
    src/catalogue/Catalogue.cpp
    src/catalogue/ThreadWorkers.cpp
)
target_include_directories(catalogue_thread_workers_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_link_libraries(catalogue_thread_workers_test PRIVATE Threads::Threads)
target_compile_options(catalogue_thread_workers_test PRIVATE -Wall -Wextra -Wpedantic)

add_executable(catalogue_process_worker src/process/catalogue_process_worker.cpp)
target_compile_options(catalogue_process_worker PRIVATE -Wall -Wextra -Wpedantic)

add_executable(catalogue_process_worker_test
    tests/process_worker_test.cpp
    src/process/ProcessWorker.cpp
)
target_include_directories(catalogue_process_worker_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_options(catalogue_process_worker_test PRIVATE -Wall -Wextra -Wpedantic)

add_executable(catalogue_ipc_test
    tests/ipc_test.cpp
    src/ipc/GuiWorkerPipe.cpp
    src/ipc/CatalogueFifoPublisher.cpp
)
target_include_directories(catalogue_ipc_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_options(catalogue_ipc_test PRIVATE -Wall -Wextra -Wpedantic)

if(BUILD_TESTING)
    add_test(NAME catalogue_foundation_self_test
             COMMAND catalogue_server --self-test)
    add_test(NAME catalogue_thread_workers_test
             COMMAND catalogue_thread_workers_test)
    add_test(NAME catalogue_process_worker_test
             COMMAND catalogue_process_worker_test $<TARGET_FILE:catalogue_process_worker>)
    add_test(NAME catalogue_ipc_test COMMAND catalogue_ipc_test)
endif()
