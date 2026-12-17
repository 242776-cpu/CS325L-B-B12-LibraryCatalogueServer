#include "ProcessGroupController.h"

#include <cerrno>
#include <csignal>
#include <chrono>
#include <sys/wait.h>
#include <unistd.h>

ProcessGroupController::~ProcessGroupController()
{
    stop();
}

bool ProcessGroupController::running() const
{
    return groupId_ > 0 && !workers_.empty();
}

bool ProcessGroupController::start(int workerCount)
{
    if (running() || workerCount < 1 || workerCount > 64)
        return false;

    for (int i = 0; i < workerCount; ++i) {
        const pid_t pid = fork();
        if (pid < 0) {
            stop();
            return false;
        }

        if (pid == 0) {
            // The first child leads the group; later children join it.
            const pid_t targetGroup = groupId_ > 0 ? groupId_ : 0;
            if (setpgid(0, targetGroup) < 0)
                _exit(1);

            for (;;)
                ::pause();
        }

        if (groupId_ < 0)
            groupId_ = pid;

        // Set the child's group from the parent too, closing the usual
        // parent/child scheduling race. EACCES/ESRCH can mean the child has
        // already completed the corresponding setpgid/exec transition.
        if (setpgid(pid, groupId_) < 0 && errno != EACCES && errno != ESRCH) {
            workers_.push_back(pid);
            stop();
            return false;
        }
        workers_.push_back(pid);
    }

    return true;
}

bool ProcessGroupController::pause()
{
    return running() && kill(-groupId_, SIGSTOP) == 0;
}

bool ProcessGroupController::resume()
{
    return running() && kill(-groupId_, SIGCONT) == 0;
}

double ProcessGroupController::stop()
{
    if (!running())
        return 0.0;

    const auto begin = std::chrono::steady_clock::now();

    // SIGTERM is not delivered to stopped processes until they are continued.
    // Always resume first, so Stop also works immediately after Pause.
    (void)kill(-groupId_, SIGCONT);
    (void)kill(-groupId_, SIGTERM);

    for (const pid_t pid : workers_) {
        int status = 0;
        while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
        }
    }

    const auto end = std::chrono::steady_clock::now();
    const double elapsedMilliseconds =
        std::chrono::duration<double, std::milli>(end - begin).count();

    workers_.clear();
    groupId_ = -1;
    return elapsedMilliseconds;
}
