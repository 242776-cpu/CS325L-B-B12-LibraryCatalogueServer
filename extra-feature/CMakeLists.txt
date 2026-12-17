add_executable(b12_graph_generator cpp_graph_generator.cpp)
target_compile_options(b12_graph_generator PRIVATE -Wall -Wextra -Wpedantic)

add_executable(process_group_controller_test
    process_group_controller_test.cpp
    ${PROJECT_SOURCE_DIR}/app/ProcessGroupController.cpp
    ${PROJECT_SOURCE_DIR}/app/ProcessGroupController.h
)
target_include_directories(process_group_controller_test PRIVATE ${PROJECT_SOURCE_DIR}/app)
target_compile_options(process_group_controller_test PRIVATE -Wall -Wextra -Wpedantic)

add_executable(process_group_experiment
    process_group_experiment.cpp
    ${PROJECT_SOURCE_DIR}/app/ProcessGroupController.cpp
    ${PROJECT_SOURCE_DIR}/app/ProcessGroupController.h
)
target_include_directories(process_group_experiment PRIVATE ${PROJECT_SOURCE_DIR}/app)
target_compile_options(process_group_experiment PRIVATE -Wall -Wextra -Wpedantic)

if(BUILD_TESTING)
    add_test(NAME process_group_controller_test COMMAND process_group_controller_test)
    set_tests_properties(process_group_controller_test PROPERTIES TIMEOUT 5)
endif()

add_custom_target(generate_experiment_graphs
    COMMAND ${CMAKE_COMMAND} -E make_directory
            ${PROJECT_SOURCE_DIR}/module1-242740/results
            ${PROJECT_SOURCE_DIR}/module3-242779/results
            ${PROJECT_SOURCE_DIR}/graphs/catalogue
            ${PROJECT_SOURCE_DIR}/graphs/circulation
            ${PROJECT_SOURCE_DIR}/graphs/search
            ${PROJECT_SOURCE_DIR}/graphs/extra-feature
    COMMAND $<TARGET_FILE:catalogue_memory_experiment>
            ${PROJECT_SOURCE_DIR}/module1-242740/results/fragmentation.csv
    COMMAND $<TARGET_FILE:circulation_scheduling_experiment>
            ${PROJECT_SOURCE_DIR}/graphs/circulation/fcfs_priority_waiting_time.csv
    COMMAND $<TARGET_FILE:search_cache_experiment>
            ${PROJECT_SOURCE_DIR}/module3-242779/results/lru_vs_fifo.csv
    COMMAND $<TARGET_FILE:process_group_experiment>
            ${PROJECT_SOURCE_DIR}/extra-feature/process_group_experiment.csv
    COMMAND $<TARGET_FILE:b12_graph_generator>
            ${PROJECT_SOURCE_DIR}/module1-242740/results/fragmentation.csv
            ${PROJECT_SOURCE_DIR}/graphs/circulation/fcfs_priority_waiting_time.csv
            ${PROJECT_SOURCE_DIR}/module3-242779/results/lru_vs_fifo.csv
            ${PROJECT_SOURCE_DIR}/extra-feature/process_group_experiment.csv
            ${PROJECT_SOURCE_DIR}/graphs
    DEPENDS b12_graph_generator process_group_experiment
            catalogue_memory_experiment circulation_scheduling_experiment
            search_cache_experiment
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    COMMENT "Running C++ experiments and generating SVG charts from their CSV results"
)

add_executable(application_workflow_test
    application_workflow_test.cpp
    ${PROJECT_SOURCE_DIR}/module1-242740/src/catalogue/Catalogue.cpp
    ${PROJECT_SOURCE_DIR}/module2-242776/src/circulation/LoanManager.cpp
)
target_include_directories(application_workflow_test PRIVATE
    ${PROJECT_SOURCE_DIR}/module1-242740/src
    ${PROJECT_SOURCE_DIR}/module2-242776/src
    ${PROJECT_SOURCE_DIR}/module3-242779/src
    ${PROJECT_SOURCE_DIR}/common/include
)
target_link_libraries(application_workflow_test PRIVATE search_coordinator Threads::Threads)
target_compile_options(application_workflow_test PRIVATE -Wall -Wextra -Wpedantic)

if(BUILD_TESTING)
    add_test(NAME application_workflow_test COMMAND application_workflow_test)
endif()
