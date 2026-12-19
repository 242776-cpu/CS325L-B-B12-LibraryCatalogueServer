#include "../../../common/include/ipc/SafeWrite.h"
#include "ipc/GuiWorkerPipe.h"

#include <cerrno>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

namespace library::catalogue {
namespace {
bool writeAll(int fd, const std::string& value)
{
    std::size_t offset = 0;
    while (offset < value.size()) {
        const ssize_t count = b12Write(fd, value.data() + offset, value.size() - offset);
        if (count < 0) {
            if (errno == EINTR) continue;
            return false;
        }
        offset += static_cast<std::size_t>(count);
    }
    return true;
}

bool readLine(int fd, std::string& value)
{
    value.clear();
    char ch = '\0';
    while (true) {
        const ssize_t count = read(fd, &ch, 1);
        if (count == 0) return !value.empty();
        if (count < 0) {
            if (errno == EINTR) continue;
            return false;
        }
        if (ch == '\n') return true;
        value.push_back(ch);
    }
}
}

bool GuiWorkerPipe::roundTrip(const std::string& request, std::string& response)
{
    int guiToWorker[2];
    int workerToGui[2];
    if (pipe(guiToWorker) == -1) return false;
    if (pipe(workerToGui) == -1) {
        close(guiToWorker[0]);
        close(guiToWorker[1]);
        return false;
    }

    const pid_t child = fork();
    if (child == -1) {
        close(guiToWorker[0]); close(guiToWorker[1]);
        close(workerToGui[0]); close(workerToGui[1]);
        return false;
    }

    if (child == 0) {
        close(guiToWorker[1]);
        close(workerToGui[0]);
        std::string received;
        const bool ok = readLine(guiToWorker[0], received);
        const std::string reply = ok ? "WORKER_RECEIVED:" + received + "\n"
                                     : "WORKER_ERROR\n";
        const bool sent = writeAll(workerToGui[1], reply);
        close(guiToWorker[0]);
        close(workerToGui[1]);
        _exit(ok && sent ? 0 : 1);
    }

    close(guiToWorker[0]);
    close(workerToGui[1]);
    const bool sent = writeAll(guiToWorker[1], request + "\n");
    close(guiToWorker[1]);
    const bool received = readLine(workerToGui[0], response);
    close(workerToGui[0]);

    int status = 0;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);

    return sent && received && waited == child &&
           WIFEXITED(status) && WEXITSTATUS(status) == 0;
}
} // namespace library::catalogue
