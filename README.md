# CSA04 – Operating Systems · Assignment 1 (CO1)

**Evaluate and Justify the Operating-System Design of a Smart Metro Rail Network**

| | |
|---|---|
| Name | Vino Aldrin E |
| Register number | 192511481 |
| Course | CSA0402 – Operating Systems, Slot D, Vasavi J |
| Compiler | gcc 13.3.0 (Ubuntu 13.3.0-6ubuntu2~24.04.1) |
| Linux | Ubuntu 24.04.5 LTS, kernel 6.18, virtual machine with 2 CPU cores |
| Compile command | `gcc -std=c11 -Wall -Wextra -O2 -o brake_latency brake_latency.c` |

## Task01 – Evaluate the requirements of each computing environment

The full answer is in `Task01/Task01_Report.pdf`.

Alternative concept: one general-purpose OS on every device. `brake_latency.c` measures how late a
brake task (woken every 1 ms) runs when background tasks share its CPU, under the normal
time-sharing scheduler (`SCHED_OTHER`) and under real-time priority (`SCHED_FIFO`).

```bash
cd Task01
gcc -std=c11 -Wall -Wextra -O2 -o brake_latency brake_latency.c
./brake_latency normal 8        # general-purpose scheduler, 8 background tasks
sudo ./brake_latency rt 8       # SCHED_FIFO priority 90 (needs root)
sudo bash run_all.sh            # or everything at once: 3 runs, saved to output.txt
python3 plot.py                 # latency_plot.png from output.txt (needs numpy, matplotlib)
python3 complexity_model.py     # device / update / memory model -> complexity_plot.png
```

**Result** (all four runs in `output.txt`, 260,000 checks per scheduler):

| | SCHED_OTHER | SCHED_FIFO |
|---|---|---|
| Checks later than 5 ms | 41 | 5 |
| Worst delay | 11.0 ms | 7.7 ms |
| Average delay with 8 background tasks | 2.4 ms | about 0.02 ms |

Real-time priority helps a lot but still missed the deadline 5 times on this general-purpose
kernel, so the train-control unit needs a hard real-time OS. One desktop OS on all 178 devices of
line 1 would need 2,136 OS updates per year (vs 928) and 480 train-unit re-certifications (vs 40).

| File | What it is |
|---|---|
| `brake_latency.c` | latency experiment |
| `run_all.sh` | compiles, runs every configuration, writes `output.txt` |
| `output.txt` | output of all four runs |
| `normal_*.txt`, `rt_*.txt` | raw sorted delays of run 3, in nanoseconds |
| `plot.py`, `latency_plot.png` | graph of the measurements |
| `complexity_model.py`, `complexity_output.txt`, `complexity_plot.png` | growth model |
| `Task01_Report.pdf` | report for Task 1 |
