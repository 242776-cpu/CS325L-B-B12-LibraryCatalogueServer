B12 small source update: circulation case-insensitive return + reliable tests + useful graph precision

Overlay this archive onto your existing project root. It replaces:
  CMakeLists.txt
  module2-242776/src/circulation/LoanManager.cpp
  extra-feature/application_workflow_test.cpp
  extra-feature/process_group_experiment.cpp
  app/ProcessGroupController.h
  app/ProcessGroupController.cpp
  app/MainWindow.cpp

What changed:
1. Return matching now compares borrower names without regard to ASCII letter
   case. Borrow as "Ammar" and return as "ammar" works. Book IDs remain
   case-sensitive. The regression test also confirms a different borrower is
   still rejected.
2. CMake passes -UNDEBUG to test executables in GNU/Clang builds, so assert-based
   checks execute in Release builds. Without this, signal-handler installation
   calls inside assert() were compiled out and two signal tests died from SIGUSR1
   and SIGALRM instead of testing their handlers.
3. Process-group stop measurements retain fractional milliseconds instead of
   rounding every duration up to a whole millisecond. The graph should therefore
   show real differences where the VM's measured shutdown durations differ.
4. The GUI's Stop status displays three decimal places.

After overlaying, run from the project root:
  bash scripts/build_and_test.sh
  bash scripts/run_app.sh

Expected test summary: 17/17 passed.

The Process Groups tab's "Run shutdown-time experiment" button records CSV data.
To regenerate the four SVG graphs and open the process-group chart:
  ./scripts/generate_graphs.sh
  xdg-open graphs/extra-feature/process_group_shutdown.svg

The Process Groups graph has worker count on the x-axis and shutdown time (ms)
on the y-axis. The graph is an experiment result, not a live animation inside
the Qt tab; the tab currently records the CSV and the script creates the SVG.

UI refinement (December 2026)
-----------------------------
The Process Groups tab now contains an embedded shutdown-performance chart.
Use Run benchmark to create fresh measurements for groups of 1, 2, 4, 8,
and 16 workers; the chart updates immediately from those measured values and
writes extra-feature/process_group_experiment.csv. The Catalogue, Circulation,
and Search tables use improved alternating rows, hover/selection states, and
semantic availability/loan status colors.

The GUI source uses Qt Widgets and QPainter only; no Qt Charts dependency is
required. The headless C++ test build was verified with:
  cmake -S . -B build -DB12_BUILD_GUI=OFF -DCMAKE_BUILD_TYPE=Release
  cmake --build build -j4
  ctest --test-dir build --output-on-failure

Qt desktop compilation still needs to be performed on the Ubuntu VM using the
provided scripts/build_and_test.sh after this source update is extracted.
