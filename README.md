# B12 · Library Catalogue Server

A single Qt desktop runs three Linux workers. The default edition keeps algorithm comparisons beside each library action. See [the live demo](TEAM-DEMO.md).

## Ubuntu setup

Extract the complete archive to a writable directory. Open a terminal inside B12 on Ubuntu 24.04. Use the system Python. The installer uses apt and needs internet access and sudo. The application itself runs without sudo.

```bash
bash scripts/install_ubuntu_deps.sh --xv6
bash run.sh
```

Omit the installer flag if you only need Linux. On low-memory VMs use `JOBS=1 bash run.sh`. Use `bash run.sh --test` for offscreen GUI and worker tests. Use `bash run.sh --cpp` for the C++ / Qt 5 edition (the same three modules linked in-process, with the process-group feature and clean SIGINT/SIGTERM shutdown). Use `bash run.sh --kernel` for the separate single-CPU QEMU boot. The kernel command requires QEMU 7.2+ and RISC-V GCC. Inspect the serial output before reporting a kernel pass.

## Session and design

- Start with four books. IDs are case-sensitive. Fields are printable and limited to 180 UTF-8 bytes. Limit 100 books, one copy per ID. The app holds books and loans in memory. Restarting a worker restores acknowledged state. Closing the window clears the session. Export logs or results before closing.
- lab/live.py owns the integrated UI. lab/runtime.py supervises the three instances of the C++ executable built from lab/worker.cpp. Anonymous pipes carry commands and four named FIFOs carry worker updates. The live code reuses the catalogue, circulation and search classes in the three module directories.
- lab/policies.py implements application-level policies. The view reads the selected packed byte pool. Both pools receive each successful record mutation once, starting with identical blocks of 512, 96, 160, 64, 128 and 256 bytes. When no hole fits, a pool grows by a 1024-byte block. Freed adjacent space coalesces inside its block. Fragmentation is 100 × (1 − largest hole / total free bytes). The plot keeps the current growth path and replaces the point at a repeated count. The C++ server maintains its own authoritative vector. These policies do not control Linux physical memory.
- Borrow dispatch controls real request order. A batch is ready together. FCFS uses row order. Priority uses descending rank, breaking ties by row. Wait estimates sum prior service units, including rejected attempts. Each plotted point uses the first N rows. Only the selected order issues requests. The mutex race runs separately with a shared start gate, two live semaphore permits and acquisition tracing at the loan mutex.
- Search has two warm caches at every capacity from 1 to 8, all observing the same query stream. The selected cache serves hits. Misses call the C++ search worker. Keys include the field and trimmed query with exact casing. Cached IDs use current loan status. Catalogue writes and explicit refresh clear the cache. Direct FIFO lookups bypass it.
- Each worker has its own process group. Stop all sends a stop to each group and collects its worker. The timing experiment measures fresh multi-worker groups separately. Test limits uses a separate configurable semaphore.
- Requirement map: M1 fork/exec/waitpid, M2 pipe + FIFO, M3 SIGCHLD / SIGUSR1 / SIGALRM, M4 pthread attributes (stack size in Module 1, detach state in Modules 2 and 3), M5 semaphore + mutex per module, M6 First/Best-fit, FCFS/Priority, LRU/FIFO. `ctest` runs 17 C++ tests.
- Tests & conflicts exports scenario results and plot data. The saved Linux run in docs/live/verification.txt came from Debian 13 with Qt offscreen. QEMU and RISC-V GCC were unavailable there. No kernel pass is claimed.
- The previous walkthrough and dashboard are available via `bash run.sh --guide` and `bash run.sh --advanced`. LEGACY.md, LEGACY-DEMO.md, older screenshots, standalone CMake examples and historical reports describe earlier versions. Use run.sh for this edition.

Based on the B12 coursework snapshot with the matching team demo. This revision was AI-assisted. Review implementation, course requirements, attribution and disclosure before submitting. Retain upstream licenses.
