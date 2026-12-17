#include "catalogue/Catalogue.h"
#include "integration/SearchCoordinator.h"

#include <cassert>
#include <iostream>

int main()
{
    library::catalogue::Catalogue catalogue;
    assert(catalogue.addBook({"BK-1", "Operating Systems", "Silberschatz", true}) == library::catalogue::Result::Success);
    assert(catalogue.addBook({"BK-2", "Computer Networks", "Tanenbaum", true}) == library::catalogue::Result::Success);

    library::search::SearchCoordinator coordinator(catalogue, 2, 8);
    assert(coordinator.search("operating").size() == 1);
    assert(coordinator.search("TANENBAUM").size() == 1);
    assert(coordinator.search("missing").empty());

    assert(catalogue.updateBook({"BK-1", "Advanced Operating Systems", "Silberschatz", true}) == library::catalogue::Result::Success);
    coordinator.refreshFromCatalogue();
    assert(coordinator.search("advanced").size() == 1);
    assert(catalogue.deleteBook("BK-2") == library::catalogue::Result::Success);
    coordinator.refreshFromCatalogue();
    assert(coordinator.search("tanenbaum").empty());

    std::cout << "Module 3 M5 catalogue/search coordinator tests: PASS\n";
    return 0;
}
