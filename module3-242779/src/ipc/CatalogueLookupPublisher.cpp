#include "../../../common/include/ipc/SafeWrite.h"
#include "ipc/CatalogueLookupPublisher.h"
#include "ipc/NdjsonFramer.h"
#include "ipc/Protocol.h"

#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <stdexcept>
#include <sys/stat.h>
#include <unistd.h>

namespace library::search::ipc {
namespace {
bool writeAll(int fd, const std::string& data)
{
    std::size_t offset = 0;
    while (offset < data.size()) {
        const ssize_t written = b12Write(fd, data.data() + offset, data.size() - offset);
        if (written < 0 && errno == EINTR) continue;
        if (written <= 0) return false;
        offset += static_cast<std::size_t>(written);
    }
    return true;
}
void setError(std::string* error, const std::string& message)
{
    if (error) *error = message;
}
} // namespace

bool CatalogueLookupPublisher::publish(const std::string& runtimeDirectory,
                                       const std::string& requestId,
                                       const std::string& bookId,
                                       std::string* errorMessage)
{
    if (runtimeDirectory.empty()) { setError(errorMessage, "runtime directory is empty"); return false; }
    const std::string message = makeCatalogueLookupMessage(requestId, bookId);
    if (message.empty()) { setError(errorMessage, "request ID or book ID is invalid"); return false; }

    if (mkdir(runtimeDirectory.c_str(), 0700) != 0 && errno != EEXIST) {
        setError(errorMessage, std::string("mkdir: ") + std::strerror(errno)); return false;
    }
    struct stat directoryInfo {};
    if (lstat(runtimeDirectory.c_str(), &directoryInfo) != 0 || !S_ISDIR(directoryInfo.st_mode)) {
        setError(errorMessage, "runtime path is not a directory"); return false;
    }

    const std::string fifoPath = runtimeDirectory + "/" + library::ipc::kSearchToCatalogueFifo;
    struct stat info {};
    if (lstat(fifoPath.c_str(), &info) != 0) {
        if (errno != ENOENT || mkfifo(fifoPath.c_str(), 0600) != 0) {
            setError(errorMessage, std::string("mkfifo: ") + std::strerror(errno)); return false;
        }
    } else if (!S_ISFIFO(info.st_mode)) {
        setError(errorMessage, "search2cat exists but is not a FIFO"); return false;
    }

    const int fd = open(fifoPath.c_str(), O_WRONLY | O_NONBLOCK);
    if (fd < 0) { setError(errorMessage, std::string("open search2cat: ") + std::strerror(errno)); return false; }
    const bool okay = writeAll(fd, message + "\n");
    const int savedErrno = errno;
    close(fd);
    if (!okay) { errno = savedErrno; setError(errorMessage, std::string("write search2cat: ") + std::strerror(errno)); }
    return okay;
}

} // namespace library::search::ipc
