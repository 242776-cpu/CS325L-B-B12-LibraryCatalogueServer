add_executable(search_worker src/main.cpp)
target_include_directories(search_worker PRIVATE ${PROJECT_SOURCE_DIR}/common/include)
target_link_libraries(search_worker PRIVATE Threads::Threads)
target_compile_options(search_worker PRIVATE -Wall -Wextra -Wpedantic)

add_library(search_index src/index/SearchIndex.cpp)
target_include_directories(search_index PUBLIC src ${PROJECT_SOURCE_DIR}/module1-242740/src)
target_link_libraries(search_index PUBLIC Threads::Threads)
target_compile_options(search_index PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_index_test tests/search_index_test.cpp)
target_link_libraries(search_index_test PRIVATE search_index)
target_compile_options(search_index_test PRIVATE -Wall -Wextra -Wpedantic)

add_library(search_concurrency
    src/concurrency/SearchConcurrencyGate.cpp
    src/concurrency/SearchService.cpp
    src/concurrency/DetachedIndexBuilder.cpp
    src/signals/IndexRefreshSignal.cpp
)
target_include_directories(search_concurrency PUBLIC src ${PROJECT_SOURCE_DIR}/module1-242740/src)
target_link_libraries(search_concurrency PUBLIC search_index Threads::Threads)
target_compile_options(search_concurrency PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_concurrency_test tests/search_concurrency_test.cpp)
target_link_libraries(search_concurrency_test PRIVATE search_concurrency)
target_compile_options(search_concurrency_test PRIVATE -Wall -Wextra -Wpedantic)

add_library(search_ipc_process
    src/ipc/NdjsonFramer.cpp
    src/ipc/CatalogueLookupPublisher.cpp
    src/ipc/GuiWorkerPipe.cpp
    src/process/SearchProcessWorker.cpp
)
target_include_directories(search_ipc_process PUBLIC src ${PROJECT_SOURCE_DIR}/common/include)
target_link_libraries(search_ipc_process PUBLIC Threads::Threads)
target_compile_options(search_ipc_process PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_query_worker src/process/search_query_worker.cpp)
add_executable(search_ipc_process_test tests/search_ipc_process_test.cpp)
target_link_libraries(search_ipc_process_test PRIVATE search_ipc_process)
target_compile_options(search_ipc_process_test PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_cache_test tests/search_cache_test.cpp)
target_include_directories(search_cache_test PRIVATE src)
target_compile_options(search_cache_test PRIVATE -Wall -Wextra -Wpedantic)
add_executable(search_cache_experiment src/algorithms/cache_experiment.cpp)
target_include_directories(search_cache_experiment PRIVATE src)
target_compile_options(search_cache_experiment PRIVATE -Wall -Wextra -Wpedantic)

if(BUILD_TESTING)
    add_test(NAME search_cache_test COMMAND search_cache_test)
    add_test(NAME search_ipc_process_test COMMAND search_ipc_process_test $<TARGET_FILE:search_query_worker>)
    add_test(NAME search_concurrency_test COMMAND search_concurrency_test)
    add_test(NAME search_foundation_self_test COMMAND search_worker --self-test)
    add_test(NAME search_index_test COMMAND search_index_test)
endif()
