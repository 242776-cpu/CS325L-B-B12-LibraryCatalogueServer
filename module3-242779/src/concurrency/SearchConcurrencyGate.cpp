#include "concurrency/SearchConcurrencyGate.h"

#include <cerrno>
#include <stdexcept>

namespace library::search {

SearchConcurrencyGate::SearchConcurrencyGate(unsigned int maxConcurrent)
    : capacity_(maxConcurrent)
{
    if (maxConcurrent == 0) throw std::invalid_argument("search concurrency must be at least one");
    if (sem_init(&semaphore_, 0, maxConcurrent) != 0)
        throw std::runtime_error("sem_init failed for search concurrency gate");
    initialized_ = true;
}

SearchConcurrencyGate::~SearchConcurrencyGate()
{
    if (initialized_) sem_destroy(&semaphore_);
}

void SearchConcurrencyGate::acquire()
{
    while (sem_wait(&semaphore_) != 0) {
        if (errno == EINTR) continue;
        throw std::runtime_error("sem_wait failed for search concurrency gate");
    }
}

void SearchConcurrencyGate::release()
{
    if (sem_post(&semaphore_) != 0)
        throw std::runtime_error("sem_post failed for search concurrency gate");
}

} // namespace library::search
