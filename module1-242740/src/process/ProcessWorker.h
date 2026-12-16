#ifndef MODULE1_PROCESS_WORKER_H
#define MODULE1_PROCESS_WORKER_H

#include <string>

namespace library::catalogue {

struct ProcessResult {
    bool started{false};
    bool finished{false};       // Set by the SIGCHLD handler.
    int exitCode{-1};           // Valid when exited normally.
    int signalNumber{0};        // Valid when terminated by a signal.
};

// Runs a separate executable with fork() + execv(), then collects it with
// waitpid(). SIGCHLD only sets a sig_atomic_t flag; all waiting is done safely
// in normal process context.
class ProcessWorker {
public:
    static ProcessResult run(const std::string& executablePath);
};

} // namespace library::catalogue

#endif
