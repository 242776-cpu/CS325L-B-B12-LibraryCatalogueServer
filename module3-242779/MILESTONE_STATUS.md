# Module 3 milestone status — Abdullah Nasir (242779)

## Delivered in A1–A5 source packs

- A1: thread-safe searchable index, CRUD synchronization, field-specific case-insensitive search, tests.
- A2: POSIX semaphore limiter, async search service, shared-lifetime detached index rebuild, signal-safe SIGALRM flag, tests.
- A3: fork/exec/waitpid worker, bidirectional anonymous-pipe helper, NDJSON framing, nonblocking `search2cat` publisher, tests.
- A4: bounded thread-safe LRU/FIFO cache, tests, deterministic CSV experiment.
- A5: Catalogue-facing SearchCoordinator and main Qt Search tab integration.

## Verification

The isolated Module 3 CMake harness passed all tests cumulatively at each stage: A1 2/2, A2 3/3, A3 4/4, A4 5/5, A5 6/6. The complete Qt application target has not been built in this packaging environment because Qt5 development packages are unavailable here; verify the full project on the Ubuntu VM.

## Still outstanding

- Live `cat2search` event receiver and Catalogue-side `search2cat` reply handler; event schema must be agreed with Module 1.
- Signal flag consumption connected to a real refresh event loop.
- Instructor-approved xv6 `getsyscallcount()` implementation; source tree has not been supplied.
- Group-level Module Control Panel and process-group management.
