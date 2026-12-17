# Module 1 — Catalogue Server

Owner: Mubashir Ali (242740)

## Implemented

- Book data structure: ID, title, author and availability.
- Add books with duplicate-ID validation.
- Update existing books.
- Delete books by ID.
- Find books by ID.
- List all books.
- Mutex protection for shared book records.
- Catalogue operation self-test.

## Pending

- Add and update worker threads.
- Custom-stack update thread.
- Update semaphore.
- fork(), exec(), waitpid() worker process.
- SIGCHLD handling.
- GUI-to-worker pipes.
- cat2circ and cat2search FIFOs.
- First-fit vs Best-fit memory experiment.
- Catalogue GUI integration.
- xv6 setpriority() and priority scheduler.

## Build and test

Run from the repository root:

    cmake -S . -B build
    cmake --build build -j2
    ctest --test-dir build --output-on-failure

Run Catalogue self-test:

    ./build/module1-242740/catalogue_server --self-test
