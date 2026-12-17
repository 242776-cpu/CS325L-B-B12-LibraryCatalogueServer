#include "../app/ProcessGroupController.h"

#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    ProcessGroupController group;
    if (!group.start(3)) {
        std::cerr << "FAIL: could not start process group\n";
        return 1;
    }
    if (!group.running()) {
        std::cerr << "FAIL: group not reported as running\n";
        return 1;
    }
    if (!group.pause()) {
        std::cerr << "FAIL: could not pause process group\n";
        group.stop();
        return 1;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(40));
    const auto elapsed = group.stop();
    if (group.running()) {
        std::cerr << "FAIL: group still reported as running after stop\n";
        return 1;
    }
    if (elapsed < 0) {
        std::cerr << "FAIL: invalid shutdown duration\n";
        return 1;
    }

    // Confirm the controller can create and stop a fresh group after cleanup.
    if (!group.start(2)) {
        std::cerr << "FAIL: could not restart process group after stop\n";
        return 1;
    }
    group.stop();
    if (group.running()) {
        std::cerr << "FAIL: second group did not stop\n";
        return 1;
    }

    std::cout << "PASS: process-group start, pause, stop-after-pause, reap and restart\n";
    return 0;
}
