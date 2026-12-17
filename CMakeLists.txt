cmake_minimum_required(VERSION 3.16)

project(LibraryCatalogueServer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
find_package(Qt5 5.12 REQUIRED COMPONENTS Widgets)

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

# Add the GUI after the modules so it can link their targets.
add_subdirectory(app)

message(STATUS "Configured Library Catalogue Server - Group B12")
