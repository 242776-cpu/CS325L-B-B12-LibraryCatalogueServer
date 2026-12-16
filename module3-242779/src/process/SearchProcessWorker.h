#ifndef MODULE3_SEARCH_PROCESS_WORKER_H
#define MODULE3_SEARCH_PROCESS_WORKER_H

#include <string>

namespace library::search::process {

class SearchProcessWorker {
public:
    // Executes a separate worker with fork/exec and collects its stdout.
    static bool run(const std::string& executable, const std::string& query,
                    std::string& output, int* exitCode = nullptr,
                    std::string* errorMessage = nullptr);
};

} // namespace library::search::process

#endif
