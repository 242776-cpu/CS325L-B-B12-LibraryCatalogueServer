# Guided entry point

lab/guide.py starts the practice window. lab/lessons.py drives one real Session for the book lesson and checks state after each operation. lab/trace.cpp uses the C++ algorithms on fixed examples. The UI reveals the captured steps one at a time. The larger experiments use lab/experiments.py. Each OS check starts isolated workers. Open full lab launches the following manual dashboard separately.

# From a GUI click to an operating system event

The dashboard in lab/dashboard.py owns one Session from lab/runtime.py. On Linux, subprocess.Popen with separate stdin/stdout pipes, a working directory and start_new_session creates a new session leader and executes the C++ lab/worker.cpp binary for each role. PID equals PGID. A SIGCHLD handler records child notifications. poll and wait reap in normal control flow. The PGID buttons use SIGSTOP, SIGCONT, SIGTERM or SIGKILL. A paused process is continued before normal shutdown. The benchmark in app/ProcessGroupController.cpp explicitly uses fork, setpgid and waitpid for multiple children.

| Requirement | How to observe it |
|---|---|
| M1 processes | Start each role, inspect /proc and run Kill & reap. The compiled fork/exec helper tests also remain under each module. |
| M2 IPC | Each GUI request and reply travels through an anonymous pipe. Module-to-module records use the four named FIFOs below. |
| M3 signals | Delete sends SIGUSR1 to Circulation. Search can send SIGALRM. SIGCHLD notices and child exit codes appear on stop. SIGINT cleanup has an isolated test. |
| M4 threads | Add uses a thread, update uses a custom 1 MiB pthread stack. Borrow runs on a worker thread. Return and index build run detached with completion coordination. Search uses std::async. |
| M5 synchronization | Catalogue and LoanManager lock records. SearchIndex uses a shared mutex. Update, borrow and search are bounded by semaphores. Race uses a start gate and competing borrowers. The load test directly measures the borrow semaphore. |
| M6 experiments | MemoryAllocator compares first-fit and best-fit on 20–200 records. Scheduler compares FCFS and non-preemptive priority on 5–50 requests. SearchCache uses an identical 16-query trace for capacities 1–8. Each run starts cold. |
| M7 GUI | Library handles catalogue and circulation. Search handles index queries. The other tabs provide instrumented demonstrations and tests. |

## Live IPC

The supervisor creates four mode-0600 FIFOs in a private temporary directory. A single outstanding record per channel and synchronous acknowledgements avoid interleaving. Frames are tab-separated UTF-8 lines, under Linux PIPE_BUF for FIFO writes. The GUI command pipe tells the receiver when to drain the record. Workers return the result over their reply pipe.

| Channel | Payload | Demonstration |
|---|---|---|
| cat2circ | BOOK with metadata and availability, or DEL | Add, edit, delete or change loan |
| cat2search | BOOK or DEL | Same actions, followed by detached reindex |
| circ2cat | LOAN with ID and availability | Borrow, race or return |
| search2cat | LOOK with book ID | Exact ID lookup |

The desktop keeps a mirror of acknowledged books and loans. A FIFO error restarts the workers from this snapshot. The disconnect test drops a reader before open, verifies rollback, retries, and drops another reader after open to check EPIPE. The dedicated workers ignore SIGPIPE and check write results. Legacy publishers use a thread-local signal mask. The UI serializes transactions. Genuine concurrent contenders run inside the Circulation process. OS messages are bounded, and ordinary reply reads have a two-second deadline.

## Outputs

Run bash run.sh --graphs to regenerate CSV and SVG files. The desktop measures selected experiments directly. Running all four also regenerates graphs under graphs/. Per-run timings vary with the host scheduler. The cache graph uses percent while the CSV stores fractions. No algorithm is assumed to win every workload.
