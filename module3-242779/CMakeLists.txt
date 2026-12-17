# Module 3 — Search & Index (Abdullah Nasir, 242779)

add_executable(search_worker src/main.cpp)
target_include_directories(search_worker PRIVATE ${PROJECT_SOURCE_DIR}/common/include)
target_link_libraries(search_worker PRIVATE Threads::Threads)
target_compile_options(search_worker PRIVATE -Wall -Wextra -Wpedantic)

add_library(search_index src/index/SearchIndex.cpp)
target_include_directories(search_index PUBLIC src ${PROJECT_SOURCE_DIR}/module1-242740/src)
target_link_libraries(search_index PUBLIC Threads::Threads)
target_compile_options(search_index PRIVATE -Wall -Wextra -Wpedantic)

add_library(search_os_support
    src/concurrency/SearchConcurrencyGate.cpp
    src/concurrency/SearchService.cpp
    src/concurrency/DetachedIndexBuilder.cpp
    src/signals/IndexRefreshSignal.cpp
    src/ipc/NdjsonFramer.cpp
    src/ipc/CatalogueLookupPublisher.cpp
    src/ipc/GuiWorkerPipe.cpp
    src/process/SearchProcessWorker.cpp
)
target_include_directories(search_os_support PUBLIC src ${PROJECT_SOURCE_DIR}/common/include ${PROJECT_SOURCE_DIR}/module1-242740/src)
target_link_libraries(search_os_support PUBLIC search_index Threads::Threads)
target_compile_options(search_os_support PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_query_worker src/process/search_query_worker.cpp)
target_compile_options(search_query_worker PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_index_test tests/search_index_test.cpp)
target_link_libraries(search_index_test PRIVATE search_index)
target_compile_options(search_index_test PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_concurrency_test tests/search_concurrency_test.cpp)
target_link_libraries(search_concurrency_test PRIVATE search_os_support)
target_compile_options(search_concurrency_test PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_ipc_process_test tests/search_ipc_process_test.cpp)
target_link_libraries(search_ipc_process_test PRIVATE search_os_support)
target_compile_options(search_ipc_process_test PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_cache_test tests/search_cache_test.cpp)
target_include_directories(search_cache_test PRIVATE src)
target_compile_options(search_cache_test PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_cache_experiment src/algorithms/cache_experiment.cpp)
target_include_directories(search_cache_experiment PRIVATE src)
target_compile_options(search_cache_experiment PRIVATE -Wall -Wextra -Wpedantic)

add_library(search_coordinator src/integration/SearchCoordinator.cpp)
target_include_directories(search_coordinator PUBLIC src ${PROJECT_SOURCE_DIR}/module1-242740/src ${PROJECT_SOURCE_DIR}/common/include)
target_link_libraries(search_coordinator PUBLIC search_os_support search_index Threads::Threads)
target_compile_options(search_coordinator PRIVATE -Wall -Wextra -Wpedantic)

add_executable(search_coordinator_test tests/search_coordinator_test.cpp ${PROJECT_SOURCE_DIR}/module1-242740/src/catalogue/Catalogue.cpp)
target_include_directories(search_coordinator_test PRIVATE src ${PROJECT_SOURCE_DIR}/module1-242740/src ${PROJECT_SOURCE_DIR}/common/include)
target_link_libraries(search_coordinator_test PRIVATE search_coordinator)
target_compile_options(search_coordinator_test PRIVATE -Wall -Wextra -Wpedantic)

if(BUILD_TESTING)
    add_test(NAME search_foundation_self_test COMMAND search_worker --self-test)
    add_test(NAME search_index_test COMMAND search_index_test)
    add_test(NAME search_concurrency_test COMMAND search_concurrency_test)
    add_test(NAME search_ipc_process_test COMMAND search_ipc_process_test $<TARGET_FILE:search_query_worker>)
    add_test(NAME search_cache_test COMMAND search_cache_test)
    add_test(NAME search_coordinator_test COMMAND search_coordinator_test)
endif()
