# Verification record

Host Linux, g++ C++17, system PyQt5 with Qt offscreen rendering. The component executables were built directly using g++ because CMake was unavailable on the review host.

- 17 component and workflow executables passed, including the shared catalogue-to-loan-to-search workflow and process group controls.
- The original broken-pipe reproduction was repeated on the Circulation publisher with a test wrapper closing its FIFO reader just before write. The publisher survived and reported failure.
- lab/checks.py exercises eleven separate scenarios with real subprocesses. lab/ui_test.py drives Qt buttons, validations, process controls, scenarios and plots without requiring a display. Use bash run.sh --test. See the captured test output in this folder.
- The graph run measured 10 memory rows, 10 scheduling rows, 8 cache rows and 5 group sizes. Screenshots are from an actual offscreen Qt session.
- xv6 C syntax checks, Perl syscall stub generation and ordered patch reproduction passed. The RISC-V cross-compiler and QEMU were unavailable for a kernel boot. Verify on the target Ubuntu machine. The offscreen UI test checks that missing tools never give a false pass.
- The Ubuntu package installer, optional CMake build and physical Ubuntu desktop have not been run on the review host. Use the short launcher in README.md.

The guided edition also runs lab/guide_test.py with the actual Qt widgets. It checks 8 book steps, 11 small algorithm steps, 4 measured experiments, all 11 isolated checks, and the glossary, proof and reset controls. The host uses offscreen Qt. The kernel launch limitation above still applies.
