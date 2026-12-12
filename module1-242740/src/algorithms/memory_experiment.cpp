#include "MemoryAllocator.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using library::algorithms::FitPolicy;
using library::algorithms::allocate;

int main(int argc, char* argv[]) {
    const std::string output = argc > 1 ? argv[1] : "module1-242740/results/fragmentation.csv";
    std::ofstream csv(output);
    if (!csv) {
        std::cerr << "Could not create " << output
                  << ". Ensure its parent directory exists.\n";
        return 1;
    }

    csv << "records,first_fit_fragmentation,best_fit_fragmentation,"
           "first_fit_allocated,best_fit_allocated\n";

    for (std::size_t records = 20; records <= 200; records += 20) {
        // Same deterministic memory layout and requests for both policies.
        std::vector<std::size_t> holes;
        std::vector<std::size_t> requests;
        for (std::size_t i = 0; i < records; ++i) {
            holes.push_back(35 + ((i * 17 + 13) % 90));
            requests.push_back(10 + ((i * 29 + 7) % 75));
        }

        const auto first = allocate(FitPolicy::FirstFit, holes, requests);
        const auto best = allocate(FitPolicy::BestFit, holes, requests);

        csv << records << ','
            << first.externalFragmentation << ','
            << best.externalFragmentation << ','
            << first.allocated << ','
            << best.allocated << '\n';
    }

    std::cout << "Experiment completed. Results saved to: " << output << '\n';
    std::cout << "Fragmentation = 1 - (largest free block / total free memory).\n";
    return 0;
}
