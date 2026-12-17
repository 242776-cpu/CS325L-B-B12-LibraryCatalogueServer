#ifndef MODULE3_INDEX_REFRESH_SIGNAL_H
#define MODULE3_INDEX_REFRESH_SIGNAL_H

#include <csignal>
#include <chrono>

namespace library::search {

// The SIGALRM handler only sets a sig_atomic_t flag. Actual index work must
// be performed later by normal application code, never inside the handler.
class IndexRefreshSignal {
public:
    static bool install();
    static bool arm(unsigned int seconds);
    static bool consumeRequest();
    static void cancel();
private:
    static void handleAlarm(int signalNumber);
};

} // namespace library::search

#endif
