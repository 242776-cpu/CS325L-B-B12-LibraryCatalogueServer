#include "cache/SearchCache.h"
#include <fstream>
#include <iostream>
#include <vector>
using namespace library::search;
int main(int argc,char** argv){
    std::ofstream csv(argc>1?argv[1]:"module3-242779/results/lru_vs_fifo.csv");
    if(!csv) return 1;
    const std::vector<std::string> trace={"linux","os","networks","linux","algorithms","os",
      "linux","databases","os","networks","linux","compilers","os","linux","databases","networks"};
    csv<<"capacity,lru_rate,fifo_rate,lru_hits,fifo_hits,requests\n";
    for(int size=1;size<=8;size++){
        BasicSearchCache<std::string,int> a(size,CachePolicy::Lru), b(size,CachePolicy::Fifo);
        for(const auto& q:trace){
            if(!a.get(q)) a.put(q,1);
            if(!b.get(q)) b.put(q,1);
        }
        auto l=a.stats().hits,f=b.stats().hits;
        csv<<size<<','<<double(l)/trace.size()<<','<<double(f)/trace.size()<<','
           <<l<<','<<f<<','<<trace.size()<<'\n';
    }
    return csv.good()?0:1;
}
