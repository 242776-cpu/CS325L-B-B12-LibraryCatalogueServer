#ifndef MODULE3_NDJSON_FRAMER_H
#define MODULE3_NDJSON_FRAMER_H

#include <cstddef>
#include <string>
#include <vector>

namespace library::search::ipc {

// Frames newline-delimited JSON independently of read() boundaries.
class NdjsonFramer {
public:
    explicit NdjsonFramer(std::size_t maxLineBytes = 64 * 1024) : maxLineBytes_(maxLineBytes) {}
    bool append(const std::string& bytes);
    std::vector<std::string> takeLines();
    bool hasPendingData() const noexcept { return !buffer_.empty(); }
    void clear() { buffer_.clear(); }
private:
    std::size_t maxLineBytes_;
    std::string buffer_;
};

std::string makeCatalogueLookupMessage(const std::string& requestId,
                                       const std::string& bookId);

} // namespace library::search::ipc

#endif
