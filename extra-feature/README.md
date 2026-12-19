# Extra Feature — Module Control Panel (Linux process groups)

**Mechanism not used elsewhere in the modules:** process groups (`setpgid`) controlled with group signals (`kill(-pgid, …)`).

`app/ProcessGroupController.cpp` starts N workers, puts them all in one new process group, and offers:

| GUI control | System mechanism |
|---|---|
| Start | `fork` + `setpgid` for every worker (race-safe: parent and child both call it) |
| Pause | `kill(-pgid, SIGSTOP)` |
| Resume | `kill(-pgid, SIGCONT)` |
| Stop | `SIGCONT` then `SIGTERM` to the group, then `waitpid` on every worker (no zombies) |

Stop is timed with `steady_clock`. **Experiment:** number of workers (1, 2, 4, 8, 16) vs shutdown time in ms. The GUI "Run benchmark" button writes `extra-feature/process_group_experiment.csv` and draws the chart; `graphs/extra-feature/process_group_shutdown.svg` is rendered from that CSV by `cpp_graph_generator.cpp`.

Both GUIs expose it: the C++ Qt app (Process Groups tab) and the Python lab (Processes & IPC tab, one group per module worker).

Tests: `process_group_controller_test` (lifecycle, pause/resume, reaping) and `application_workflow_test`, both run by `ctest`.

Assigned contributions from the proposal:
- Mubashir: create/join process group and report status.
- Ammar: send shutdown command and verify workers stop.
- Abdullah: display process-group status and measure shutdown time.

Every member must be able to explain the whole feature in the viva.
