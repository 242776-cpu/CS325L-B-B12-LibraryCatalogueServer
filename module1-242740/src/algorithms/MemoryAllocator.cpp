#include "MemoryAllocator.h"

#include <algorithm>

namespace library::algorithms {

AllocationResult allocate(FitPolicy policy,
                          const std::vector<std::size_t>& initialHoles,
                          const std::vector<std::size_t>& requests) {
    AllocationResult result;
    result.remainingHoles = initialHoles;

    for (const std::size_t request : requests) {
        std::size_t selected = result.remainingHoles.size();

        for (std::size_t i = 0; i < result.remainingHoles.size(); ++i) {
            if (result.remainingHoles[i] < request) continue;

            if (selected == result.remainingHoles.size()) {
                selected = i;
            } else if (policy == FitPolicy::BestFit &&
                       result.remainingHoles[i] < result.remainingHoles[selected]) {
                selected = i;
            }

            if (policy == FitPolicy::FirstFit) break;
        }

        if (selected != result.remainingHoles.size()) {
            result.remainingHoles[selected] -= request;
            ++result.allocated;
        }
    }

    for (const std::size_t hole : result.remainingHoles) {
        result.totalFree += hole;
        result.largestHole = std::max(result.largestHole, hole);
    }

    // External fragmentation: proportion of free memory that is not in
    // the largest contiguous free block. It is zero when no memory is free.
    if (result.totalFree != 0) {
        result.externalFragmentation =
            1.0 - static_cast<double>(result.largestHole) /
                      static_cast<double>(result.totalFree);
    }
    return result;
}

} // namespace library::algorithms
