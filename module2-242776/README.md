# Module 2 — Circulation

**Owner:** M. Ammar Kalim (242776)

## Implemented components

- `LoanManager` borrow/return operations and mutex-protected loan records.
- Circulation thread workers, including a detached return-operation thread.
- Unnamed semaphore-based borrow limiting.
- Fork/exec/waitpid borrow worker.
- `SIGUSR1` book-deletion signal handling.
- GUI/worker pipe helper and Circulation FIFO publisher.
- FCFS and Priority scheduling algorithms.
- C++ scheduling experiment writing `graphs/circulation/fcfs_priority_waiting_time.csv`.

## Tests

The root CTest suite includes:

- `circulation_foundation_self_test`
- `circulation_process_ipc_test`
- `circulation_signal_threads_test`
- `circulation_sync_scheduler_test`

Run from the repository root:

```bash
cmake -S . -B build -DB12_BUILD_GUI=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Integration boundary

The shared Qt application's current Borrow and Return actions call `LoanManager` in-process. The independent worker, signal, pipe and FIFO components are tested separately; the full GUI-to-worker flow and live `circ2cat`/`cat2circ` communication still need end-to-end integration and demonstration. The shared xv6 tree contains the `getzombiecount()` change; generate and clean-apply the required member patch before submission.
