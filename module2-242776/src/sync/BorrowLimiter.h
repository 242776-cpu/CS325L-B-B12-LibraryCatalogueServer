#ifndef MODULE2_BORROW_LIMITER_H
#define MODULE2_BORROW_LIMITER_H
#include <semaphore.h>
namespace library::circulation {
class BorrowLimiter {
public:
    explicit BorrowLimiter(unsigned int maximumConcurrentBorrows);
    ~BorrowLimiter();
    BorrowLimiter(const BorrowLimiter&)=delete;
    BorrowLimiter& operator=(const BorrowLimiter&)=delete;
    bool valid() const { return initialized_; }
    bool acquire();
    void release();
private:
    sem_t semaphore_{};
    bool initialized_=false;
};
}
#endif
