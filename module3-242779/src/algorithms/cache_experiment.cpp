#include "cache/SearchCache.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char** argv)
{
    const std::string outputPath = argc > 1 ? argv[1] : "module3-242779/results/lru_vs_fifo.csv";
    library::search::BasicSearchCache<std::string, int> lru(3, library::search::CachePolicy::Lru);
    library::search::BasicSearchCache<std::string, int> fifo(3, library::search::CachePolicy::Fifo);
    const std::vector<std::string> workload = {
        "linux", "os", "networks", "linux", "algorithms", "os", "linux", "databases",
        "os", "networks", "linux", "compilers", "os", "linux", "databases", "networks"
    };
    int nextValue = 1;
    for (const auto& query : workload) {
        if (!lru.get(query)) lru.put(query, nextValue);
        if (!fifo.get(query)) fifo.put(query, nextValue);
        ++nextValue;
    }

    std::ofstream csv(outputPath);
    if (!csv) { std::cerr << "Could not open output CSV: " << outputPath << '\n'; return 1; }
    const auto lruStats = lru.stats();
    const auto fifoStats = fifo.stats();
    csv << "policy,requests,hits,misses,evictions,hit_rate\n";
    const auto rate = [&](std::size_t hits) { return workload.empty() ? 0.0 : static_cast<double>(hits) / workload.size(); };
    csv << "LRU," << workload.size() << ',' << lruStats.hits << ',' << lruStats.misses << ',' << lruStats.evictions << ',' << rate(lruStats.hits) << '\n';
    csv << "FIFO," << workload.size() << ',' << fifoStats.hits << ',' << fifoStats.misses << ',' << fifoStats.evictions << ',' << rate(fifoStats.hits) << '\n';
    std::cout << "LRU vs FIFO cache experiment saved to " << outputPath << '\n';
    std::cout << "Workload requests=" << workload.size() << "; LRU hits=" << lruStats.hits
              << "; FIFO hits=" << fifoStats.hits << "\n";
    return 0;
}
