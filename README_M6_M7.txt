This ZIP adds Module 1 M6 (First-fit / Best-fit algorithms and fragmentation
experiment) and M7 (Qt catalogue GUI).

From the repository root:
  unzip -o ~/Downloads/module1_m6_m7_update.zip
  chmod +x apply_module1_m6_m7.sh
  ./apply_module1_m6_m7.sh
  cmake -S . -B build
  cmake --build build -j2
  ctest --test-dir build --output-on-failure
  ./build/module1-242740/catalogue_memory_experiment

Launch the GUI:
  ./build/module1-242740/catalogue_gui

The CMake helper appends targets; it does not replace the existing module
CMake configuration. It refuses to append the same block twice.
