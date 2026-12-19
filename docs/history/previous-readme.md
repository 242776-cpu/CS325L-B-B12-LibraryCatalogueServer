# B12 — Library Catalogue Server

- **Course:** CS-325L Operating Systems Lab
- **Section:** BSCSev-V-B
- **Environment:** Ubuntu 22.04 LTS
- **Implementation:** C++17, Qt 5 Widgets, POSIX/Linux APIs, CMake
- **xv6:** MIT xv6-RISC-V

## Team and module ownership

| Member | Registration | Module |
|---|---:|---|
| Mubashir Ali | 242740 | Module 1 — Catalogue Server |
| M. Ammar Kalim | 242776 | Module 2 — Circulation |
| Abdullah Nasir | 242779 | Module 3 — Search & Index |

## Application overview

The Qt application has four work areas:

1. **Catalogue:** add, update, list and delete book records.
2. **Circulation:** borrow and return books and review loan status.
3. **Search & Index:** search by book ID, title or author using the Search module's index/coordinator.
4. **Process Groups:** start, pause, resume and stop a Linux process group and run its shutdown-time experiment.

The desktop interface includes a project masthead, live summary cards, tab navigation, consistent form controls and readable data tables. The Catalogue tab also has an optional demo-data loader (including one clearly labelled demo loan) to exercise the borrow/return workflow.

## Install dependencies on Ubuntu

From the repository root:

```bash
./scripts/install_ubuntu_deps.sh
```

The script installs the C++ compiler, CMake, Git and Qt 5 development packages. The xv6 part additionally needs a RISC-V cross-toolchain and QEMU. The included xv6 Makefile checks for QEMU 7.2 or newer; Ubuntu 22.04's packaged version may be older. Check the version before the xv6 demonstration.

## Build and test the desktop project

```bash
./scripts/build_and_test.sh
```

This configures CMake with the GUI enabled, builds the application and module/test targets, then runs the CTest suite. The expected test count in this package is 17.

Launch the GUI:

```bash
./scripts/run_app.sh
```

Or use the Makefile:

```bash
make test
make run
```

## Run without Qt (headless test mode)

This is useful on machines where Qt 5 is not installed. It builds and tests the C++ modules, process-group controller and experiment utilities, but it does **not** build or launch the desktop UI.

```bash
./scripts/test_headless.sh
```

## Re-run all experiments and regenerate the graphs

```bash
./scripts/generate_graphs.sh
```

The target runs the C++ experiment programs and reads their generated CSV output to create four SVG charts:

- `graphs/catalogue/first_fit_vs_best_fit.svg`
- `graphs/circulation/fcfs_vs_priority.svg`
- `graphs/search/lru_vs_fifo.svg`
- `graphs/extra-feature/process_group_shutdown.svg`

The source data is retained in the relevant module `results/` directory or `graphs/`/`extra-feature/` directory. The graph generator does not fabricate measurements; it reads the CSV files written by the experiment executables.

## xv6 build and run

The xv6 source is under `xv6/`. Once the RISC-V toolchain and a compatible QEMU are installed:

```bash
cd xv6
make clean
make qemu
```

At the xv6 shell, run the test programs prepared for the three calls:

```text
scount
zcount
prtest
```

The syscall patch files must be generated and checked against a clean xv6 baseline before final submission; see `docs/xv6-patches.md`.

## Important implementation and verification notes

This repository preserves three substantial module implementations and their unit/integration-style tests. The process helpers, pipes, named-FIFO publishers, signal handlers, thread/synchronization components and algorithms are present in the module source trees.

**Do not confuse component tests with full end-to-end integration.** In the current Qt desktop workflow, Catalogue and Circulation operations are performed through in-process C++ objects, and Search is connected through the in-process `SearchCoordinator`. The four named FIFO paths in the project specification are not yet demonstrated as a complete, live request/reply path between separately running module processes. The GUI's process-group panel currently controls a dedicated demonstration worker group, not one independently supervised group for each actual module. These are remaining requirements to close and verify before representing the package as submission-complete.

The application currently keeps its sample catalogue and loan state in memory for the running session; it does not provide database/file persistence.

## Repository layout

```text
app/                       Shared Qt desktop application
module1-242740/             Catalogue Server
module2-242776/             Circulation
module3-242779/             Search & Index
extra-feature/              Process groups, tests and C++ graph generator
xv6/                         MIT xv6-RISC-V source and syscall work
graphs/                      CSV experiment data and SVG charts
patches/                     xv6 patch submission directory
scripts/                     Ubuntu build, test, run and graph scripts
docs/                        Architecture and submission notes
report/                      Final report output directory
```

## Git contribution and submission integrity

Keep each module's changes committed by its actual owner, with the correct Git identity. Do not fabricate commit dates/authors, rewrite pushed history, force-push, or squash the existing shared history. The instructor's project instructions require a final tag, matching repository ZIP (including `.git`), commit hash and PDF report; create these only after the integrated build and demo checks have passed.
