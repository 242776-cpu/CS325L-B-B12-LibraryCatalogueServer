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

if(BUILD_TESTING)
    add_test(NAME search_concurrency_test COMMAND search_concurrency_test)
    add_test(NAME search_foundation_self_test COMMAND search_worker --self-test)
    add_test(NAME search_index_test COMMAND search_index_test)
endif()
