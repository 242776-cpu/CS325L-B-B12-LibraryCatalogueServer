#include "concurrency/SearchService.h"

#include <stdexcept>
#include <utility>

namespace library::search {

SearchService::SearchService(std::shared_ptr<SearchIndex> index, unsigned int maxConcurrentSearches)
    : index_(std::move(index)), gate_(std::make_shared<SearchConcurrencyGate>(maxConcurrentSearches))
{
    if (!index_) throw std::invalid_argument("SearchService requires a valid SearchIndex");
}

std::future<std::vector<catalogue::Book>> SearchService::searchAsync(
    std::string query, SearchField field) const
{
    auto index = index_;
    auto gate = gate_;
    return std::async(std::launch::async,
        [index = std::move(index), gate = std::move(gate), query = std::move(query), field] {
            SearchPermit permit(*gate);
            return index->search(query, field);
        });
}

} // namespace library::search
