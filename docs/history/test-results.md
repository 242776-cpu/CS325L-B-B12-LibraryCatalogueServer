# Verification recorded while preparing the test package

## C++ module and process-group test suite

A clean CMake build was performed with `B12_BUILD_GUI=OFF` so that all non-Qt C++17 targets could be compiled in an environment without Qt 5 development libraries. The build completed successfully, and CTest reported:

```text
100% tests passed, 0 tests failed out of 17
```

The suite covers the three module foundations, catalogue thread/process/IPC and allocator tests, circulation process/IPC, signal/thread and scheduler tests, search index/concurrency/IPC/cache/coordinator tests, the process-group lifecycle regression test, and a new end-to-end in-process Catalogue → Circulation → Search workflow test.

The new process-group test specifically performs start → pause → stop, checks the controller's stopped state, and then starts/stops a second group. CTest applies a five-second timeout so a regression that hangs on Stop-after-Pause is detected.

## Experiment and chart generation

The C++ experiment executables were run and wrote their CSV outputs. The C++ SVG renderer then generated all four charts. Each SVG was parsed as XML successfully.

## Not verified in the preparation environment

Qt5 Widgets development libraries were not available, and package-index refresh timed out. Therefore the modified Qt application was not compiled or launched here. Run `./scripts/build_and_test.sh` on Ubuntu with Qt5 installed, then visually inspect the application. The xv6 RISC-V kernel was not rebuilt in this preparation environment; rebuild and test it with the required cross-toolchain and QEMU before submission.
