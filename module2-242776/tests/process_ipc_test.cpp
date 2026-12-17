#include "process/BorrowProcessWorker.h"
#include "ipc/GuiWorkerPipe.h"
#include "ipc/CirculationFifoPublisher.h"
#include <cassert>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>
int main(int argc,char* argv[]) {
    assert(argc==2);
    auto p=library::circulation::BorrowProcessWorker::run(argv[1],"BK-1","ST-1");
    assert(p.started && p.exitCode==0);
    std::string response;
    assert(library::circulation::GuiWorkerPipe::roundTrip("borrow:BK-1",response));
    assert(response=="WORKER:borrow:BK-1");
    std::string dir="/tmp/circ-ipc-"+std::to_string(getpid());
    mkdir(dir.c_str(),0700);
    std::string fifo=dir+"/circ2cat";
    assert(mkfifo(fifo.c_str(),0600)==0);
    int ready[2]; assert(pipe(ready)==0);
    pid_t child=fork(); assert(child>=0);
    if(child==0) {
        close(ready[0]); int fd=open(fifo.c_str(),O_RDONLY); char buf[512]={0};
        ssize_t n=read(fd,buf,sizeof(buf)); close(fd);
        write(ready[1],buf,n>0?static_cast<size_t>(n):0); close(ready[1]); _exit(n>0?0:1);
    }
    close(ready[1]);
    // Allow the child to enter the FIFO open before publishing.
    usleep(50000);
    assert(library::circulation::CirculationFifoPublisher::publish(
        fifo,R"({"action":"loan_status","status":"borrowed","book_id":"BK-1"})"));
    char received[512]={0}; ssize_t n=read(ready[0],received,sizeof(received)); close(ready[0]);
    int status=0; waitpid(child,&status,0); unlink(fifo.c_str()); rmdir(dir.c_str());
    assert(n>0 && WIFEXITED(status) && WEXITSTATUS(status)==0);
    std::cout<<"M1/M2 process and IPC tests: PASS\n";
}
