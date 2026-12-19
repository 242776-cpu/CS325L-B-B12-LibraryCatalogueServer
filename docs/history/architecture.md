# System architecture and current integration boundary

## Intended project architecture

The project specification describes one shared Qt window with three module-owned worker subsystems. Each GUI-to-worker path uses an anonymous pipe, and the module-to-module data paths use four named FIFOs:

| Source | Destination | FIFO | Intended information |
|---|---|---|---|
| Catalogue | Circulation | `cat2circ` | Book records and availability |
| Circulation | Catalogue | `circ2cat` | Borrow/return status |
| Catalogue | Search & Index | `cat2search` | New or updated book records |
| Search & Index | Catalogue | `search2cat` | Book-ID lookup requests |

Each member owns the process/thread/signal/synchronization/algorithm implementation within their module directory.

## Current Qt application wiring

The current Qt workflow uses `Catalogue` and `LoanManager` objects directly and routes search through `SearchCoordinator`. The module source trees separately contain process workers, pipe/FIFO helpers, signals, threads, synchronization primitives and tests. This gives a working local GUI path and independently testable OS components, but it is not yet the complete worker-process/FIFO integration described above.

## Process-group feature

The shared `ProcessGroupController` creates child processes and places them in a POSIX process group. The controls demonstrate `setpgid`, `SIGSTOP`, `SIGCONT`, `SIGTERM` and `waitpid`. Stop explicitly resumes the group before sending termination, so stopping a paused group does not leave children stopped. The current controller represents one demonstration group; per-module process-group ownership/control remains to be integrated.
