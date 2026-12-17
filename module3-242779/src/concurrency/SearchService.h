#ifndef MODULE3_SEARCH_SERVICE_H
#define MODULE3_SEARCH_SERVICE_H

#include "concurrency/SearchConcurrencyGate.h"
#include "index/SearchIndex.h"

#include <future>
#include <memory>
#include <string>
#include <vector>

namespace library::search {

// Service and its shared dependencies must be kept alive by shared ownership.
class SearchService {
public:
    SearchService(std::shared_ptr<SearchIndex> index, unsigned int maxConcurrentSearches);
    std::future<std::vector<catalogue::Book>> searchAsync(std::string query,
                                                          SearchField field = SearchField::Any) const;

private:
    std::shared_ptr<SearchIndex> index_;
    std::shared_ptr<SearchConcurrencyGate> gate_;
};

} // namespace library::search

#endif
