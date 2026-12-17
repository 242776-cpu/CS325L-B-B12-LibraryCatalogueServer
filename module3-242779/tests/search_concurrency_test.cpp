#include "concurrency/DetachedIndexBuilder.h"
#include "concurrency/SearchService.h"
#include "signals/IndexRefreshSignal.h"

#include <cassert>
#include <csignal>
#include <chrono>
#include <iostream>
#include <memory>
#include <atomic>
#include <vector>
#include <thread>

using library::catalogue::Book;
using library::search::SearchIndex;

int main()
{
    auto index = std::make_shared<SearchIndex>();
    index->rebuild({{"B-10", "Linux Kernel", "Author One", true},
                    {"B-11", "Operating Systems", "Author Two", false}});
    library::search::SearchService service(index, 2);

    // Confirm the POSIX semaphore never permits more than two concurrent sections.
    library::search::SearchConcurrencyGate gate(2);
    std::atomic<int> active{0};
    std::atomic<int> maximum{0};
    std::vector<std::thread> workers;
    for (int worker = 0; worker < 6; ++worker) {
        workers.emplace_back([&] {
            library::search::SearchPermit permit(gate);
            const int now = active.fetch_add(1) + 1;
            int observed = maximum.load();
            while (now > observed && !maximum.compare_exchange_weak(observed, now)) {}
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            active.fetch_sub(1);
        });
    }
    for (auto& worker : workers) worker.join();
    assert(maximum.load() <= 2 && maximum.load() >= 1);

    auto first = service.searchAsync("linux");
    auto second = service.searchAsync("systems");
    assert(first.get().size() == 1);
    assert(second.get().size() == 1);

    auto finished = std::make_shared<std::atomic<bool>>(false);
    library::search::launchDetachedIndexBuild(index, [] {
        return std::vector<Book>{{"B-20", "Index Refresh", "Worker", true}};
    }, finished);
    for (int attempt = 0; attempt < 200 && !finished->load(std::memory_order_acquire); ++attempt)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    assert(finished->load(std::memory_order_acquire));
    assert(index->size() == 1 && index->search("refresh").size() == 1);

    assert(library::search::IndexRefreshSignal::install());
    std::raise(SIGALRM);
    assert(library::search::IndexRefreshSignal::consumeRequest());
    assert(!library::search::IndexRefreshSignal::consumeRequest());
    library::search::IndexRefreshSignal::cancel();

    std::cout << "Module 3 M2 concurrency and signal tests: PASS\n";
    return 0;
}
