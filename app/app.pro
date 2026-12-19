TEMPLATE = app
QT += widgets
CONFIG += c++17
CONFIG -= app_bundle
TARGET = library_catalogue_app
M1 = $$PWD/../module1-242740/src
M2 = $$PWD/../module2-242776/src
M3 = $$PWD/../module3-242779/src
INCLUDEPATH += $$PWD $$M1 $$M2 $$M3 $$PWD/../common/include
SOURCES += main.cpp MainWindow.cpp ProcessGroupController.cpp \
    $$M1/catalogue/Catalogue.cpp $$M2/circulation/LoanManager.cpp \
    $$M3/integration/SearchCoordinator.cpp $$M3/index/SearchIndex.cpp $$M3/concurrency/SearchConcurrencyGate.cpp $$M3/concurrency/SearchService.cpp $$M3/concurrency/DetachedIndexBuilder.cpp $$M3/signals/IndexRefreshSignal.cpp $$M3/ipc/NdjsonFramer.cpp $$M3/ipc/CatalogueLookupPublisher.cpp $$M3/process/SearchProcessWorker.cpp
HEADERS += MainWindow.h ProcessGroupController.h
LIBS += -lpthread
