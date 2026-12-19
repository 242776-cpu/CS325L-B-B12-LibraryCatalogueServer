#include "../../../common/include/ipc/SafeWrite.h"
#include "ipc/CatalogueFifoPublisher.h"

#include <cerrno>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>

namespace library::catalogue {
namespace {
bool ensureFifo(const std::string& path)
{
    struct stat info {};
    if (lstat(path.c_str(), &info) == 0) return S_ISFIFO(info.st_mode);
    if (errno != ENOENT) return false;
    if (mkfifo(path.c_str(), 0600) == -1 && errno != EEXIST) return false;
    return lstat(path.c_str(), &info) == 0 && S_ISFIFO(info.st_mode);
}

bool writeAll(int fd, const std::string& value)
{
    std::size_t offset = 0;
    while (offset < value.size()) {
        const ssize_t count = b12Write(fd, value.data() + offset, value.size() - offset);
        if (count < 0) {
            if (errno == EINTR) continue;
            return false;
        }
        offset += static_cast<std::size_t>(count);
    }
    return true;
}
}

bool CatalogueFifoPublisher::publish(const std::string& fifoPath,
                                     const std::string& ndjsonMessage)
{
    if (fifoPath.empty() || ndjsonMessage.empty() ||
        ndjsonMessage.find('\n') != std::string::npos) return false;
    if (!ensureFifo(fifoPath)) return false;

    const std::string line = ndjsonMessage + "\n";
    const int fd = open(fifoPath.c_str(), O_WRONLY | O_NONBLOCK);
    if (fd == -1) return false; // No reader yet, or another open error.
    const bool result = writeAll(fd, line);
    close(fd);
    return result;
}

bool CatalogueFifoPublisher::publishToCirculation(
    const std::string& runtimeDirectory, const std::string& ndjsonMessage)
{
    return publish(runtimeDirectory + "/cat2circ", ndjsonMessage);
}

bool CatalogueFifoPublisher::publishToSearch(
    const std::string& runtimeDirectory, const std::string& ndjsonMessage)
{
    return publish(runtimeDirectory + "/cat2search", ndjsonMessage);
}
} // namespace library::catalogue
