# xv6 patch series

Baseline MIT xv6-riscv fa2ddcb7ca87a77af579380a6eafd5aff163b44f. Apply 01, 02 and 03 in order only to a separate, clean baseline. The bundled xv6 tree is already patched. Paths are relative to the xv6 repository root.

1. setpriority accepts 0–10 with higher numbers selected first. The child inherits the parent's priority. prtest gates two children and checks the higher priority runs first on one CPU. Strict priority can starve lower-priority work.
2. getzombiecount reads a parent counter maintained under wait_lock at kexit, successful kwait and reparenting. zcount checks an increase and a decrease.
3. getsyscallcount returns the per-process counter incremented at user ecall trap entry, including the counting call itself. scount checks increment and child independence.

Each patch passed git apply --check in sequence. Applying the series reproduced all 14 compared kernel, user and build files byte for byte.
