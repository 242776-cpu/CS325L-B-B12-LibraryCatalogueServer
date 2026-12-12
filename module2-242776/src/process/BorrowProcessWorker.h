#ifndef MODULE2_BORROW_PROCESS_WORKER_H
#define MODULE2_BORROW_PROCESS_WORKER_H
#include <string>
namespace library::circulation {
struct ProcessResult { bool started=false; int exitCode=-1; int signalNumber=0; };
class BorrowProcessWorker {
public:
    static ProcessResult run(const std::string& executable,
                             const std::string& bookId,
                             const std::string& borrowerId);
};
}
#endif
