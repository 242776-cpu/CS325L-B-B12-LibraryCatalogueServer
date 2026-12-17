#ifndef MODULE3_DETACHED_INDEX_BUILDER_H
#define MODULE3_DETACHED_INDEX_BUILDER_H

#include "index/SearchIndex.h"

#include <atomic>
#include <functional>
#include <memory>
#include <vector>

namespace library::search {

// The detached worker captures shared ownership, so the index and completion
// state remain valid even if the launching GUI scope returns.
using CatalogueSnapshot = std::function<std::vector<catalogue::Book>()>;
void launchDetachedIndexBuild(std::shared_ptr<SearchIndex> index,
                              CatalogueSnapshot snapshotProvider,
                              std::shared_ptr<std::atomic<bool>> completed);

} // namespace library::search

#endif
