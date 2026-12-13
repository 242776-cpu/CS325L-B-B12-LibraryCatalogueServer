#include "BookDeletionSignal.h"
namespace library::circulation {
volatile sig_atomic_t BookDeletionSignal::deletionPending_=0;
struct sigaction BookDeletionSignal::previous_{};
bool BookDeletionSignal::installed_=false;
void BookDeletionSignal::handler(int) { deletionPending_=1; }
bool BookDeletionSignal::install() {
    struct sigaction action{};
    action.sa_handler=&BookDeletionSignal::handler;
    sigemptyset(&action.sa_mask);
    action.sa_flags=0;
    if(sigaction(SIGUSR1,&action,&previous_)!=0) return false;
    installed_=true; deletionPending_=0; return true;
}
void BookDeletionSignal::restore() {
    if(installed_) { sigaction(SIGUSR1,&previous_,nullptr); installed_=false; }
}
bool BookDeletionSignal::consumeDeletionNotice() {
    sigset_t block, old;
    sigemptyset(&block); sigaddset(&block,SIGUSR1);
    sigprocmask(SIG_BLOCK,&block,&old);
    bool pending=deletionPending_!=0; deletionPending_=0;
    sigprocmask(SIG_SETMASK,&old,nullptr);
    return pending;
}
}
