# B12 • First demonstration for three students

The desktop is a small library. A librarian changes books, a student borrows or returns a copy, and the search worker finds books. The OS part is how three running programs share updates and keep one copy from being borrowed twice.

**First rule** — Describe what you can see. Predict the next change, press the green button, read the highlighted row and explain why it happened. The guided book is temporary. Start over resets the current lesson.

## 1 · Mubashir — Catalogue and memory

Open Book actions. Press Add book, try the same ID again and update the title.

- Point to the count changing from zero to one. On the duplicate attempt it stays one. After the update the ID stays B-01 and the title changes.
- Say “Our catalogue stores books in a list. It checks IDs one at a time. This is a linear search. Add appends a new book, Update replaces a matching entry, and Delete removes the entry if the copy is available.”
- A mutex is a lock for the list. The update worker uses a separately allocated 1 MiB stack. A semaphore limits admission to update work. These mechanisms do different jobs.
- Show proof reveals the C++ function and worker messages. The two named pipes cat2circ and cat2search carry changes to the other workers.

Now click Memory. The class experiment uses pretend memory blocks. It does not decide where the actual Add button stores a book.

1. Start with blocks of 10, 6 and 4 units. Request 5. First-fit uses the first large enough block, leaving 5, 6, 4. Best-fit uses the smallest suitable block, leaving 10, 1, 4.
2. Request 9. Ask “Can we use 5 plus 4?” The answer is no because one record needs one continuous block. First-fit cannot place it even with 15 units free. Best-fit still has a block of 10.
3. Request 4. The two rules placed two and three records respectively. The full experiment uses other inputs and measures fragmentation. A smaller percentage means a larger share of the remaining space is together. Compare how many requests were served as well. No rule wins every time.

## 2 · Ammar — Circulation and scheduling

Back in Book actions, finish Search and click Race Alice and Bilal. Either student can win. The important result is exactly one active loan. Try to delete the book. The program refuses. Return it with the provided button and now delete it.

- Say “Two helpers tried to take one copy. A mutex let one helper check and change the loan record before the next helper could check it. The second helper saw an existing loan.”
- Click OS checks and choose “Can we limit busy threads?” Run it. Eight helpers compete for two permits. The peak number allowed inside should be two. This is a semaphore. The mutex protects one record operation, while the semaphore limits how many helpers can enter a section of work.

Click Waiting line. This experiment models a queue. The live race winner is decided by lock acquisition, not by the scheduling simulation.

1. A arrives at 0 and runs until 4. Neither rule interrupts it.
2. At 4, B arrived first but C has the higher priority. FCFS runs B first. Priority runs C first.
3. FCFS waits are 0, 3 and 7. The mean is 3.33 time units. Priority waits are 0, 2 and 4 in execution order. The mean is 2.00. C benefits while B waits longer. A different workload can reverse the averages.

## 3 · Abdullah — Search and cache

In the book lesson, “Computer” must find the edited title. The search worker receives a catalogue update and rebuilds its index. Search checks whether a field contains the text, ignoring letter case. Normal guided search does not use the cache simulation.

Open Search cache. There are two slots. Run A, B, A, C, A.

- A and B are loaded. The next A is a hit because it is already present.
- On C, LRU removes B because A was used more recently. FIFO removes A because it arrived first.
- The final A is a hit for LRU and a miss for FIFO. LRU had 2 hits out of 5 (40%). FIFO had 1 out of 5 (20%). More hits mean fewer repeated lookups.
- Run full experiment compares eight capacities with the same 16 searches for each policy. Different inputs explain why the percentages differ from the five-click example.

## Group demonstration

- Use OS checks to run a test, then Show proof to see the underlying messages. A rejected action passes whenever rejection was the prediction.
- Choose “Can we pause a module?” and run the check. Then press Time group shutdown. It measures how long separate groups of 1, 2, 4, 8 and 16 workers take to stop and be collected. Milliseconds vary between runs.
- Open full lab starts a fresh window with sample books. Open Processes & IPC. Pause Circulation, select an available book in Library and try Borrow. Resume Circulation and try again. Show the changed status and the circ2cat acknowledgement count. A PID identifies a process. A PGID identifies the group receiving a signal.
- Try Exact ID lookup in Search with OS-001 to see search2cat. A named FIFO carries data. A signal is a short notification. A thread is a helper inside a process.

## xv6 is a separate test

The Linux exercises do not verify the kernel. Open full lab → xv6 kernel → Build & test xv6 after following README.md for the toolchain. Check the actual console before claiming a pass.

| Program | What to explain | What to look for |
|---|---|---|
| prtest | Higher priorities run first on one virtual CPU | Priority 9 before 1, invalid values refused |
| zcount | A finished child remains a zombie until its parent collects the result | Count increases by one, then returns to baseline after wait |
| scount | Each process has its own count of system calls | Two count calls differ by one, child starts independently |

Only describe results you observed. Review the source and follow your instructor's rules for AI-assisted work.
