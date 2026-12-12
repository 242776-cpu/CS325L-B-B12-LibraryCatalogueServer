# Module 1 thread workers

- Add runs in a `std::thread`.
- Update runs in a POSIX `pthread` using a page-aligned, 1 MiB custom stack
  supplied through `pthread_attr_setstack`.
- The custom stack is freed only after `pthread_join` confirms termination.
- A POSIX unnamed semaphore limits simultaneous update critical work to the
  configured number (default: two).
- The existing Catalogue mutex remains responsible for protecting the book
  vector itself.

Build and test from the repository root:

    cmake -S . -B build
    cmake --build build -j2
    ctest --test-dir build --output-on-failure

The worker methods join before returning so callers receive a definitive
Result. Concurrent callers can still exercise the semaphore limit.
