#ifndef MODULE3_SEARCH_INDEX_H
#define MODULE3_SEARCH_INDEX_H

#include "catalogue/Catalogue.h"

#include <cstddef>
#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace library::search {

enum class SearchField { Any, Id, Title, Author };

// SearchIndex is a derived, thread-safe view of Catalogue records.
// Catalogue remains the authoritative owner of book data.
class SearchIndex {
public:
    void rebuild(const std::vector<catalogue::Book>& books);
    bool upsert(const catalogue::Book& book);
    bool erase(const std::string& bookId);
    std::optional<catalogue::Book> findById(const std::string& bookId) const;
    std::vector<catalogue::Book> search(const std::string& query,
                                        SearchField field = SearchField::Any) const;
    std::size_t size() const;

private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, catalogue::Book> entries_;
};

} // namespace library::search

#endif // MODULE3_SEARCH_INDEX_H
