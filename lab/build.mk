CXXFLAGS = -std=c++17 -O1 -pthread -Wall -Wextra
A=module1-242740/src
B=module2-242776/src
C=module3-242779/src
D=.lab-bin
INC=-I$A -I$B -I$C -Icommon/include
WORK=lab/worker.cpp $(wildcard $A/catalogue/*.cpp $B/circulation/*.cpp $B/sync/*.cpp $C/index/*.cpp $C/concurrency/*.cpp)
all: $D/trace $D/worker $D/memory $D/schedule $D/cache $D/groups $D/render
$D:
	mkdir -p $D
$D/worker: $(WORK) $(wildcard $A/*/*.h $B/*/*.h $C/*/*.h) | $D
	$(CXX) $(CXXFLAGS) $(INC) $(WORK) -o $@
$D/memory: $A/algorithms/memory_experiment.cpp $A/algorithms/MemoryAllocator.cpp | $D
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@
$D/schedule: $B/algorithms/scheduling_experiment.cpp $B/algorithms/Scheduler.cpp | $D
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@
$D/cache: $C/algorithms/cache_experiment.cpp $C/cache/SearchCache.h | $D
	$(CXX) $(CXXFLAGS) $(INC) $< -o $@
$D/groups: extra-feature/process_group_experiment.cpp app/ProcessGroupController.cpp | $D
	$(CXX) $(CXXFLAGS) $^ -o $@
$D/render: extra-feature/cpp_graph_generator.cpp | $D
	$(CXX) $(CXXFLAGS) $^ -o $@
$D/trace: lab/trace.cpp $A/algorithms/MemoryAllocator.cpp $B/algorithms/Scheduler.cpp $C/cache/SearchCache.h | $D
	$(CXX) $(CXXFLAGS) $(INC) $(filter %.cpp,$^) -o $@
