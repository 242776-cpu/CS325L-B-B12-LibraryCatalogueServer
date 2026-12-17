#ifndef MODULE1_CATALOGUE_H
#define MODULE1_CATALOGUE_H

#include <mutex>
#include <string>
#include <vector>

namespace library::catalogue {

struct Book {
    std::string id;
    std::string title;
    std::string author;
    bool available = true;
};

enum class Result {
    Success,
    InvalidInput,
    AlreadyExists,
    NotFound
};

class Catalogue {
public:
    Result addBook(const Book& book);
    Result updateBook(const Book& book);
    Result deleteBook(const std::string& id);

    bool findBook(const std::string& id, Book& result) const;
    std::vector<Book> getAllBooks() const;

private:
    mutable std::mutex mutex_;
    std::vector<Book> books_;

    static bool isValid(const Book& book);
};

} // namespace library::catalogue

#endif
