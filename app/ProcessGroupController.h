#ifndef PROCESSGROUPCONTROLLER_H
#define PROCESSGROUPCONTROLLER_H

#include <sys/types.h>
#include <vector>

class ProcessGroupController
{
public:
    ProcessGroupController() = default;
    ~ProcessGroupController();

    bool start(int workerCount);
    bool pause();
    bool resume();
    double stop();
    bool running() const;

private:
    pid_t groupId_ = -1;
    std::vector<pid_t> workers_;
};

#endif
