#include "cache/SearchCache.h"

#include <cassert>
#include <iostream>
#include <string>

int main()
{
    using namespace library::search;
    BasicSearchCache<std::string, int> lru(2, CachePolicy::Lru);
    lru.put("a", 1); lru.put("b", 2);
    assert(lru.get("a").value() == 1); // Make a most-recently-used.
    lru.put("c", 3);
    assert(lru.get("b") == std::nullopt);
    assert(lru.get("a").value() == 1);
    assert(lru.stats().evictions == 1);

    BasicSearchCache<std::string, int> fifo(2, CachePolicy::Fifo);
    fifo.put("a", 1); fifo.put("b", 2);
    assert(fifo.get("a").value() == 1); // A hit does not change FIFO order.
    fifo.put("c", 3);
    assert(fifo.get("a") == std::nullopt);
    assert(fifo.get("b").value() == 2);
    assert(fifo.stats().evictions == 1);

    std::cout << "Module 3 M4 LRU/FIFO cache tests: PASS\n";
    return 0;
}
