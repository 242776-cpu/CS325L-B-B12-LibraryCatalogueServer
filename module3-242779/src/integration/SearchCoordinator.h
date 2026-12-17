#ifndef MODULE3_SEARCH_COORDINATOR_H
#define MODULE3_SEARCH_COORDINATOR_H

#include "cache/SearchCache.h"
#include "catalogue/Catalogue.h"
#include "concurrency/SearchService.h"
#include "ipc/CatalogueLookupPublisher.h"

#include <memory>
#include <string>
#include <vector>

namespace library::search {

// GUI-facing adapter. Catalogue remains authoritative; call refreshFromCatalogue
// after catalogue/availability changes to rebuild the derived index and clear cache.
class SearchCoordinator {
public:
    explicit SearchCoordinator(catalogue::Catalogue& catalogue,
                               unsigned int maxConcurrentSearches = 3,
                               std::size_t cacheCapacity = 64);

    void refreshFromCatalogue();
    std::vector<catalogue::Book> search(const std::string& query,
                                        SearchField field = SearchField::Any);
    bool publishMissingBookLookup(const std::string& runtimeDirectory,
                                  const std::string& requestId,
                                  const std::string& bookId,
                                  std::string* errorMessage = nullptr) const;
    std::shared_ptr<SearchIndex> index() const noexcept { return index_; }

private:
    catalogue::Catalogue& catalogue_;
    std::shared_ptr<SearchIndex> index_;
    SearchService service_;
    BasicSearchCache<std::string, std::vector<catalogue::Book>> cache_;
};

} // namespace library::search

#endif
