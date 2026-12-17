# Module 3 — Search & Index

**Owner:** Abdullah Nasir (242779)

## Implemented components

- Search indexing and query handling.
- Concurrent search service and semaphore-based concurrency gate.
- Detached index builder.
- `SIGALRM` index-refresh signal handler.
- Fork/exec/waitpid search worker.
- GUI/worker pipe helper.
- NDJSON message framing and Catalogue lookup FIFO publisher.
- LRU and FIFO search-cache policies.
- `SearchCoordinator`, which rebuilds the derived index from Catalogue and caches query results.
- Qt integration through the in-process `SearchCoordinator`.
- C++ cache experiment writing `results/lru_vs_fifo.csv`.

## Tests

The root CTest suite includes:

- `search_foundation_self_test`
- `search_index_test`
- `search_concurrency_test`
- `search_ipc_process_test`
- `search_cache_test`
- `search_coordinator_test`

Run from the repository root:

```bash
cmake -S . -B build -DB12_BUILD_GUI=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Integration boundary

The shared Qt GUI uses `SearchCoordinator` in-process. Live `cat2search` consumption, Catalogue-side `search2cat` replies, and the independent search process/pipe path are not yet connected as a complete runtime request/reply workflow. The shared xv6 tree contains the `getsyscallcount()` change; generate and clean-apply the required member patch before submission.
