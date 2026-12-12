add_executable(catalogue_server
    src/main.cpp
    src/catalogue/Catalogue.cpp
)

target_include_directories(catalogue_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/common/include
)

target_link_libraries(catalogue_server PRIVATE Threads::Threads)

target_compile_options(catalogue_server PRIVATE
    -Wall -Wextra -Wpedantic
)

if(BUILD_TESTING)
    add_test(
        NAME catalogue_foundation_self_test
        COMMAND catalogue_server --self-test
    )
endif()
