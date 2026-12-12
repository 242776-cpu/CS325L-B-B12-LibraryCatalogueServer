#include "BorrowProcessWorker.h"
#include <cerrno>
#include <sys/wait.h>
#include <unistd.h>
namespace library::circulation {
ProcessResult BorrowProcessWorker::run(const std::string& executable,
                                        const std::string& bookId,
                                        const std::string& borrowerId) {
    ProcessResult result;
    if (executable.empty() || bookId.empty() || borrowerId.empty()) return result;
    const pid_t pid = fork();
    if (pid < 0) return result;
    if (pid == 0) {
        execl(executable.c_str(), executable.c_str(), bookId.c_str(),
              borrowerId.c_str(), static_cast<char*>(nullptr));
        _exit(127);
    }
    result.started = true;
    int status = 0;
    pid_t waited;
    do { waited = waitpid(pid, &status, 0); } while (waited < 0 && errno == EINTR);
    if (waited < 0) { result.started = false; return result; }
    if (WIFEXITED(status)) result.exitCode = WEXITSTATUS(status);
    if (WIFSIGNALED(status)) result.signalNumber = WTERMSIG(status);
    return result;
}
}
