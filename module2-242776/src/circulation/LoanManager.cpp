#include <unistd.h>
#include <sys/syscall.h>
#include "LoanManager.h"
#include <algorithm>
#include <cctype>

namespace {
bool equalsIgnoreCase(const std::string& left, const std::string& right)
{
    if (left.size() != right.size())
        return false;

    return std::equal(left.begin(), left.end(), right.begin(),
        [](unsigned char a, unsigned char b) {
            return std::tolower(a) == std::tolower(b);
        });
}
}
namespace library::circulation {
LoanResult LoanManager::borrowBook(const std::string& bookId, const std::string& borrowerId) {
    if (bookId.empty() || borrowerId.empty()) return LoanResult::InvalidInput;
    std::lock_guard<std::mutex> lock(mutex_);
    trace.push_back(borrowerId+" (TID "+std::to_string(syscall(SYS_gettid))+")");
    const auto found = std::find_if(loans_.begin(), loans_.end(),
        [&](const Loan& loan) { return loan.bookId == bookId && loan.active; });
    if (found != loans_.end()) return LoanResult::AlreadyBorrowed;
    loans_.push_back({bookId, borrowerId, true});
    return LoanResult::Success;
}
LoanResult LoanManager::returnBook(const std::string& bookId, const std::string& borrowerId) {
    if (bookId.empty() || borrowerId.empty()) return LoanResult::InvalidInput;
    std::lock_guard<std::mutex> lock(mutex_);
    const auto found = std::find_if(loans_.begin(), loans_.end(),
        [&](const Loan& loan) { return loan.bookId == bookId && equalsIgnoreCase(loan.borrowerId, borrowerId) && loan.active; });
    if (found == loans_.end()) return LoanResult::NotFound;
    found->active = false;
    return LoanResult::Success;
}
std::vector<Loan> LoanManager::getLoans() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return loans_;
}
}
