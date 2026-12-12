# Circulation M1 + M2

- `BorrowProcessWorker` uses `fork`, `execl`, and `waitpid` to launch/reap the borrow worker.
- `GuiWorkerPipe` demonstrates a bidirectional request/reply exchange between a GUI-side parent and worker child using two anonymous pipes.
- `CirculationFifoPublisher` writes one newline-delimited JSON message to `circ2cat`. It does not block if no FIFO reader is connected; the caller should retry/report that condition.
- The FIFO message fields must be finalized with Module 1 before claiming full integration. This starter example uses `action`, `status`, and `book_id`.
