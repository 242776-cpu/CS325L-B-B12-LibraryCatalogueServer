#include "integration/SearchCoordinator.h"

#include <utility>

namespace library::search {

SearchCoordinator::SearchCoordinator(catalogue::Catalogue& catalogue,
                                     unsigned int maxConcurrentSearches,
                                     std::size_t cacheCapacity)
    : catalogue_(catalogue),
      index_(std::make_shared<SearchIndex>()),
      service_(index_, maxConcurrentSearches),
      cache_(cacheCapacity, CachePolicy::Lru)
{
    refreshFromCatalogue();
}

void SearchCoordinator::refreshFromCatalogue()
{
    index_->rebuild(catalogue_.getAllBooks());
    cache_.clear();
}

std::vector<catalogue::Book> SearchCoordinator::search(const std::string& query,
                                                       SearchField field)
{
    // Cache only the common Any-field query path; include field in the key so
    // field-specific results can never collide with an all-field result.
    const std::string key = std::to_string(static_cast<int>(field)) + ":" + query;
    if (auto cached = cache_.get(key)) return *cached;
    auto result = service_.searchAsync(query, field).get();
    cache_.put(key, result);
    return result;
}

bool SearchCoordinator::publishMissingBookLookup(const std::string& runtimeDirectory,
                                                 const std::string& requestId,
                                                 const std::string& bookId,
                                                 std::string* errorMessage) const
{
    if (index_->findById(bookId).has_value()) return false;
    return ipc::CatalogueLookupPublisher::publish(runtimeDirectory, requestId, bookId, errorMessage);
}

} // namespace library::search
