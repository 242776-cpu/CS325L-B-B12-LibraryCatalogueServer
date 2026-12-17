#ifndef MODULE2_LOAN_MANAGER_H
#define MODULE2_LOAN_MANAGER_H
#include <mutex>
#include <string>
#include <vector>
namespace library::circulation {
struct Loan {
    std::string bookId;
    std::string borrowerId;
    bool active = true;
};
enum class LoanResult { Success, InvalidInput, AlreadyBorrowed, NotFound };
class LoanManager {
public:
    LoanResult borrowBook(const std::string& bookId, const std::string& borrowerId);
    LoanResult returnBook(const std::string& bookId, const std::string& borrowerId);
    std::vector<Loan> getLoans() const;
private:
    mutable std::mutex mutex_;
    std::vector<Loan> loans_;
};
}
#endif
