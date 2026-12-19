#include "concurrency/DetachedIndexBuilder.h"

#include <pthread.h>

#include <cerrno>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

namespace library::search {

namespace {

struct BuildTask {
    std::shared_ptr<SearchIndex> index;
    CatalogueSnapshot provider;
    std::shared_ptr<std::atomic<bool>> completed;
};

// Runs on the detached pthread. It owns the task, so the index and completion
// flag stay alive even if the launching GUI scope has already returned.
void* indexBuildEntry(void* raw)
{
    std::unique_ptr<BuildTask> task(static_cast<BuildTask*>(raw));
    try {
        task->index->rebuild(task->provider());
    } catch (...) {
        // The completion flag is still set so the owner cannot wait forever.
    }
    task->completed->store(true, std::memory_order_release);
    return nullptr;
}

} // namespace

void launchDetachedIndexBuild(std::shared_ptr<SearchIndex> index,
                              CatalogueSnapshot snapshotProvider,
                              std::shared_ptr<std::atomic<bool>> completed)
{
    if (!index || !snapshotProvider || !completed)
        throw std::invalid_argument("detached index build requires index, snapshot provider and completion flag");

    completed->store(false, std::memory_order_release);
    auto task = std::make_unique<BuildTask>(BuildTask{std::move(index), std::move(snapshotProvider), completed});

    // Non-default thread attribute (M4): the thread is created already detached,
    // so nothing ever has to join it.
    pthread_attr_t attributes;
    if (int rc = pthread_attr_init(&attributes); rc != 0) {
        completed->store(true, std::memory_order_release);
        throw std::runtime_error(std::string("pthread_attr_init: ") + std::strerror(rc));
    }
    int rc = pthread_attr_setdetachstate(&attributes, PTHREAD_CREATE_DETACHED);
    pthread_t thread;
    if (rc == 0) rc = pthread_create(&thread, &attributes, &indexBuildEntry, task.get());
    pthread_attr_destroy(&attributes);
    if (rc != 0) {
        completed->store(true, std::memory_order_release);
        throw std::runtime_error(std::string("detached index thread: ") + std::strerror(rc));
    }
    task.release(); // ownership moved to the new thread
}

} // namespace library::search
