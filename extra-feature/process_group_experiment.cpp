#include "../app/ProcessGroupController.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <thread>

int main(int argc, char **argv)
{
    const std::filesystem::path output = argc > 1
        ? argv[1]
        : "extra-feature/process_group_experiment.csv";
    std::error_code ec;
    std::filesystem::create_directories(output.parent_path(), ec);
    if (ec) {
        std::cerr << "Cannot create experiment output directory: " << ec.message() << '\n';
        return 1;
    }

    std::ofstream csv(output);
    if (!csv) {
        std::cerr << "Cannot create experiment CSV: " << output << '\n';
        return 1;
    }
    csv << "workers,shutdown_time_ms\n";

    ProcessGroupController controller;
    const int workerCounts[] = {1, 2, 4, 8, 16};
    for (const int count : workerCounts) {
        if (!controller.start(count)) {
            controller.stop();
            std::cerr << "Could not start worker group with " << count << " workers\n";
            return 1;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        const double elapsed = controller.stop();
        csv << count << ',' << std::fixed << std::setprecision(3) << elapsed << '\n';
        if (!csv) {
            std::cerr << "Could not write experiment result\n";
            return 1;
        }
    }

    std::cout << "Process-group shutdown experiment saved to " << output << '\n';
    return 0;
}
