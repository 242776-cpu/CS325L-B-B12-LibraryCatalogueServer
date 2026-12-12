#include "catalogue/ThreadWorkers.h"

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>
#include <thread>

#include <unistd.h>

namespace library::catalogue {
namespace {
constexpr std::size_t kCustomStackSize = 1024U * 1024U;
}

ThreadWorkers::ThreadWorkers(Catalogue& catalogue,
                             unsigned int maxConcurrentUpdates)
    : catalogue_(catalogue)
{
    if (maxConcurrentUpdates == 0) {
        throw std::invalid_argument("maxConcurrentUpdates must be greater than zero");
    }

    if (sem_init(&updateSlots_, 0, maxConcurrentUpdates) != 0) {
        throw std::runtime_error(std::string("sem_init failed: ") +
                                 std::strerror(errno));
    }
    semaphoreReady_ = true;
}

ThreadWorkers::~ThreadWorkers()
{
    if (semaphoreReady_) {
        sem_destroy(&updateSlots_);
    }
}

Result ThreadWorkers::addBook(const Book& book)
{
    Result result = Result::InvalidInput;
    std::thread worker([this, &book, &result]() {
        result = catalogue_.addBook(book);
    });
    worker.join();
    return result;
}

void* ThreadWorkers::updateEntry(void* argument)
{
    auto* task = static_cast<UpdateTask*>(argument);
    int waitResult;
    do {
        waitResult = sem_wait(&task->owner->updateSlots_);
    } while (waitResult == -1 && errno == EINTR);

    if (waitResult == -1) {
        task->result = Result::InvalidInput;
        return nullptr;
    }

    task->result = task->owner->catalogue_.updateBook(task->book);
    sem_post(&task->owner->updateSlots_);
    return nullptr;
}

Result ThreadWorkers::runUpdate(const Book& book)
{
    if (sem_wait(&updateSlots_) == -1) {
        if (errno != EINTR) {
            return Result::InvalidInput;
        }
        // Retry if interrupted by a signal.
        return runUpdate(book);
    }
    sem_post(&updateSlots_);

    long pageSize = sysconf(_SC_PAGESIZE);
    if (pageSize <= 0) {
        return Result::InvalidInput;
    }

    const std::size_t alignment = static_cast<std::size_t>(pageSize);
    const std::size_t stackSize =
        ((kCustomStackSize + alignment - 1) / alignment) * alignment;

    void* stackMemory = nullptr;
    const int allocationResult = posix_memalign(&stackMemory, alignment, stackSize);
    if (allocationResult != 0) {
        return Result::InvalidInput;
    }

    pthread_attr_t attributes;
    if (pthread_attr_init(&attributes) != 0) {
        std::free(stackMemory);
        return Result::InvalidInput;
    }

    int attrResult = pthread_attr_setstack(&attributes, stackMemory, stackSize);
    if (attrResult != 0) {
        pthread_attr_destroy(&attributes);
        std::free(stackMemory);
        return Result::InvalidInput;
    }

    UpdateTask task{this, book, Result::InvalidInput};
    pthread_t worker{};
    const int createResult =
        pthread_create(&worker, &attributes, &ThreadWorkers::updateEntry, &task);
    pthread_attr_destroy(&attributes);

    if (createResult != 0) {
        std::free(stackMemory);
        return Result::InvalidInput;
    }

    const int joinResult = pthread_join(worker, nullptr);
    std::free(stackMemory); // Safe only after the worker has terminated.
    if (joinResult != 0) {
        return Result::InvalidInput;
    }
    return task.result;
}

Result ThreadWorkers::updateBook(const Book& book)
{
    if (book.id.empty() || book.title.empty() || book.author.empty()) {
        return Result::InvalidInput;
    }
    return runUpdate(book);
}

} // namespace library::catalogue
