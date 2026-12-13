#include "sync/BorrowLimiter.h"
#include "algorithms/Scheduler.h"
#include <cassert>
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>
int main() {
    library::circulation::BorrowLimiter limiter(2);
    assert(limiter.valid());
    assert(limiter.acquire()); assert(limiter.acquire());
    limiter.release(); limiter.release();

    using namespace library::circulation;
    std::vector<SchedulingRequest> jobs{{1,0,5,1},{2,0,2,5},{3,1,1,3}};
    auto fcfs=simulate(SchedulingPolicy::FCFS,jobs);
    auto priority=simulate(SchedulingPolicy::Priority,jobs);
    assert(fcfs.executionOrder.size()==3);
    assert(priority.executionOrder.size()==3);
    assert(priority.executionOrder[0]==2);
    assert(fcfs.averageWaitingTime>=0 && priority.averageWaitingTime>=0);
    std::cout<<"M5/M6 synchronization and scheduler tests: PASS\n";
}
