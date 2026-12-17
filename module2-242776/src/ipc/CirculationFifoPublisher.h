#ifndef MODULE2_CIRCULATION_FIFO_PUBLISHER_H
#define MODULE2_CIRCULATION_FIFO_PUBLISHER_H
#include <string>
namespace library::circulation {
class CirculationFifoPublisher {
public:
    static bool publish(const std::string& fifoPath, const std::string& ndjsonLine);
};
}
#endif
