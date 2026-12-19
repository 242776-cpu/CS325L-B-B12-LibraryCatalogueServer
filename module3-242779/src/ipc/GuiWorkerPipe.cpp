#include "../../../common/include/ipc/SafeWrite.h"
#include "ipc/GuiWorkerPipe.h"

#include <cerrno>
#include <cstring>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

namespace library::search::ipc {
namespace {
bool writeAll(int fd, const std::string& text)
{
    std::size_t offset = 0;
    while (offset < text.size()) {
        const auto count = b12Write(fd, text.data() + offset, text.size() - offset);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) return false;
        offset += static_cast<std::size_t>(count);
    }
    return true;
}
bool readLine(int fd, std::string& line)
{
    char ch = 0;
    for (;;) {
        const auto count = read(fd, &ch, 1);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) return false;
        if (ch == '\n') return true;
        if (line.size() >= 4096) return false;
        line.push_back(ch);
    }
}
void setError(std::string* error, const std::string& message) { if (error) *error = message; }
} // namespace

bool GuiWorkerPipe::roundTrip(const std::string& request, std::string& response,
                              std::string* errorMessage)
{
    if (request.empty() || request.find('\n') != std::string::npos || request.size() > 4096) {
        setError(errorMessage, "request must be a non-empty single line of at most 4096 bytes");
        return false;
    }
    int toChild[2], fromChild[2];
    if (pipe(toChild) != 0 || pipe(fromChild) != 0) {
        setError(errorMessage, std::string("pipe: ") + std::strerror(errno));
        return false;
    }
    const pid_t pid = fork();
    if (pid < 0) {
        setError(errorMessage, std::string("fork: ") + std::strerror(errno));
        close(toChild[0]); close(toChild[1]); close(fromChild[0]); close(fromChild[1]);
        return false;
    }
    if (pid == 0) {
        close(toChild[1]); close(fromChild[0]);
        std::string incoming;
        const bool received = readLine(toChild[0], incoming);
        const bool sent = received && writeAll(fromChild[1], "search-worker:" + incoming + "\n");
        close(toChild[0]); close(fromChild[1]);
        _exit(sent ? 0 : 2);
    }

    close(toChild[0]); close(fromChild[1]);
    const bool wrote = writeAll(toChild[1], request + "\n");
    close(toChild[1]);
    const bool read = wrote && readLine(fromChild[0], response);
    close(fromChild[0]);
    int status = 0;
    while (waitpid(pid, &status, 0) < 0) { if (errno != EINTR) { setError(errorMessage, "waitpid failed"); return false; } }
    if (!read || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        setError(errorMessage, "search worker pipe exchange failed"); return false;
    }
    return true;
}

} // namespace library::search::ipc
