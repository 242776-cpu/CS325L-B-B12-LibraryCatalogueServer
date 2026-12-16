# Library Catalogue Server — OS Lab Project B12

**Course:** OS Lab (BSCSev-V-B)
**Project:** B12 — Library Catalogue Server
**Platform:** Ubuntu 22.04 LTS
**Implementation baseline:** C++17, Qt 5 Widgets, POSIX/Linux APIs, CMake

## Project status

This repository currently contains **Milestone 0: the buildable application shell and module interface scaffolds**. The four Qt tabs and three independent module executables are present. The module operations, IPC, synchronization, experiments, process-group controls and xv6 system calls are **not yet complete**. They must be implemented and tested before submission; do not present this foundation as a completed project.

## Ownership map

| Folder | Owner | Registration | Responsibility |
|---|---|---:|---|
| `module1-242740/` | Mubashir Ali | 242740 | Catalogue Server |
| `module2-242776/` | M. Ammar Kalim | 242776 | Circulation |
| `module3-242779/` | Abdullah Nasir | 242779 | Search & Index |
| `app/` | Shared | Group | Qt main window and tab integration |
| `extra-feature/` | Shared, with assigned sub-parts | Group | Module Control Panel / process groups |
| `xv6/` | Shared source; individual authored changes | Group | Required custom system calls and kernel changes |

## Dependencies

On Ubuntu 22.04, install the following packages:

```bash
sudo apt update
sudo apt install build-essential cmake git pkg-config qtbase5-dev qt5-qmake qtbase5-dev-tools
```

QEMU and the xv6 compiler toolchain will be installed after confirming the exact xv6 source/version supplied or required by the instructor.

## Build

From the repository root:

```bash
make build
```

This configures the CMake project and builds the Qt application plus all three module executables.

## Run the application shell

```bash
make run
```

The application currently displays the four required sections: Catalogue, Circulation, Search & Index, and Module Control Panel. Controls are intentionally disabled until the respective backend and process supervision are implemented.

## Run the foundation checks

```bash
make test
```

The initial tests only verify that each module executable can be built and launched in self-test mode. They do **not** prove that M1–M7 or the xv6 requirements are complete.

## Merge contract

Before changing interfaces, update `docs/ipc-protocol.md` and coordinate with all module owners. Each module must remain independently buildable. The shared application must communicate with workers through the agreed protocol rather than reaching into another member's source folder.

## xv6 source

The `xv6/` folder contains an instruction file only. Place the instructor-approved xv6 source tree here after confirming the version. Do not substitute an arbitrary xv6 variant.

## Submission reminder

Follow the instructor's exact requirements for real Git authorship, member-specific commits, xv6 patches, clean boot verification, final tag, ZIP (including `.git`) and report. Do not fabricate commit authorship or dates..

