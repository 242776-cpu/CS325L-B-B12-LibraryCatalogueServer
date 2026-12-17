#include "catalogue/Catalogue.h"

#include <iostream>
#include <string>

using library::catalogue::Book;
using library::catalogue::Catalogue;
using library::catalogue::Result;

int main(int argc, char** argv)
{
    if (argc == 2 && std::string(argv[1]) == "--self-test") {
        Catalogue catalogue;

        const Book first{"B-100", "Operating Systems", "Abraham Silberschatz", true};

        if (catalogue.addBook(first) != Result::Success)
            return 1;

        if (catalogue.addBook(first) != Result::AlreadyExists)
            return 1;

        Book updated{"B-100", "Operating Systems Concepts",
                     "Abraham Silberschatz", false};

        if (catalogue.updateBook(updated) != Result::Success)
            return 1;

        Book found;
        if (!catalogue.findBook("B-100", found))
            return 1;

        if (found.title != updated.title || found.available)
            return 1;

        if (catalogue.deleteBook("B-100") != Result::Success)
            return 1;

        if (catalogue.findBook("B-100", found))
            return 1;

        if (catalogue.addBook({"", "Invalid Book", "Unknown", true})
            != Result::InvalidInput)
            return 1;

        std::cout << "Catalogue operations self-test: PASS\n";
        return 0;
    }

    std::cout << "Catalogue Server — Module 1\n";
    std::cout << "Catalogue data layer initialized.\n";
    std::cout << "Run with --self-test to test catalogue operations.\n";

    return 0;
}
