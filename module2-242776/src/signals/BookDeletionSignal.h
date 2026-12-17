#ifndef MODULE2_BOOK_DELETION_SIGNAL_H
#define MODULE2_BOOK_DELETION_SIGNAL_H
#include <csignal>
namespace library::circulation {
class BookDeletionSignal {
public:
    static bool install();
    static void restore();
    static bool consumeDeletionNotice();
private:
    static void handler(int signalNumber);
    static volatile sig_atomic_t deletionPending_;
    static struct sigaction previous_;
    static bool installed_;
};
}
#endif
