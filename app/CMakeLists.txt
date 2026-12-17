add_executable(library_catalogue_app
    ProcessGroupController.cpp
    ProcessGroupController.h
    main.cpp
    MainWindow.cpp
    MainWindow.h
    ${PROJECT_SOURCE_DIR}/module1-242740/src/catalogue/Catalogue.cpp
    ${PROJECT_SOURCE_DIR}/module2-242776/src/circulation/LoanManager.cpp
)
target_include_directories(library_catalogue_app PRIVATE
    ${PROJECT_SOURCE_DIR}/module1-242740/src
    ${PROJECT_SOURCE_DIR}/module2-242776/src
    ${PROJECT_SOURCE_DIR}/module3-242779/src
)
target_link_libraries(library_catalogue_app PRIVATE Qt5::Widgets search_coordinator Threads::Threads)
target_compile_options(library_catalogue_app PRIVATE -Wall -Wextra -Wpedantic)
