#include "../../../common/include/ipc/SafeWrite.h"
#include "CirculationFifoPublisher.h"
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cerrno>
#include <string>
namespace library::circulation {
bool CirculationFifoPublisher::publish(const std::string& path, const std::string& line) {
    if(path.empty() || line.empty() || line.find('\n')!=std::string::npos) return false;
    struct stat info{};
    if(lstat(path.c_str(),&info)!=0) {
        if(errno!=ENOENT || mkfifo(path.c_str(),0600)!=0) return false;
        if(lstat(path.c_str(),&info)!=0) return false;
    }
    if(!S_ISFIFO(info.st_mode)) return false;
    int fd=open(path.c_str(),O_WRONLY|O_NONBLOCK);
    if(fd<0) return false;
    std::string message=line+"\n";
    std::size_t sent=0;
    while(sent<message.size()) {
        ssize_t n=b12Write(fd,message.data()+sent,message.size()-sent);
        if(n<0 && errno==EINTR) continue;
        if(n<=0) { close(fd); return false; }
        sent+=static_cast<std::size_t>(n);
    }
    close(fd); return true;
}
}
