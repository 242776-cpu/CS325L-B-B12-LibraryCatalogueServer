#ifndef MODULE2_GUI_WORKER_PIPE_H
#define MODULE2_GUI_WORKER_PIPE_H
#include <string>
namespace library::circulation {
class GuiWorkerPipe {
public:
    static bool roundTrip(const std::string& request, std::string& response);
};
}
#endif
