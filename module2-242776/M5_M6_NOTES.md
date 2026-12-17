# Circulation M5 + M6

## M5 synchronization
- `LoanManager` protects loan records with a mutex.
- `BorrowLimiter` uses an unnamed POSIX semaphore to cap the number of concurrent borrow operations. Call `acquire()` before entering a limited borrow section and `release()` afterward (prefer an RAII guard in production).

## M6 scheduling comparison
- FCFS: among arrived requests, the earliest arrival is selected (ID breaks ties).
- Priority: among arrived requests, the largest priority number is selected (arrival then ID break ties). This is non-preemptive priority scheduling.
- Waiting time = service start time - arrival time.
- The experiment varies request count and writes CSV data for plotting.
