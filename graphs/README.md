# Experiment data and generated charts

Run `./scripts/generate_graphs.sh` from the repository root to regenerate the CSV measurements and SVG charts using the C++17 experiment programs.

| Project component | Input data | Generated SVG |
|---|---|---|
| Catalogue — First-fit vs Best-fit | `module1-242740/results/fragmentation.csv` | `graphs/catalogue/first_fit_vs_best_fit.svg` |
| Circulation — FCFS vs Priority | `graphs/circulation/fcfs_priority_waiting_time.csv` | `graphs/circulation/fcfs_vs_priority.svg` |
| Search — LRU vs FIFO | `module3-242779/results/lru_vs_fifo.csv` | `graphs/search/lru_vs_fifo.svg` |
| Extra feature — process-group shutdown | `extra-feature/process_group_experiment.csv` | `graphs/extra-feature/process_group_shutdown.svg` |

The graph generator consumes CSV data written by the experiment executables. Do not edit the plotted values by hand or describe generated measurements as results from a different workload.
