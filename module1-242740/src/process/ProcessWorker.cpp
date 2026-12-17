#include "process/ProcessWorker.h"

#include <cerrno>
#include <csignal>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {
volatile sig_atomic_t childFinished = 0;

void onChildSignal(int)
{
    childFinished = 1;
}
}

namespace library::catalogue {

ProcessResult ProcessWorker::run(const std::string& executablePath)
{
    ProcessResult result;
    if (executablePath.empty()) {
        return result;
    }

    struct sigaction action {};
    struct sigaction previousAction {};
    action.sa_handler = onChildSignal;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    if (sigaction(SIGCHLD, &action, &previousAction) == -1) {
        return result;
    }

    childFinished = 0;
    const pid_t child = fork();

    if (child == -1) {
        sigaction(SIGCHLD, &previousAction, nullptr);
        return result;
    }

    if (child == 0) {
        char* const arguments[] = {
            const_cast<char*>(executablePath.c_str()),
            nullptr
        };
        execv(executablePath.c_str(), arguments);
        _exit(127); // execv failed
    }

    result.started = true;
    int status = 0;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);

    result.finished = (waited == child) && (childFinished != 0);
    if (waited == child) {
        if (WIFEXITED(status)) {
            result.exitCode = WEXITSTATUS(status);
        } else if (WIFSIGNALED(status)) {
            result.signalNumber = WTERMSIG(status);
        }
    }

    sigaction(SIGCHLD, &previousAction, nullptr);
    return result;
}

} // namespace library::catalogue
