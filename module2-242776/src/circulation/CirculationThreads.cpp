#include "CirculationThreads.h"
#include <pthread.h>
#include <thread>
#include <memory>
namespace library::circulation {
LoanResult CirculationThreads::borrowAsync(LoanManager& manager,
        const std::string& bookId,const std::string& borrowerId) {
    LoanResult result=LoanResult::InvalidInput;
    std::thread worker([&] { result=manager.borrowBook(bookId,borrowerId); });
    worker.join();
    return result;
}
namespace {
struct ReturnTask {
    LoanManager* manager;
    std::string bookId, borrowerId;
    std::function<void(LoanResult)> completion;
};
void* returnEntry(void* raw) {
    std::unique_ptr<ReturnTask> task(static_cast<ReturnTask*>(raw));
    LoanResult result=task->manager->returnBook(task->bookId,task->borrowerId);
    if(task->completion) task->completion(result);
    return nullptr;
}
}
bool CirculationThreads::returnDetached(LoanManager& manager,std::string bookId,
        std::string borrowerId,std::function<void(LoanResult)> completion) {
    auto task=std::make_unique<ReturnTask>(ReturnTask{&manager,std::move(bookId),
                                                       std::move(borrowerId),std::move(completion)});
    pthread_attr_t attr;
    if(pthread_attr_init(&attr)!=0) return false;
    if(pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_DETACHED)!=0) {
        pthread_attr_destroy(&attr); return false;
    }
    pthread_t thread;
    int rc=pthread_create(&thread,&attr,returnEntry,task.get());
    pthread_attr_destroy(&attr);
    if(rc!=0) return false;
    task.release();
    return true;
}
}
