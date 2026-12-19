# Runtime status and verification boundaries

The 16 CTest cases cover module foundations, thread/process/IPC helper tests, circulation signal/synchronization/scheduler tests, search index/concurrency/cache/coordinator tests, and the process-group controller's start/pause/stop-after-pause/restart path.

These tests do not prove that the complete Qt application launches independent workers for all three modules or that every required FIFO sends and receives live application requests. The current Qt workflow still uses in-process Catalogue, LoanManager and SearchCoordinator objects for its user actions. Treat full four-FIFO request/reply integration and per-module process-group supervision as open work until they are implemented and demonstrated.

Qt5 was not available in the development container used to prepare this package. Therefore the headless C++ targets and all 16 CTest cases were compiled and run here, while the Qt GUI source change still needs a normal Ubuntu Qt5 build and visual check using `./scripts/build_and_test.sh`.
