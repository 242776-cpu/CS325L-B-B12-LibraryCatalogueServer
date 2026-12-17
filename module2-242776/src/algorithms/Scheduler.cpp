#include "Scheduler.h"
#include <algorithm>
#include <numeric>
#include <limits>
namespace library::circulation {
SchedulingResult simulate(SchedulingPolicy policy,
                          const std::vector<SchedulingRequest>& requests) {
    SchedulingResult result;
    std::vector<SchedulingRequest> pending=requests;
    int clock=0;
    while(!pending.empty()) {
        std::vector<std::size_t> ready;
        for(std::size_t i=0;i<pending.size();++i)
            if(pending[i].arrivalTime<=clock) ready.push_back(i);
        if(ready.empty()) {
            clock=std::min_element(pending.begin(),pending.end(),
                [](const auto& a,const auto& b){return a.arrivalTime<b.arrivalTime;})->arrivalTime;
            continue;
        }
        auto chosen=ready.front();
        for(auto idx:ready) {
            const auto& a=pending[idx]; const auto& b=pending[chosen];
            bool better = policy==SchedulingPolicy::FCFS
                ? (a.arrivalTime<b.arrivalTime || (a.arrivalTime==b.arrivalTime && a.id<b.id))
                : (a.priority>b.priority || (a.priority==b.priority &&
                    (a.arrivalTime<b.arrivalTime || (a.arrivalTime==b.arrivalTime && a.id<b.id))));
            if(better) chosen=idx;
        }
        auto task=pending[chosen];
        result.executionOrder.push_back(task.id);
        result.waitingTimes.push_back(clock-task.arrivalTime);
        clock+=std::max(0,task.burstTime);
        pending.erase(pending.begin()+static_cast<std::ptrdiff_t>(chosen));
    }
    if(!result.waitingTimes.empty()) {
        const auto total=std::accumulate(result.waitingTimes.begin(),result.waitingTimes.end(),0LL);
        result.averageWaitingTime=static_cast<double>(total)/result.waitingTimes.size();
    }
    return result;
}
}
