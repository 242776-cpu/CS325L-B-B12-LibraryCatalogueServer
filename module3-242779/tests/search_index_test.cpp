#include "index/SearchIndex.h"

#include <cassert>
#include <iostream>
#include <thread>
#include <vector>

using library::catalogue::Book;
using library::search::SearchField;
using library::search::SearchIndex;

int main()
{
    SearchIndex index;
    index.rebuild({{"B-1", "Operating Systems", "Abraham Silberschatz", true},
                   {"B-2", "Computer Networks", "Andrew Tanenbaum", false}});
    assert(index.size() == 2);
    assert(index.search("operating").size() == 1);
    assert(index.search("TANENBAUM", SearchField::Author).size() == 1);
    assert(index.search("B-2", SearchField::Id).front().available == false);
    assert(index.search("Networks", SearchField::Title).size() == 1);
    assert(index.search("").empty());
    assert(index.upsert({"B-2", "Modern Networks", "Andrew Tanenbaum", true}));
    assert(index.search("Computer").empty());
    assert(index.search("Modern").size() == 1);
    assert(index.findById("B-2")->available);
    assert(!index.upsert({"", "Invalid", "Record", true}));
    assert(index.erase("B-1"));
    assert(!index.erase("B-1"));
    assert(index.size() == 1);

    // Concurrent readers exercise the shared index lock.
    std::vector<std::thread> readers;
    for (int i = 0; i < 4; ++i)
        readers.emplace_back([&index] { for (int n = 0; n < 100; ++n) (void)index.search("network"); });
    for (auto& thread : readers) thread.join();

    std::cout << "Module 3 M1 search index tests: PASS\n";
    return 0;
}
