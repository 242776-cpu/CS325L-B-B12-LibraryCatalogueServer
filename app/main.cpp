// B12 Qt 5 desktop application (C++). One main window hosts the Catalogue,
// Circulation and Search & Index panels plus the process-group extra feature.
//
// SIGINT / SIGTERM handling (project requirement 2.1 M3 / 2.3):
// the handler only write()s one byte to a self-pipe, which is async-signal-safe.
// A QSocketNotifier on the read end turns it into a normal Qt event and closes
// the window, so every destructor runs: the process group is stopped and reaped,
// and no worker or FIFO is left behind.
#include "MainWindow.h"

#include <QApplication>
#include <QSocketNotifier>

#include <csignal>
#include <cerrno>
#include <cstring>
#include <unistd.h>

namespace {
int g_signalPipe[2] = {-1, -1};

extern "C" void onTerminate(int)
{
    const char byte = 1;
    const int saved = errno;
    (void)!write(g_signalPipe[1], &byte, 1);
    errno = saved;
}

bool installTerminationHandlers()
{
    if (pipe(g_signalPipe) != 0) return false;
    struct sigaction action;
    std::memset(&action, 0, sizeof action);
    action.sa_handler = onTerminate;
    sigemptyset(&action.sa_mask);
    action.sa_flags = SA_RESTART;
    return sigaction(SIGINT, &action, nullptr) == 0 && sigaction(SIGTERM, &action, nullptr) == 0;
}
} // namespace

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");

    if (!installTerminationHandlers())
        return 1;

    MainWindow window;
    QSocketNotifier notifier(g_signalPipe[0], QSocketNotifier::Read);
    QObject::connect(&notifier, &QSocketNotifier::activated, [&](int) {
        char byte;
        (void)!read(g_signalPipe[0], &byte, 1);
        window.close();   // runs ~MainWindow -> ~ProcessGroupController (stop + waitpid)
        app.quit();
    });

    window.show();
    const int rc = app.exec();
    close(g_signalPipe[0]);
    close(g_signalPipe[1]);
    return rc;
}
