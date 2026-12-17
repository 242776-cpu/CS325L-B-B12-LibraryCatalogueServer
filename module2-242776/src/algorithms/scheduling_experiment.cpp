#include "Scheduler.h"
#include <fstream>
#include <iostream>
#include <vector>
int main(int argc,char* argv[]) {
    const char* output=argc>1?argv[1]:"graphs/circulation/fcfs_priority_waiting_time.csv";
    std::ofstream csv(output);
    if(!csv) { std::cerr<<"Cannot create "<<output<<"\n"; return 1; }
    csv<<"requests,fcfs_average_wait,priority_average_wait\n";
    for(int count=5;count<=50;count+=5) {
        std::vector<library::circulation::SchedulingRequest> jobs;
        for(int i=0;i<count;++i)
            jobs.push_back({i+1,(i*7)%11,2+((i*5)%9),1+((i*13)%5)});
        auto fcfs=library::circulation::simulate(library::circulation::SchedulingPolicy::FCFS,jobs);
        auto priority=library::circulation::simulate(library::circulation::SchedulingPolicy::Priority,jobs);
        csv<<count<<','<<fcfs.averageWaitingTime<<','<<priority.averageWaitingTime<<'\n';
    }
    std::cout<<"FCFS vs Priority experiment saved to "<<output<<"\n";
    std::cout<<"Waiting time is measured from arrival until service starts; Priority is non-preemptive.\n";
}
