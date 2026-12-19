#include <sys/syscall.h>
#include <set>
// Long-lived module process. stdin/stdout are dedicated request/reply pipes.
// Each FIFO has one source, one destination and one outstanding record at a time.
#include "catalogue/ThreadWorkers.h"
#include "circulation/CirculationThreads.h"
#include "sync/BorrowLimiter.h"
#include "concurrency/DetachedIndexBuilder.h"
#include "concurrency/SearchService.h"
#include <csignal>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <iostream>
#include <sstream>
#include <map>
#include <thread>
#include <future>
#include <chrono>
#include <cerrno>
#include <cstring>
#include <algorithm>
using namespace std;
using namespace library;
using namespace library::catalogue;
using namespace library::circulation;
using namespace library::search;
using Fields=vector<string>;
volatile sig_atomic_t deleted=0, refreshIndex=0;
static void notice(int s) { if(s==SIGUSR1) deleted=1; else refreshIndex=1; }
static Fields split(const string& s){
    istringstream in(s); Fields v;
    for(string t;getline(in,t,'\t');) v.push_back(t);
    return v;
}
static string encode(const Book& b){
    return b.id+"\t"+b.title+"\t"+b.author+"\t"+(b.available?"1":"0");
}
static string sendRecord(const string& path,string s){
    s+='\n';
    if(s.size()>4096) return "ERR record too long";
    int fd=open(path.c_str(),O_WRONLY|O_NONBLOCK|O_NOFOLLOW);
    if(fd<0) return "ERR "+path+" "+strerror(errno);
    ssize_t n;
    do n=write(fd,s.data(),s.size()); while(n<0 && errno==EINTR);
    int e=errno; close(fd);
    return n==(ssize_t)s.size()?"OK "+path+" wrote "+to_string(n)+" bytes":"ERR "+path+" "+strerror(e);
}
class Module {
    int probe=-1;
    string role;
    map<string,int> inputs;
    Catalogue cat;
    ThreadWorkers edits{cat,2};
    LoanManager loans;
    BorrowLimiter limiter{2};
    map<string,Book> records;
    shared_ptr<SearchIndex> idx=make_shared<SearchIndex>();
    SearchService service{idx,2};
    void reindex(){
        vector<Book> v;
        for(auto& item:records) v.push_back(item.second);
        auto done=make_shared<atomic<bool>>(false);
        launchDetachedIndexBuild(idx,[v]{return v;},done);
        while(!done->load()) this_thread::sleep_for(chrono::milliseconds(1));
    }
    LoanResult borrow(string id,string who){
        if(!limiter.acquire()) return LoanResult::InvalidInput;
        auto r=CirculationThreads::borrowAsync(loans,id,who);
        limiter.release(); return r;
    }
    string receive(const string& channel){
        char buf[4096];
        auto n=read(inputs.at(channel),buf,sizeof(buf));
        if(n<=0 || buf[n-1]!='\n') return "ERR no complete FIFO record";
        Fields v=split(string(buf,n-1));
        string op=v.at(0),id=v.at(1);
        Book b;
        if(role=="cat"){
            if(!cat.findBook(id,b)) return "ERR unknown book";
            if(op=="LOOK") return "OK lookup\t"+encode(b);
            if(op!="LOAN") return "ERR invalid circulation record";
            b.available=v.at(2)=="1";
            if(edits.updateBook(b)!=Result::Success) return "ERR update failed";
            return "OK availability\t"+encode(b);
        }
        if(op=="DEL") records.erase(id);
        else if(op=="BOOK") records[id]={id,v.at(2),v.at(3),v.at(4)=="1"};
        else return "ERR invalid catalogue message";
        if(role=="search") reindex();
        return "OK "+channel+" applied "+id;
    }
public:
    Module(string name):role(name){
        for(auto path:role=="cat"?Fields{"circ2cat","search2cat"}:
                      role=="circ"?Fields{"cat2circ"}:Fields{"cat2search"}){
            int fd=open(path.c_str(),O_RDONLY|O_NONBLOCK|O_NOFOLLOW);
            if(fd<0) throw runtime_error("FIFO open failed");
            inputs[path]=fd;
        }
    }
    string command(const Fields& v){
        string op=v.at(0);
        if(op=="RESTORE"){
            bool available=v.size()==4;
            Book b{v.at(1),v.at(2),v.at(3),available};
            if(role=="cat"){
                if(cat.addBook(b)!=Result::Success) return "ERR restore";
            }else{
                records[b.id]=b;
                if(role=="search") idx->upsert(b);
                if(role=="circ" && !available && borrow(b.id,v.at(4))!=LoanResult::Success)
                    return "ERR restore loan";
            }
            return "OK snapshot restored";
        }
        // Test a reader disappearing between a successful open and write.
        if(role=="circ" && op=="OPEN_PROBE"){
            probe=open("circ2cat",O_WRONLY|O_NONBLOCK|O_NOFOLLOW);
            return probe<0?"ERR open probe":"OK writer open";
        }
        if(role=="circ" && op=="WRITE_PROBE"){
            ssize_t n=write(probe,"probe\n",6);
            int saved=errno;
            close(probe);probe=-1;
            return n<0 && saved==EPIPE?"OK EPIPE handled":"ERR expected EPIPE";
        }
        if(op=="LOAD" && role=="circ"){
            int n=v.size()>1?stoi(v.at(1)):8, cap=v.size()>2?stoi(v.at(2)):2;
            if(n<1||n>32||cap<1||cap>32) return "ERR invalid limits";
            BorrowLimiter probeLimit(cap);
            auto& testLimit=v.size()>1?probeLimit:limiter;
            atomic<int> active{0},peak{0};
            promise<void> release; auto start=release.get_future().share();
            vector<thread> pool;
            for(int i=0;i<n;i++) pool.emplace_back([&]{
                start.wait();
                if(!testLimit.acquire()) return;
                int now=++active, high=peak.load();
                while(high<now && !peak.compare_exchange_weak(high,now)){}
                this_thread::sleep_for(chrono::milliseconds(25));
                --active;testLimit.release();
            });
            release.set_value();
            for(auto& t:pool) t.join();
            return "OK "+to_string(n)+" requests | semaphore peak="+to_string(peak.load())+"\t"+to_string(peak.load());
        }
        if(op=="PING") return "OK ready";
        if(op=="READ") return receive(v.at(1));
        if(op=="CLOSE"){ auto& fd=inputs.at(v.at(1));close(fd);fd=-1;return "OK disconnected"; }
        if(op=="CHECK" && role=="circ"){
            if(!deleted) return "ERR waiting for SIGUSR1";
            deleted=0; int count=0;
            for(auto& l:loans.getLoans()) if(l.active && !records.count(l.bookId)) count++;
            return "OK SIGUSR1 orphan loans="+to_string(count);
        }
        if(op=="REFRESH" && role=="search"){
            if(!refreshIndex) return "ERR waiting for SIGALRM";
            refreshIndex=0; reindex();
            return "OK SIGALRM detached rebuild size="+to_string(idx->size());
        }
        auto id=v.at(1);
        if(role=="cat"){
            if(op=="PAIR_ADD" || op=="PAIR_UPDATE"){
                bool add=op=="PAIR_ADD";
                Book rows[2];
                for(int k=0;k<2;++k){
                    int j=1+k*3;
                    Book original;
                    bool exists=cat.findBook(v.at(j),original);
                    if(add && exists) return "ERR duplicate ID";
                    if(!add && !exists) return "ERR unknown book";
                    rows[k]={v.at(j),v.at(j+1),v.at(j+2),!exists || original.available};
                }
                // Reserve each ID once per batch. A mutex alone cannot reject stale updates.
                mutex guard;
                set<string> claimed;
                vector<int> order;
                string trace;
                promise<void> release;
                auto gate=release.get_future().share();
                auto job=[&](int k){
                    gate.wait();
                    {
                        lock_guard<mutex> lock(guard);
                        bool won=claimed.insert(rows[k].id).second;
                        trace+=" Row "+to_string(k+1)+" TID "+to_string(syscall(SYS_gettid))+
                              (won?" accepted":" conflict");
                        if(!won) return true;
                        order.push_back(k);
                    }
                    return (add?edits.addBook(rows[k]):edits.updateBook(rows[k]))==Result::Success;
                };
                future<bool> a,b;
                try { a=async(launch::async,job,0); b=async(launch::async,job,1); }
                catch(...) {release.set_value();throw;}
                release.set_value();
                bool x=a.get(), y=b.get();
                if(!x || !y) return "ERR worker failure";
                for(int k:order)trace+="\t"+to_string(k);
                return "OK batch\t"+trace;
            }
            Book b; bool found=cat.findBook(id,b);
            if(op=="ADD" || op=="UPDATE"){
                if(op=="ADD" && found) return "ERR duplicate ID";
                if(op=="UPDATE" && !found) return "ERR unknown book";
                Book next{id,v.at(2),v.at(3),!found || b.available};
                auto r=op=="ADD"?edits.addBook(next):edits.updateBook(next);
                if(r!=Result::Success) return "ERR invalid book";
                return string("OK ")+(op=="ADD"?"add thread":"update thread stack=1MiB semaphore=2")+"\t"+encode(next);
            }
            if(op=="PUBLISH"){
                auto target=v.at(2);
                if(target!="cat2circ" && target!="cat2search") return "ERR unknown channel";
                return sendRecord(target,found?"BOOK\t"+encode(b):"DEL\t"+id);
            }
            if(!found) return "ERR unknown book";
            if(op=="DELETE"){
                if(!b.available) return "ERR active loan";
                return cat.deleteBook(id)==Result::Success?"OK deleted":"ERR delete failed";
            }
        }else if(role=="circ"){
            if(!records.count(id)) return "ERR unknown book";
            auto& b=records.at(id);
            if(op=="REPORT") return sendRecord("circ2cat","LOAN\t"+id+"\t"+(b.available?"1":"0"));
            if(op=="RACE"){
                if(!b.available) return "ERR already borrowed";
                Fields names(v.begin()+2,v.end());
                if(names.empty()) names={"Alice","Bilal"};
                if(names.size()<2 || names.size()>12) return "ERR need 2-12 borrowers";
                loans.trace.clear();
                promise<void> start; auto gate=start.get_future().share();
                vector<future<bool>> jobs;
                try {
                    for(auto who:names) jobs.push_back(async(launch::async,[&,who]{
                        gate.wait();return borrow(id,who)==LoanResult::Success;
                    }));
                } catch(...) { start.set_value(); throw; }
                start.set_value();
                int accepted=0; string winner,order;
                for(size_t i=0;i<jobs.size();++i)
                    if(jobs[i].get()){accepted++; winner=names[i];}
                if(accepted!=1) return "ERR race invariant failed";
                for(auto& item:loans.trace) order+=(order.empty()?"":" -> ")+item;
                b.available=false;
                return "OK 1 accepted, "+to_string(names.size()-1)+" rejected | mutex + semaphore\t"+winner+"\t"+order;
            }
            if(op=="BORROW"){
                if(!b.available || borrow(id,v.at(2))!=LoanResult::Success) return "ERR already borrowed";
                b.available=false;return "OK borrowed | thread + mutex + semaphore";
            }
            if(op=="RETURN"){
                auto p=make_shared<promise<LoanResult>>(); auto result=p->get_future();
                if(!CirculationThreads::returnDetached(loans,id,v.at(2),[p](LoanResult r){p->set_value(r);}))
                    return "ERR thread creation";
                if(result.get()!=LoanResult::Success) return "ERR no matching active loan";
                b.available=true;return "OK returned | detached thread";
            }
        }else if(role=="search"){
            if(op=="LOOK") return sendRecord("search2cat","LOOK\t"+id);
            if(op=="SEARCH"){
                auto field=map<string,SearchField>{{"Any",SearchField::Any},{"Title",SearchField::Title},
                  {"Author",SearchField::Author},{"ID",SearchField::Id}}.at(v.at(2));
                string out="OK async search | semaphore=2";
                for(auto& b:service.searchAsync(id,field).get()) out+="\t"+b.id;
                return out;
            }
        }
        return "ERR unknown operation";
    }
};
int main(int argc,char** argv){
    if(argc!=2) return 2;
    signal(SIGPIPE,SIG_IGN);
    signal(SIGUSR1,notice);signal(SIGALRM,notice);
    Module module(argv[1]);
    string line;
    while(getline(cin,line)){
        try{cout<<module.command(split(line))<<endl;}
        catch(const exception& e){cout<<"ERR "<<e.what()<<endl;}
    }
}
