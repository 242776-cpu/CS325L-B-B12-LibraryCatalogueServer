# B12 – Library Catalogue Server

A Linux-based Library Catalogue Server developed for the **CS325L Operating Systems** course. The project brings together three modules through a shared application interface and demonstrates core operating-system concepts, including process management, inter-process communication, signals, multithreading, synchronization, scheduling, memory allocation, and caching.

## Project Overview

The system provides a unified interface for managing library records and performing circulation and search operations.

Main features include:

- **Catalogue Management:** Add, update, delete, view, and manage book records.
- **Circulation Management:** Borrow and return books and manage loan records.
- **Search and Indexing:** Search catalogue records and maintain the search index.
- **Process Group Management:** Control worker processes and manage their execution.
- **Algorithm Comparisons:** Run and visualize memory allocation, scheduling, and cache replacement experiments.
- **xv6 Extensions:** Demonstrate additional operating-system functionality through kernel modifications.

## Project Modules

| Module | Team Member | Responsibilities |
|---|---|---|
| Module 1 – Catalogue | Mubashir Ali (242740) | Add, update, delete and manage book records |
| Module 2 – Circulation | M. Ammar Kalim (242776) | Borrow and return books, manage loan records |
| Module 3 – Search and Index | Abdullah Nasir (242779) | Search catalogue records and maintain the search index |

A shared application interface connects the modules and provides access to their functionality.

## Operating System Concepts

The project demonstrates the following concepts:

- **Process Management:** Process creation, execution, waiting, and termination using Linux system calls.
- **Inter-Process Communication:** Communication using pipes and named FIFOs.
- **Signals:** Signal handling for worker coordination and process management.
- **Multithreading:** Concurrent execution using POSIX threads.
- **Synchronization:** Mutexes and semaphores for shared-resource protection.
- **Memory Allocation:** First-Fit and Best-Fit allocation strategies.
- **CPU Scheduling:** FCFS and Priority scheduling comparisons.
- **Cache Replacement:** LRU and FIFO cache replacement comparisons.
- **Process Groups:** Worker process-group management and coordinated shutdown.

## Extra Feature – Process Group Management

The project includes a process-group management feature that provides controls for worker processes, including starting, pausing, resuming, and stopping workers. It also includes a shutdown timing experiment for process groups.

## xv6 Kernel Extensions

The xv6 component demonstrates additional kernel-level operating-system functionality, including:

- Priority-based process scheduling.
- `setpriority()` system call.
- `getzombiecount()` system call for zombie-process counting.
- `getsyscallcount()` system call for system-call counting.

## Technologies Used

- C++
- Python 3
- Qt5 with both C++ any py
- Linux system calls
- POSIX threads
- Pipes and named FIFOs
- Mutexes and semaphores
- CMake and Make
- xv6
- QEMU and RISC-V toolchain for kernel testing

## Installation and Setup

The project is designed to run on Ubuntu 24.04.

### 1. Install Dependencies

Open a terminal in the project directory and execute:

```bash
bash scripts/install_ubuntu_deps.sh
```

To install the additional dependencies for xv6 and QEMU:

```bash
bash scripts/install_ubuntu_deps.sh --xv6
```

### 2. Run the Application

Start the main integrated application:

```bash
bash run.sh
```

The application runs without requiring `sudo`.

## Available Commands

| Command | Description |
|---|---|
| `bash run.sh` | Launch the main integrated application |
| `bash run.sh --cpp` | Build and launch the C++/Qt application |
| `bash run.sh --test` | Run application and worker tests |
| `bash run.sh --graphs` | Generate experiment graphs |
| `bash run.sh --kernel` | Run the xv6/QEMU test |
| `bash run.sh --guide` | Open the project guide |
| `bash run.sh --advanced` | Open the advanced dashboard |

For virtual machines with limited memory, use:

```bash
JOBS=1 bash run.sh
```

## Project Structure

```text
CS325L-B-B12-LibraryCatalogueServer/
├── app/                  # C++/Qt application
├── common/               # Shared components
├── module1-242740/       # Catalogue module
├── module2-242776/       # Circulation module
├── module3-242779/       # Search and indexing module
├── extra-feature/        # Process-group functionality and experiments
├── lab/                  # Integrated application and runtime
├── xv6/                  # xv6 kernel source and extensions
├── patches/              # Kernel patch files
├── graphs/               # Experiment graphs and results
├── docs/                 # Project documentation
├── report/               # Final submission report
├── scripts/              # Setup, build, and execution scripts
├── run.sh                # Main application launcher
└── README.md
```

## Final Project Report

The final project report is available at:

`https://github.com/242776-cpu/CS325L-B-B12-LibraryCatalogueServer/blob/main/report/B12_Final_Submission_Report.pdf`

## Team B12

**Mubashir Ali** – 242740
**M. Ammar Kalim** – 242776
**Abdullah Nasir** – 242779

**Course:** CS325L – Operating Systems
