# Module 1 process worker

This milestone demonstrates:
- `fork()` creates a child process.
- The child calls `execv()` to run the separate catalogue worker program.
- The parent uses `waitpid()` to collect the child's exit status.
- A `SIGCHLD` handler sets a `volatile sig_atomic_t` completion flag only.
  The handler does not call non-async-signal-safe functions.

Build and test from the repository root:

    cmake -S . -B build
    cmake --build build -j2
    ctest --test-dir build --output-on-failure
