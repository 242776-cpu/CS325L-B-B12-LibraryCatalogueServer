#include "process/ProcessWorker.h"

#include <iostream>

int main(int argc, char* argv[])
{
    if (argc != 2) {
        std::cerr << "Usage: process_worker_test <worker-executable>\n";
        return 2;
    }

    const auto result =
        library::catalogue::ProcessWorker::run(argv[1]);

    if (!result.started || !result.finished ||
        result.exitCode != 0 || result.signalNumber != 0) {
        std::cerr << "fork/exec/waitpid/SIGCHLD test failed: "
                  << "started=" << result.started
                  << ", finished=" << result.finished
                  << ", exitCode=" << result.exitCode
                  << ", signal=" << result.signalNumber << '\n';
        return 1;
    }

    std::cout << "Process and SIGCHLD self-test: PASS\n";
    return 0;
}
