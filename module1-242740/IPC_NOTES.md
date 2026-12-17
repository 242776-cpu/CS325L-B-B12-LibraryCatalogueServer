# Module 1 IPC milestone

- `GuiWorkerPipe` demonstrates a bidirectional anonymous pipe: GUI-side parent
  sends a request and receives a worker response.
- `CatalogueFifoPublisher` publishes a complete newline-terminated NDJSON
  message to `cat2circ` or `cat2search`.
- FIFO paths are supplied as a runtime directory, for example
  `/tmp/library-catalogue`; the publisher creates missing FIFOs with mode 0600
  and refuses to write to a non-FIFO path.
- FIFO writes are nonblocking. If the receiving module has not opened its FIFO,
  publish returns false; the caller should retry later rather than block the GUI.
- Message payloads are supplied by the caller. Agree the final JSON schema with
  Circulation and Search before integrating real book events.

Build and test from repository root:

    cmake -S . -B build
    cmake --build build -j2
    ctest --test-dir build --output-on-failure
