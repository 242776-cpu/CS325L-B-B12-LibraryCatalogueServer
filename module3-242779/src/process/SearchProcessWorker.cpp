#include "process/SearchProcessWorker.h"

#include <cerrno>
#include <cstring>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace library::search::process {
namespace {
void setError(std::string* error, const std::string& message) { if (error) *error = message; }
}

bool SearchProcessWorker::run(const std::string& executable, const std::string& query,
                              std::string& output, int* exitCode, std::string* errorMessage)
{
    if (executable.empty() || query.empty() || query.size() > 4096 || query.find('\n') != std::string::npos) {
        setError(errorMessage, "executable and a single-line query are required"); return false;
    }
    int outputPipe[2];
    if (pipe(outputPipe) != 0) { setError(errorMessage, std::string("pipe: ") + std::strerror(errno)); return false; }
    const pid_t pid = fork();
    if (pid < 0) { close(outputPipe[0]); close(outputPipe[1]); setError(errorMessage, "fork failed"); return false; }
    if (pid == 0) {
        close(outputPipe[0]);
        if (dup2(outputPipe[1], STDOUT_FILENO) < 0) _exit(126);
        close(outputPipe[1]);
        char* const args[] = {const_cast<char*>(executable.c_str()),
                              const_cast<char*>("--once"), const_cast<char*>(query.c_str()), nullptr};
        execv(executable.c_str(), args);
        _exit(127);
    }
    close(outputPipe[1]);
    output.clear();
    char buffer[512];
    for (;;) {
        const ssize_t count = read(outputPipe[0], buffer, sizeof(buffer));
        if (count < 0 && errno == EINTR) continue;
        if (count < 0) { setError(errorMessage, "read from search worker failed"); break; }
        if (count == 0) break;
        output.append(buffer, static_cast<std::size_t>(count));
        if (output.size() > 8192) { setError(errorMessage, "search worker output exceeded 8192 bytes"); break; }
    }
    close(outputPipe[0]);
    int status = 0;
    while (waitpid(pid, &status, 0) < 0) { if (errno != EINTR) { setError(errorMessage, "waitpid failed"); return false; } }
    const int code = WIFEXITED(status) ? WEXITSTATUS(status) : 128;
    if (exitCode) *exitCode = code;
    return code == 0 && !output.empty();
}

} // namespace library::search::process
