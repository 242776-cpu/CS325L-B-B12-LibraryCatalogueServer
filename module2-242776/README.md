# Module 2 — Circulation

**Owner:** M. Ammar Kalim (242776)

Owns borrow/return transactions and loan status. Planned OS requirements: fork/exec/waitpid borrow worker, GUI pipes, `circ2cat` FIFO, SIGUSR1 loan re-check after book deletion, borrow/return threads (return thread detached), loan-record mutex, borrow semaphore, FCFS vs Priority scheduling experiment, GUI integration, and xv6 `getzombiecount()` work.

Current state: only the independent executable scaffold and self-test exist. The requirements above are not yet implemented.
