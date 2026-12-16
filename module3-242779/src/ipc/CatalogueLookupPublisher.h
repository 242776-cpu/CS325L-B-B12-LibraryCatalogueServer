#ifndef MODULE3_CATALOGUE_LOOKUP_PUBLISHER_H
#define MODULE3_CATALOGUE_LOOKUP_PUBLISHER_H

#include <string>

namespace library::search::ipc {

class CatalogueLookupPublisher {
public:
    // runtimeDirectory is expected to be an application-owned directory such
    // as /tmp/library-catalogue. The FIFO is created with mode 0600 if absent.
    static bool publish(const std::string& runtimeDirectory,
                        const std::string& requestId,
                        const std::string& bookId,
                        std::string* errorMessage = nullptr);
};

} // namespace library::search::ipc

#endif
