# System Architecture

The Qt Widgets application is the shared user interface. It presents Catalogue, Circulation, Search & Index and Module Control Panel tabs. The three module executables remain independent and own their respective domain logic.

The Catalogue Server is the authoritative owner of book records and availability. Circulation owns loan records but must consult/update catalogue availability through the agreed IPC interface. Search owns its derived index/cache and receives catalogue changes so it can refresh its searchable view.

GUI-to-worker communication uses anonymous pipes as required by the proposal. Module-to-module messages use the four named FIFOs listed in `ipc-protocol.md`. Worker lifecycle must be supervised so child processes are reaped and shutdown is deterministic. The extra feature will manage each module's process group using process-group operations.

The `xv6/` directory is intentionally not populated with an unverified source tree. Use the exact source/version required by the instructor.
