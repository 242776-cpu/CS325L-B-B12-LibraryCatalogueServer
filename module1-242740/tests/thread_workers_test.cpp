#include "catalogue/Catalogue.h"
#include "catalogue/ThreadWorkers.h"

#include <iostream>

using namespace library::catalogue;

int main()
{
    Catalogue catalogue;
    ThreadWorkers workers(catalogue, 2);

    const Book first{"OS-101", "Operating Systems", "Silberschatz", true};
    if (workers.addBook(first) != Result::Success) {
        std::cerr << "Add worker test failed\n";
        return 1;
    }

    Book updated{"OS-101", "Modern Operating Systems",
                 "Tanenbaum", false};
    if (workers.updateBook(updated) != Result::Success) {
        std::cerr << "Custom-stack update worker test failed\n";
        return 1;
    }

    Book found;
    if (!catalogue.findBook("OS-101", found) ||
        found.title != "Modern Operating Systems" ||
        found.available) {
        std::cerr << "Updated record verification failed\n";
        return 1;
    }

    std::cout << "Thread workers self-test: PASS\n";
    return 0;
}
