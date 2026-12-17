#include "catalogue/Catalogue.h"

#include <algorithm>

namespace library::catalogue {

bool Catalogue::isValid(const Book& book)
{
    return !book.id.empty()
        && !book.title.empty()
        && !book.author.empty();
}

Result Catalogue::addBook(const Book& book)
{
    if (!isValid(book)) {
        return Result::InvalidInput;
    }

    std::lock_guard<std::mutex> lock(mutex_);

    const auto existing = std::find_if(
        books_.begin(), books_.end(),
        [&book](const Book& item) {
            return item.id == book.id;
        });

    if (existing != books_.end()) {
        return Result::AlreadyExists;
    }

    books_.push_back(book);
    return Result::Success;
}

Result Catalogue::updateBook(const Book& book)
{
    if (!isValid(book)) {
        return Result::InvalidInput;
    }

    std::lock_guard<std::mutex> lock(mutex_);

    const auto existing = std::find_if(
        books_.begin(), books_.end(),
        [&book](const Book& item) {
            return item.id == book.id;
        });

    if (existing == books_.end()) {
        return Result::NotFound;
    }

    *existing = book;
    return Result::Success;
}

Result Catalogue::deleteBook(const std::string& id)
{
    if (id.empty()) {
        return Result::InvalidInput;
    }

    std::lock_guard<std::mutex> lock(mutex_);

    const auto existing = std::find_if(
        books_.begin(), books_.end(),
        [&id](const Book& item) {
            return item.id == id;
        });

    if (existing == books_.end()) {
        return Result::NotFound;
    }

    books_.erase(existing);
    return Result::Success;
}

bool Catalogue::findBook(const std::string& id, Book& result) const
{
    if (id.empty()) {
        return false;
    }
// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.// Lock the catalogue so concurrent threads cannot modify it at the same time.
    std::lock_guard<std::mutex> lock(mutex_);

    const auto existing = std::find_if(
        books_.begin(), books_.end(),
        [&id](const Book& item) {
            return item.id == id;
        });

    if (existing == books_.end()) {
        return false;
    }

    result = *existing;
    return true;
}

std::vector<Book> Catalogue::getAllBooks() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return books_;
}

} // namespace library::catalogue
