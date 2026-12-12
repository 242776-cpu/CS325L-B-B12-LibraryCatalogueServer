#include "algorithms/MemoryAllocator.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

int main() {
    using namespace library::algorithms;

    const std::vector<std::size_t> holes{100, 500, 200, 300, 600};
    const std::vector<std::size_t> requests{212, 417, 112, 426};

    const auto first = allocate(FitPolicy::FirstFit, holes, requests);
    const auto best = allocate(FitPolicy::BestFit, holes, requests);

    assert(first.allocated <= requests.size());
    assert(best.allocated <= requests.size());
    assert(first.externalFragmentation >= 0.0 &&
           first.externalFragmentation <= 1.0);
    assert(best.externalFragmentation >= 0.0 &&
           best.externalFragmentation <= 1.0);

    const auto empty = allocate(FitPolicy::BestFit, {}, {10, 20});
    assert(empty.allocated == 0);
    assert(empty.totalFree == 0);
    assert(empty.externalFragmentation == 0.0);

    const auto simple = allocate(FitPolicy::FirstFit, {100}, {40});
    assert(simple.allocated == 1);
    assert(simple.totalFree == 60);
    assert(simple.largestHole == 60);
    assert(std::abs(simple.externalFragmentation) < 1e-9);

    std::cout << "First-fit / Best-fit tests: PASS\n";
    return 0;
}
