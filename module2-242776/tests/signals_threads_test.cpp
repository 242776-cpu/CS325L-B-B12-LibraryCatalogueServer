#include "signals/BookDeletionSignal.h"
#include "circulation/CirculationThreads.h"
#include <cassert>
#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>
int main() {
    using namespace library::circulation;
    assert(BookDeletionSignal::install());
    raise(SIGUSR1);
    assert(BookDeletionSignal::consumeDeletionNotice());
    assert(!BookDeletionSignal::consumeDeletionNotice());
    BookDeletionSignal::restore();

    LoanManager manager;
    assert(CirculationThreads::borrowAsync(manager,"B-2","U-2")==LoanResult::Success);
    std::atomic<bool> completed{false};
    std::atomic<int> result{-1};
    assert(CirculationThreads::returnDetached(manager,"B-2","U-2",
        [&](LoanResult r){ result=static_cast<int>(r); completed=true; }));
    for(int i=0;i<200 && !completed.load();++i)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    assert(completed.load());
    assert(result==static_cast<int>(LoanResult::Success));
    std::cout<<"M3/M4 signal and thread tests: PASS\n";
}
