#ifndef MODULE1_MEMORY_ALLOCATOR_H
#define MODULE1_MEMORY_ALLOCATOR_H

#include <cstddef>
#include <vector>

namespace library::algorithms {

enum class FitPolicy { FirstFit, BestFit };

struct AllocationResult {
    std::size_t allocated = 0;
    std::vector<std::size_t> remainingHoles;
    std::size_t totalFree = 0;
    std::size_t largestHole = 0;
    double externalFragmentation = 0.0;
};

AllocationResult allocate(FitPolicy policy,
                          const std::vector<std::size_t>& initialHoles,
                          const std::vector<std::size_t>& requests);

} // namespace library::algorithms

#endif
