#include "catalogue/Catalogue.h"
#include "circulation/LoanManager.h"
#include "integration/SearchCoordinator.h"

#include <iostream>

using library::catalogue::Book;
using library::catalogue::Catalogue;
using library::catalogue::Result;
using library::circulation::LoanManager;
using library::circulation::LoanResult;
using library::search::SearchCoordinator;

int main()
{
    Catalogue catalogue;
    LoanManager loans;
    SearchCoordinator search(catalogue);

    const Book initial{"OS-DEMO-01", "Operating Systems in Practice", "A. Example", true};
    if (catalogue.addBook(initial) != Result::Success) {
        std::cerr << "FAIL: could not add catalogue record\n";
        return 1;
    }
    search.refreshFromCatalogue();

    auto matches = search.search("Operating Systems");
    if (matches.size() != 1 || matches.front().id != initial.id || !matches.front().available) {
        std::cerr << "FAIL: new record was not searchable as available\n";
        return 1;
    }

    if (loans.borrowBook(initial.id, "Ammar") != LoanResult::Success) {
        std::cerr << "FAIL: valid borrow was rejected\n";
        return 1;
    }
    if (loans.borrowBook(initial.id, "STUDENT-02") != LoanResult::AlreadyBorrowed) {
        std::cerr << "FAIL: duplicate active borrow was not rejected\n";
        return 1;
    }

    Book borrowed;
    if (!catalogue.findBook(initial.id, borrowed)) {
        std::cerr << "FAIL: borrowed record disappeared\n";
        return 1;
    }
    borrowed.available = false;
    if (catalogue.updateBook(borrowed) != Result::Success) {
        std::cerr << "FAIL: could not update availability after borrow\n";
        return 1;
    }
    search.refreshFromCatalogue();
    matches = search.search("OS-DEMO-01");
    if (matches.size() != 1 || matches.front().available) {
        std::cerr << "FAIL: search index did not reflect borrowed availability\n";
        return 1;
    }

    if (loans.returnBook(initial.id, "Wrong-Student") != LoanResult::NotFound) {
        std::cerr << "FAIL: return by a different borrower was accepted\n";
        return 1;
    }
    if (loans.returnBook(initial.id, "ammar") != LoanResult::Success) {
        std::cerr << "FAIL: case-insensitive borrower-name return was rejected\n";
        return 1;
    }
    borrowed.available = true;
    if (catalogue.updateBook(borrowed) != Result::Success) {
        std::cerr << "FAIL: could not restore availability after return\n";
        return 1;
    }
    search.refreshFromCatalogue();
    matches = search.search("Practice");
    if (matches.size() != 1 || !matches.front().available) {
        std::cerr << "FAIL: search index did not reflect returned availability\n";
        return 1;
    }

    if (catalogue.deleteBook(initial.id) != Result::Success) {
        std::cerr << "FAIL: could not delete returned book\n";
        return 1;
    }
    search.refreshFromCatalogue();
    if (!search.search("OS-DEMO-01").empty()) {
        std::cerr << "FAIL: deleted record remained searchable\n";
        return 1;
    }

    std::cout << "PASS: catalogue → circulation → search workflow, availability refresh and case-insensitive borrower matching\n";
    return 0;
}
