# B12 · Library Catalogue Server
Operating Systems Lab • CS325L • Section B • Ubuntu

## Start here
Extract the entire ZIP into a writable folder. In the extracted B12 folder, right-click empty space, choose Open in Terminal and run these commands. Only the dependency installer uses sudo.

```bash
bash scripts/install_ubuntu_deps.sh
bash run.sh
```

The first launch builds C++17 workers and experiments. Give it time on a small VM. Launch again with just `bash run.sh`. Use `JOBS=1 bash run.sh` if compilation runs out of memory. Use the system Python installed by Ubuntu. No pip or virtual environment is required. The dashboard needs a Linux desktop. For a terminal-only check, run `bash run.sh --test` with PyQt5 installed.

## Guided edition

Begin with **Book actions**. Press the green button and read the Before and After rows. The next button changes automatically. Select **Word guide** for simple definitions. See [TEAM-DEMO.md](TEAM-DEMO.md) for the three-member presentation.

![Beginner start screen](docs/guide/start.png)

**Memory**, **Waiting line** and **Search cache** reveal small C++ examples one step at a time. The examples come from lab/trace.cpp using the project’s actual allocation, scheduling and cache routines. After the final step choose Run full experiment to generate the larger CSV. OS checks offers eleven failure and success scenarios. Its pause check also provides the shutdown-time experiment.

![Two allocation decisions](docs/guide/memory.png)

Use **Open full lab** for a separate manual session with free-form library operations, graphs, the event log and xv6. You can launch it directly with `bash run.sh --advanced`. The guided book stays in the first window. Both sessions are temporary.

## Full lab demonstration

1. Open **Tests & conflicts** and press **Run all tests**. Wait for 11 rows. Click any row and use **Run selected** to repeat it. Each scenario creates its own workers and temporary FIFOs, leaving your open library unchanged. Drag the divider above the log to show more rows.
2. In **Library**, select OS-001. Click **Race two borrowers**. Alice and Bilal contend for one book. The winner fills the borrower field. Try Delete while the loan is active, then Return with the winning name. Try Return again. The second return must be rejected.
3. Select a book, change its title, then Update. Open **Search** and try the new title. For an exact lookup enter OS-001 and press **Exact ID lookup**. Press **Send SIGALRM** to rebuild the index. In Library, add a temporary book and delete it. See SIGUSR1 and the loan check in the log.
4. Open **Processes & IPC**. Check the four acknowledgement counts after borrowing and looking up a book. Use **Inspect Linux /proc** to print actual PGIDs, thread counts and pipe descriptors. Pause Circulation, try Borrow and see the refusal. Resume it. Kill Catalogue and press Start. The session snapshot should restore the books. Run **Test 8 threads** to measure the two-permit borrow limiter.
5. In **Algorithms**, click **Run all four**. Switch the dropdown between plots. **Run selected** repeats one measurement. **Save results** exports measured rows, scenario outcomes and any xv6 output. **Save log** exports the recent OS event trace. Nothing is uploaded.
6. For the optional kernel environment below, use **xv6 kernel → Build & test xv6**. This step is separate from the 11 Linux scenarios.

![Process panel](docs/screenshots/Processes.png)
![Cache experiment](docs/screenshots/Algorithms.png)

## Kernel demonstration

On Ubuntu 24.04 or a compatible lab image, use `bash scripts/install_ubuntu_deps.sh --xv6` once. QEMU 7.2 or newer and a RISC-V GCC toolchain are required. Check with `qemu-system-riscv64 --version`. The kernel tab builds the bundled xv6 source, boots QEMU with a single CPU and runs prtest, zcount and scount through the serial console. Missing tools or build errors produce an incomplete result. Use `bash run.sh --kernel` for the same check in a terminal.

Manual alternative:

```bash
cd xv6
make clean
make CPUS=1 qemu
```

At the xv6 prompt type `prtest`, then `zcount`, then `scount`. Exit QEMU using Ctrl+A followed by X. Use one CPU for deterministic priority ordering. The source already includes all patches. Do not reapply them.

## Implementation and limits

- Qt 5 desktop UI via PyQt5. The three long-lived C++ workers run the original catalogue, loan, thread, index and synchronization classes. The same executable is launched separately for each role. Each live group has one process plus its threads. The scaling experiment uses separate groups of 1, 2, 4, 8 and 16 processes.
- Each session starts with four samples. Up to 100 books, printable nonempty fields up to 180 UTF-8 bytes, case-sensitive book IDs. Borrower matching on return is case-insensitive. Closing the desktop clears the in-memory session. Restarting one worker while the desktop stays open restores acknowledged records. Writes require all three workers to be running.
- Some earlier Qt sources and standalone worker programs remain as coursework examples and unit-test fixtures. Use the top-level launcher for the integrated version. Historical design notes under docs/history describe the original revision. See docs/architecture.md and docs/verification.md for the current design and verification limits.
- Based on 242776-cpu/CS325L-B-B12-LibraryCatalogueServer, commit 8f8e9c744cfa8bfd67a216260848a86fad56a0e4. This update was AI-assisted. Review the changes, follow your instructor's disclosure rules and demonstrate each member's actual contribution.
