# B12 · Live demonstration

Launch with `bash run.sh`. Scroll below each operation to see the graph. The bottom event log can be resized by dragging its divider.

## Mubashir · Catalogue

Choose Best-fit. Enter A1, Memory, Test and press Add. Read both block offsets. Switch to First-fit. The same ID should appear once. The table switches to the alternative placement history. Compare fragmentation at the same record count. Equal values are possible.

For a conflict, enter A1 in both rows under Two concurrent writes. Give each a different title and a nonempty author. Press Update both. The first reservation wins and the second reports a conflict. Search for the winning title. Two different new IDs can also be added together with Add both.

![Catalogue](docs/live/Catalogue.png)

## Ammar · Borrow

Select an available book. Set three requests and enter Sara, Umar and Zain. Keep priorities 2, 9, 4 and service units 4, 1, 2. Run FCFS. Sara receives the only copy. Return it. Run Priority. Umar receives it. The two orders underneath predict the outcome without issuing a second loan. Mean waits for all three are 3 and 1.33 model units respectively.

Return the book. Choose Mutex race. Run again. Check one winner, two rejected names and three Linux thread IDs in lock order. The winner may vary. Try deleting before and after returning.

![Borrow](docs/live/Borrow.png)

## Abdullah · Search

Clear cache and set two slots. Select Any. Search for Systems, Networks, Systems, Weiss, Systems. At two slots LRU has two hits out of five and FIFO has one. Switch policies to inspect the same history. Edit a title in Catalogue and verify a fresh search. Use Exact ID lookup with OS-001 for the search2cat FIFO.

![Search](docs/live/Search.png)

## Group · Processes, tests and kernel

Inspect Linux, pause Circulation, try borrowing, then resume. Test ten threads with one permit. Compare with three permits. Stop all groups and restart stopped workers. Measure group shutdown on separate test groups. Run all tests in Tests & conflicts. Use Save results before closing.

In xv6 kernel, choose Build & test xv6. Check prtest for priority order on one CPU, zcount for the increase and decrease around wait, and scount for independent process counters. Ubuntu library operations do not run in xv6. An incomplete build is not a pass.
