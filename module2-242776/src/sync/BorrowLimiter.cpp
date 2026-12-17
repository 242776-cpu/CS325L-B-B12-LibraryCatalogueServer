#include "BorrowLimiter.h"
#include <cerrno>
namespace library::circulation {
BorrowLimiter::BorrowLimiter(unsigned int maximum) {
    if(maximum>0 && sem_init(&semaphore_,0,maximum)==0) initialized_=true;
}
BorrowLimiter::~BorrowLimiter() { if(initialized_) sem_destroy(&semaphore_); }
bool BorrowLimiter::acquire() {
    if(!initialized_) return false;
    int rc; do { rc=sem_wait(&semaphore_); } while(rc==-1 && errno==EINTR);
    return rc==0;
}
void BorrowLimiter::release() { if(initialized_) sem_post(&semaphore_); }
}
