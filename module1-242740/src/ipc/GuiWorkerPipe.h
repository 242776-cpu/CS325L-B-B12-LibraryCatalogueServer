#ifndef MODULE1_GUI_WORKER_PIPE_H
#define MODULE1_GUI_WORKER_PIPE_H

#include <string>

namespace library::catalogue {

// A small bidirectional anonymous-pipe demonstration.
// The child acts as the worker; the parent acts as the GUI.
class GuiWorkerPipe {
public:
    static bool roundTrip(const std::string& request, std::string& response);
};

} // namespace library::catalogue

#endif
