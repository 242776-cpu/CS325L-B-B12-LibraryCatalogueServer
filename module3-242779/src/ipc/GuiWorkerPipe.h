#ifndef MODULE3_GUI_WORKER_PIPE_H
#define MODULE3_GUI_WORKER_PIPE_H

#include <string>

namespace library::search::ipc {

class GuiWorkerPipe {
public:
    // Demonstration of a bidirectional parent/child anonymous-pipe exchange.
    static bool roundTrip(const std::string& request, std::string& response,
                          std::string* errorMessage = nullptr);
};

} // namespace library::search::ipc

#endif
