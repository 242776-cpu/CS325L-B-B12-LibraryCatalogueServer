#ifndef MODULE1_CATALOGUE_FIFO_PUBLISHER_H
#define MODULE1_CATALOGUE_FIFO_PUBLISHER_H

#include <string>

namespace library::catalogue {

// Publishes one complete newline-terminated NDJSON message to the agreed
// Catalogue -> Circulation or Catalogue -> Search FIFO path.
class CatalogueFifoPublisher {
public:
    static bool publish(const std::string& fifoPath,
                        const std::string& ndjsonMessage);
    static bool publishToCirculation(const std::string& runtimeDirectory,
                                     const std::string& ndjsonMessage);
    static bool publishToSearch(const std::string& runtimeDirectory,
                                const std::string& ndjsonMessage);
};

} // namespace library::catalogue

#endif
