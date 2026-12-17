# Module 1 — Catalogue Server

**Owner:** Mubashir Ali (242740)

## Implemented components

- Catalogue records and add, update, delete, find and list operations.
- Mutex-protected book-record access.
- Thread worker implementation, including a non-default custom-stack pthread path.
- Semaphore-based update limiting.
- Fork/exec/waitpid process worker and a `SIGCHLD` completion handler.
- GUI/worker pipe helper and Catalogue FIFO publisher.
- First-fit and Best-fit memory allocation algorithms.
- C++ memory-allocation experiment writing `results/fragmentation.csv`.
- Separate Catalogue Qt window.

## Tests

The root CTest suite includes:

- `catalogue_foundation_self_test`
- `catalogue_thread_workers_test`
- `catalogue_process_worker_test`
- `catalogue_ipc_test`
- `catalogue_memory_allocator_test`

Run from the repository root:

```bash
cmake -S . -B build -DB12_BUILD_GUI=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Run the module's foundation self-test:

```bash
./build/module1-242740/catalogue_server --self-test
```

## Integration boundary

The helpers and their tests are present, but the shared Qt application's current add/update/delete actions still call `Catalogue` in-process. The live GUI-to-worker pipe path and `cat2circ`/`cat2search` FIFO request flow must still be connected and demonstrated end to end. The shared xv6 tree contains the `setpriority()` change; generate and clean-apply the required member patch before submission.
