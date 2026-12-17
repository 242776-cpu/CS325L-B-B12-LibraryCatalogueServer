# Module 1 — M6 Algorithms and M7 GUI

## M6: First-fit and Best-fit

Both algorithms receive the same initial free-memory holes and the same allocation requests.

- First-fit scans from the beginning and uses the first hole large enough.
- Best-fit scans all holes and uses the smallest hole that can satisfy the request.
- The chosen hole is split; the unused remainder stays available.

External fragmentation is measured as:

`1 - (largest free block / total free memory)`

The value is between 0 and 1. A value near 0 means most free memory is in one large contiguous block. This is an external-fragmentation measure, not internal fragmentation.

Run the experiment from the repository root after building:

`./build/module1-242740/catalogue_memory_experiment`

It writes `module1-242740/results/fragmentation.csv`. The CSV contains record counts, fragmentation values, and successful allocation counts for both policies.

## M7: Catalogue GUI

The Qt Widgets window provides fields for Book ID, title, and author, plus Add, Update Selected, and Delete Selected actions. Selecting a row loads it into the fields. It uses the same thread-safe `Catalogue` class as the command-line implementation.

The GUI starts with an empty in-memory catalogue; persistence and cross-module FIFO integration are separate project tasks.
