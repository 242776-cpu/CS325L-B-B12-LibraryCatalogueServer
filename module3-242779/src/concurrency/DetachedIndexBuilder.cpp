#include "concurrency/DetachedIndexBuilder.h"

#include <stdexcept>
#include <thread>
#include <utility>

namespace library::search {

void launchDetachedIndexBuild(std::shared_ptr<SearchIndex> index,
                              CatalogueSnapshot snapshotProvider,
                              std::shared_ptr<std::atomic<bool>> completed)
{
    if (!index || !snapshotProvider || !completed)
        throw std::invalid_argument("detached index build requires index, snapshot provider and completion flag");

    completed->store(false, std::memory_order_release);
    std::thread([index = std::move(index), provider = std::move(snapshotProvider), completed = std::move(completed)] {
        try {
            index->rebuild(provider());
        } catch (...) {
            // The completion flag is still set so the owner cannot wait forever.
        }
        completed->store(true, std::memory_order_release);
    }).detach();
}

} // namespace library::search
