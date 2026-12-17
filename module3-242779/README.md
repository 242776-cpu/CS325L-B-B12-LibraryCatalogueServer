# Abdullah A5 — Catalogue/Search GUI Integration

Includes A1–A4 plus `SearchCoordinator`, which refreshes the derived index from Catalogue, uses the async search service and an LRU query-result cache, and can publish a missing-ID lookup request. Updates the main Qt application to use this coordinator.

Live `cat2search` consumption, Catalogue-side `search2cat` replies, process-group controls and xv6 `getsyscallcount()` remain separate outstanding work. The instructor-approved xv6 source tree is absent from the uploaded project, so the kernel syscall is not fabricated here.

**Apply after A4.**
