#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);
    QApplication::setApplicationName("Library Catalogue Server");
    QApplication::setOrganizationName("CS325L-B-B12");

    MainWindow window;
    window.show();
    return application.exec();
}
