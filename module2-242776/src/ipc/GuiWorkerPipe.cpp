#include "../../../common/include/ipc/SafeWrite.h"
#include "GuiWorkerPipe.h"
#include <sys/wait.h>
#include <unistd.h>
#include <cerrno>
namespace library::circulation {
static bool writeAll(int fd, const std::string& s) {
    std::size_t done=0;
    while(done<s.size()) { ssize_t n=b12Write(fd,s.data()+done,s.size()-done);
        if(n<0 && errno==EINTR) continue; if(n<=0) return false; done+=static_cast<std::size_t>(n); }
    return true;
}
static bool readLine(int fd, std::string& s) {
    char c; while(s.size()<4096) { ssize_t n=read(fd,&c,1);
        if(n<0 && errno==EINTR) continue; if(n<=0) return false;
        if(c=='\n') return true; s.push_back(c); } return false;
}
bool GuiWorkerPipe::roundTrip(const std::string& request, std::string& response) {
    int toChild[2], toParent[2];
    if(pipe(toChild)!=0 || pipe(toParent)!=0) return false;
    pid_t pid=fork();
    if(pid<0) { close(toChild[0]); close(toChild[1]); close(toParent[0]); close(toParent[1]); return false; }
    if(pid==0) {
        close(toChild[1]); close(toParent[0]);
        std::string received;
        bool ok=readLine(toChild[0],received) && writeAll(toParent[1],"WORKER:"+received+"\n");
        close(toChild[0]); close(toParent[1]); _exit(ok?0:1);
    }
    close(toChild[0]); close(toParent[1]);
    bool ok=writeAll(toChild[1],request+"\n");
    close(toChild[1]);
    if(ok) ok=readLine(toParent[0],response);
    close(toParent[0]);
    int status=0; while(waitpid(pid,&status,0)<0 && errno==EINTR) {}
    return ok && WIFEXITED(status) && WEXITSTATUS(status)==0;
}
}
