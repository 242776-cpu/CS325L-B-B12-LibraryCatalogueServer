#ifndef MODULE1_THREAD_WORKERS_H
#define MODULE1_THREAD_WORKERS_H

#include "catalogue/Catalogue.h"

#include <pthread.h>
#include <semaphore.h>

#include <cstddef>
#include <mutex>
#include <vector>

namespace library::catalogue {

// Demonstrates a std::thread for Add and a POSIX pthread with an explicitly
// allocated stack for Update. At most maxConcurrentUpdates may update at once.
class ThreadWorkers {
public:
    explicit ThreadWorkers(Catalogue& catalogue,
                           unsigned int maxConcurrentUpdates = 2);
    ~ThreadWorkers();

    ThreadWorkers(const ThreadWorkers&) = delete;
    ThreadWorkers& operator=(const ThreadWorkers&) = delete;

    Result addBook(const Book& book);
    Result updateBook(const Book& book);

private:
    struct UpdateTask {
        ThreadWorkers* owner;
        Book book;
        Result result;
    };

    static void* updateEntry(void* argument);
    Result runUpdate(const Book& book);

    Catalogue& catalogue_;
    sem_t updateSlots_{};
    bool semaphoreReady_{false};
    std::mutex callMutex_;
};

} // namespace library::catalogue

#endif
