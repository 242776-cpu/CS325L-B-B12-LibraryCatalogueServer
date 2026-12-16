#include "index/SearchIndex.h"

#include <algorithm>
#include <cctype>
#include <mutex>

namespace library::search {
namespace {
std::string lowerCopy(std::string value)
{
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

bool containsInsensitive(const std::string& value, const std::string& needle)
{
    return lowerCopy(value).find(needle) != std::string::npos;
}
} // namespace

void SearchIndex::rebuild(const std::vector<catalogue::Book>& books)
{
    std::unordered_map<std::string, catalogue::Book> replacement;
    replacement.reserve(books.size());
    for (const auto& book : books) {
        if (!book.id.empty() && !book.title.empty() && !book.author.empty())
            replacement[book.id] = book;
    }
    std::unique_lock<std::shared_mutex> lock(mutex_);
    entries_.swap(replacement);
}

bool SearchIndex::upsert(const catalogue::Book& book)
{
    if (book.id.empty() || book.title.empty() || book.author.empty()) return false;
    std::unique_lock<std::shared_mutex> lock(mutex_);
    entries_[book.id] = book;
    return true;
}

bool SearchIndex::erase(const std::string& bookId)
{
    if (bookId.empty()) return false;
    std::unique_lock<std::shared_mutex> lock(mutex_);
    return entries_.erase(bookId) != 0;
}

std::optional<catalogue::Book> SearchIndex::findById(const std::string& bookId) const
{
    std::shared_lock<std::shared_mutex> lock(mutex_);
    const auto found = entries_.find(bookId);
    if (found == entries_.end()) return std::nullopt;
    return found->second;
}

std::vector<catalogue::Book> SearchIndex::search(const std::string& query,
                                                  SearchField field) const
{
    const std::string needle = lowerCopy(query);
    std::vector<catalogue::Book> result;
    if (needle.empty()) return result;

    std::shared_lock<std::shared_mutex> lock(mutex_);
    result.reserve(entries_.size());
    for (const auto& item : entries_) {
        const auto& book = item.second;
        const bool match =
            ((field == SearchField::Any || field == SearchField::Id) && containsInsensitive(book.id, needle)) ||
            ((field == SearchField::Any || field == SearchField::Title) && containsInsensitive(book.title, needle)) ||
            ((field == SearchField::Any || field == SearchField::Author) && containsInsensitive(book.author, needle));
        if (match) result.push_back(book);
    }
    std::sort(result.begin(), result.end(),
              [](const catalogue::Book& a, const catalogue::Book& b) { return a.id < b.id; });
    return result;
}

std::size_t SearchIndex::size() const
{
    std::shared_lock<std::shared_mutex> lock(mutex_);
    return entries_.size();
}

} // namespace library::search
