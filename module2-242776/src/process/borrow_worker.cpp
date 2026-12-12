#include <iostream>
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: borrow_worker BOOK_ID BORROWER_ID\n";
        return 2;
    }
    std::cout << "Borrow worker processed book " << argv[1]
              << " for borrower " << argv[2] << '\n';
    return 0;
}
