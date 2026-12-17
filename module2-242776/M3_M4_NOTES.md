# Circulation M3 + M4

- `BookDeletionSignal` installs a SIGUSR1 handler that only sets a `sig_atomic_t` flag. The normal application thread consumes the notice and can re-check active loans; complex work is deliberately not performed inside the signal handler.
- `CirculationThreads::borrowAsync` runs borrow logic on a joinable `std::thread`.
- `returnDetached` starts a POSIX detached thread. Its completion callback is called from that detached thread; keep callback work thread-safe and ensure the `LoanManager` outlives the task.
