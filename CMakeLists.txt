cmake_minimum_required(VERSION 3.16)

project(LibraryCatalogueServer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(B12_BUILD_GUI "Build the Qt 5 desktop application and Module 1 GUI" ON)

find_package(Threads REQUIRED)
if(B12_BUILD_GUI)
    find_package(Qt5 5.12 REQUIRED COMPONENTS Widgets)
endif()

include(CTest)

# Each module is independently maintained by its assigned member.
foreach(module_dir IN ITEMS
    module1-242740
    module2-242776
    module3-242779
)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${module_dir}/CMakeLists.txt")
        add_subdirectory("${module_dir}")
    endif()
endforeach()

# The experiment renderer is a standalone C++17 utility; it reads real CSV data.
add_subdirectory(extra-feature)

# Keep C/C++ assert-based test checks active even in Release builds.  CMake
# normally defines NDEBUG for Release, which would otherwise compile away
# test expressions (including signal-handler installation calls).
if(BUILD_TESTING AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(test_target IN ITEMS
        catalogue_server
        catalogue_thread_workers_test
        catalogue_process_worker_test
        catalogue_ipc_test
        catalogue_memory_allocator_test
        circulation_worker
        circulation_process_ipc_test
        circulation_signal_threads_test
        circulation_sync_scheduler_test
        search_worker
        search_index_test
        search_concurrency_test
        search_ipc_process_test
        search_cache_test
        search_coordinator_test
        process_group_controller_test
        application_workflow_test
    )
        if(TARGET ${test_target})
            target_compile_options(${test_target} PRIVATE -UNDEBUG)
        endif()
    endforeach()
endif()

# Qt is optional only for headless test environments. The normal Ubuntu
# desktop build keeps this option ON and produces the full GUI executable.
if(B12_BUILD_GUI)
    add_subdirectory(app)
endif()

message(STATUS "Configured Library Catalogue Server B12 (GUI: ${B12_BUILD_GUI})")
