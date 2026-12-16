#include "ipc/NdjsonFramer.h"
#include "ipc/Protocol.h"

#include <algorithm>

namespace library::search::ipc {
namespace {
std::string jsonEscape(const std::string& input)
{
    std::string output;
    output.reserve(input.size() + 8);
    for (unsigned char ch : input) {
        switch (ch) {
        case '"': output += "\\\""; break;
        case '\\': output += "\\\\"; break;
        case '\b': output += "\\b"; break;
        case '\f': output += "\\f"; break;
        case '\n': output += "\\n"; break;
        case '\r': output += "\\r"; break;
        case '\t': output += "\\t"; break;
        default:
            if (ch < 0x20) return {};
            output.push_back(static_cast<char>(ch));
        }
    }
    return output;
}
} // namespace

bool NdjsonFramer::append(const std::string& bytes)
{
    buffer_ += bytes;
    std::size_t start = 0;
    for (;;) {
        const auto end = buffer_.find('\n', start);
        if (end == std::string::npos) break;
        if (end - start > maxLineBytes_) return false;
        start = end + 1;
    }
    return buffer_.size() - start <= maxLineBytes_;
}

std::vector<std::string> NdjsonFramer::takeLines()
{
    std::vector<std::string> lines;
    std::size_t start = 0;
    for (;;) {
        const auto end = buffer_.find('\n', start);
        if (end == std::string::npos) break;
        std::string line = buffer_.substr(start, end - start);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) lines.push_back(std::move(line));
        start = end + 1;
    }
    buffer_.erase(0, start);
    return lines;
}

std::string makeCatalogueLookupMessage(const std::string& requestId,
                                       const std::string& bookId)
{
    if (requestId.empty() || bookId.empty()) return {};
    const auto escapedRequest = jsonEscape(requestId);
    const auto escapedBook = jsonEscape(bookId);
    if (escapedRequest.empty() || escapedBook.empty()) return {};
    return std::string("{\"version\":") + std::to_string(library::ipc::kProtocolVersion) +
        ",\"request_id\":\"" + escapedRequest +
        "\",\"source\":\"search\",\"destination\":\"catalogue\",\"action\":\"lookup_book\",\"payload\":{\"book_id\":\"" +
        escapedBook + "\"}}";
}

} // namespace library::search::ipc
