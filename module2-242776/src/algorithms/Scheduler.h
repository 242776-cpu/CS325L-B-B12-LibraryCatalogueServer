#ifndef MODULE2_SCHEDULER_H
#define MODULE2_SCHEDULER_H
#include <cstddef>
#include <vector>
namespace library::circulation {
struct SchedulingRequest {
    int id;
    int arrivalTime;
    int burstTime;
    int priority; // larger number means higher priority
};
enum class SchedulingPolicy { FCFS, Priority };
struct SchedulingResult {
    double averageWaitingTime=0.0;
    std::vector<int> executionOrder;
    std::vector<int> waitingTimes;
};
SchedulingResult simulate(SchedulingPolicy policy,
                          const std::vector<SchedulingRequest>& requests);
}
#endif
