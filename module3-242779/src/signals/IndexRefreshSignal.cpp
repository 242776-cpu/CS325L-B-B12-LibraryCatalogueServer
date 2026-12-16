#include "signals/IndexRefreshSignal.h"

#include <unistd.h>

namespace library::search {
namespace { volatile std::sig_atomic_t refreshRequested = 0; }

void IndexRefreshSignal::handleAlarm(int signalNumber)
{
    if (signalNumber == SIGALRM) refreshRequested = 1;
}

bool IndexRefreshSignal::install()
{
    struct sigaction action {};
    action.sa_handler = &IndexRefreshSignal::handleAlarm;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    return sigaction(SIGALRM, &action, nullptr) == 0;
}

bool IndexRefreshSignal::arm(unsigned int seconds)
{
    if (seconds == 0) return false;
    alarm(seconds);
    return true;
}

bool IndexRefreshSignal::consumeRequest()
{
    sigset_t set, oldSet;
    sigemptyset(&set);
    sigaddset(&set, SIGALRM);
    sigprocmask(SIG_BLOCK, &set, &oldSet);
    const bool requested = refreshRequested != 0;
    refreshRequested = 0;
    sigprocmask(SIG_SETMASK, &oldSet, nullptr);
    return requested;
}

void IndexRefreshSignal::cancel() { alarm(0); }

} // namespace library::search
