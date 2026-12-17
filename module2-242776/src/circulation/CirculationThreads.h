#ifndef MODULE2_CIRCULATION_THREADS_H
#define MODULE2_CIRCULATION_THREADS_H
#include "LoanManager.h"
#include <string>
#include <functional>
namespace library::circulation {
class CirculationThreads {
public:
    static LoanResult borrowAsync(LoanManager& manager, const std::string& bookId,
                                  const std::string& borrowerId);
    // Return runs on a detached POSIX thread. Completion callback runs on that thread.
    static bool returnDetached(LoanManager& manager, std::string bookId,
                               std::string borrowerId,
                               std::function<void(LoanResult)> completion);
};
}
#endif
