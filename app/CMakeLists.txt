add_executable(library_catalogue_app
    main.cpp
    MainWindow.cpp
    MainWindow.h
)
target_link_libraries(library_catalogue_app PRIVATE Qt5::Widgets)
target_compile_options(library_catalogue_app PRIVATE -Wall -Wextra -Wpedantic)
