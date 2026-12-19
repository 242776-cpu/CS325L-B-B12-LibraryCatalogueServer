# Real C++ / Qt 5 application. Needs qtbase5-dev (see scripts/install_ubuntu_deps.sh).
if(TARGET Qt5::Widgets)
    set(CMAKE_AUTOMOC ON)
    add_executable(library_catalogue_app
        main.cpp
        MainWindow.cpp
        ProcessGroupController.cpp
        ${PROJECT_SOURCE_DIR}/module1-242740/src/catalogue/Catalogue.cpp
        ${PROJECT_SOURCE_DIR}/module2-242776/src/circulation/LoanManager.cpp
        ${PROJECT_SOURCE_DIR}/module3-242779/src/integration/SearchCoordinator.cpp
        ${PROJECT_SOURCE_DIR}/module3-242779/src/index/SearchIndex.cpp
        ${PROJECT_SOURCE_DIR}/module3-242779/src/concurrency/SearchConcurrencyGate.cpp
        ${PROJECT_SOURCE_DIR}/module3-242779/src/concurrency/SearchService.cpp
        ${PROJECT_SOURCE_DIR}/module3-242779/src/concurrency/DetachedIndexBuilder.cpp
        ${PROJECT_SOURCE_DIR}/module3-242779/src/signals/IndexRefreshSignal.cpp
        ${PROJECT_SOURCE_DIR}/module3-242779/src/ipc/NdjsonFramer.cpp
        ${PROJECT_SOURCE_DIR}/module3-242779/src/ipc/CatalogueLookupPublisher.cpp
        ${PROJECT_SOURCE_DIR}/module3-242779/src/process/SearchProcessWorker.cpp
    )
    target_include_directories(library_catalogue_app PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/module1-242740/src
        ${PROJECT_SOURCE_DIR}/module2-242776/src
        ${PROJECT_SOURCE_DIR}/module3-242779/src
        ${PROJECT_SOURCE_DIR}/common/include)
    target_link_libraries(library_catalogue_app PRIVATE Qt5::Widgets Threads::Threads)
endif()

# The Python lab (run.sh) stays available through a small launcher.
add_executable(library_catalogue_launcher launcher.cpp)
target_compile_definitions(library_catalogue_launcher PRIVATE LAB_ROOT="${PROJECT_SOURCE_DIR}")
