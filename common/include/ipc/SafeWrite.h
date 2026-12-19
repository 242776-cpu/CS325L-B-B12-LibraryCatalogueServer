#pragma once
#include <cerrno>
#include <csignal>
#include <pthread.h>
#include <unistd.h>

// Consume only SIGPIPE raised by this write. Do not change another thread's policy.
inline ssize_t b12Write(int fd,const void* data,size_t n){
    sigset_t set,old,pending;
    sigemptyset(&set);
    sigaddset(&set,SIGPIPE);
    int rc=pthread_sigmask(SIG_BLOCK,&set,&old);
    if(rc){errno=rc;return -1;}
    sigpending(&pending);
    bool already=sigismember(&pending,SIGPIPE);
    ssize_t written=::write(fd,data,n);
    int saved=errno;
    if(written<0 && saved==EPIPE && !already){
        timespec zero{0,0};
        while(sigtimedwait(&set,nullptr,&zero)<0 && errno==EINTR){}
    }
    pthread_sigmask(SIG_SETMASK,&old,nullptr);
    errno=saved;
    return written;
}
