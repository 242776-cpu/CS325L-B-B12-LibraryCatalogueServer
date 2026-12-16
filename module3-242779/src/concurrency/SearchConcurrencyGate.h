#ifndef MODULE3_SEARCH_CONCURRENCY_GATE_H
#define MODULE3_SEARCH_CONCURRENCY_GATE_H

#include <semaphore.h>
#include <cstddef>

namespace library::search {

class SearchConcurrencyGate {
public:
    explicit SearchConcurrencyGate(unsigned int maxConcurrent);
    ~SearchConcurrencyGate();
    SearchConcurrencyGate(const SearchConcurrencyGate&) = delete;
    SearchConcurrencyGate& operator=(const SearchConcurrencyGate&) = delete;
    void acquire();
    void release();
    unsigned int capacity() const noexcept { return capacity_; }

private:
    sem_t semaphore_{};
    unsigned int capacity_;
    bool initialized_ = false;
};

class SearchPermit {
public:
    explicit SearchPermit(SearchConcurrencyGate& gate) : gate_(gate) { gate_.acquire(); }
    ~SearchPermit() { gate_.release(); }
    SearchPermit(const SearchPermit&) = delete;
    SearchPermit& operator=(const SearchPermit&) = delete;
private:
    SearchConcurrencyGate& gate_;
};

} // namespace library::search

#endif
