// Tiny workloads for the guide. Reuse the same algorithms as the measured runs.
#include "algorithms/MemoryAllocator.h"
#include "algorithms/Scheduler.h"
#include "cache/SearchCache.h"
#include <iostream>
#include <string>
using namespace std;
using namespace library::algorithms;
using namespace library::circulation;
using namespace library::search;

void memory(FitPolicy policy, string name) {
    vector<size_t> free{10,6,4};
    for (size_t request : {5,9,4}) {
        const auto result=allocate(policy,free,{request});
        string chosen="No fit";
        for (size_t i=0;i<free.size();++i)
            if (free[i]!=result.remainingHoles[i])
                chosen=string("Block ")+char('A'+i);
        free=result.remainingHoles;
        cout<<"memory\t"<<name<<'\t'<<request<<'\t'<<chosen;
        for (auto n:free) cout<<'\t'<<n;
        cout<<'\t'<<result.externalFragmentation<<'\n';
    }
}
void queueDemo(SchedulingPolicy policy,string name) {
    const vector<SchedulingRequest> jobs{{1,0,4,1},{2,1,5,2},{3,2,1,9}};
    const auto r=simulate(policy,jobs);
    for(size_t i=0;i<jobs.size();++i) {
        auto j=jobs.at(r.executionOrder.at(i)-1);
        cout<<"schedule\t"<<name<<'\t'<<char('A'+j.id-1)<<'\t'<<j.arrivalTime
            <<'\t'<<j.burstTime<<'\t'<<j.priority<<'\t'<<r.waitingTimes.at(i)<<'\n';
    }
}
void cacheDemo(CachePolicy policy,string name) {
    BasicSearchCache<char,int> cache(2,policy);
    for(char q:string("ABACA")) {
        bool hit=cache.get(q).has_value();
        if(!hit) cache.put(q,1);
        cout<<"cache\t"<<name<<'\t'<<q<<'\t'<<(hit?"Hit":"Miss")<<'\t';
        for(char k:cache.orderSnapshot()) cout<<k;
        cout<<'\t'<<cache.stats().hits<<'\n';
    }
}
int main() {
    memory(FitPolicy::FirstFit,"First-fit");
    memory(FitPolicy::BestFit,"Best-fit");
    queueDemo(SchedulingPolicy::FCFS,"FCFS");
    queueDemo(SchedulingPolicy::Priority,"Priority");
    cacheDemo(CachePolicy::Lru,"LRU");
    cacheDemo(CachePolicy::Fifo,"FIFO");
}
