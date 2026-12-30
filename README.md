# CSA04 – Operating Systems · Assignment 1 (CO1)

**Evaluate and Justify the Operating-System Design of a Smart Metro Rail Network**

| | |
|---|---|
| Name | Vino Aldrin E |
| Register number | 192511481 |
| Course | CSA0402 – Operating Systems, Slot D, Vasavi J |
| Compiler | gcc (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0 |
| Linux | Ubuntu 24.04.5 LTS, Linux 6.18.44, virtual machine with 2 CPUs |
| Tasks 5 to 12, on my laptop | Ubuntu 22.04.5 LTS in a Linux virtual machine (Windows 11, Intel Core 5 210H), Linux 6.8.0-149, gcc 11.4.0 |
| First version, on my laptop | Ubuntu 26.04 LTS on WSL 2 (Windows 11, Intel Core 5 210H), Linux 6.18.33.2, gcc 15.2.0 |
| Compile command | `gcc -std=c11 -Wall -Wextra -O2 -o brake_latency brake_latency.c` |

**Complete report, Tasks 1 to 12 in one document:** [`Assignment1_Report.pdf`](Assignment1_Report.pdf)

## Task01 – Evaluate the requirements of each computing environment

The full answer is in [`Task01/Task01_Report.pdf`](Task01/Task01_Report.pdf).

Alternative concept: one general-purpose OS on every device. `brake_latency.c` has a hazard check due
every 1 ms and measures how late each check is handled when background tasks share its CPU, under the
normal time-sharing scheduler (`SCHED_OTHER`) and under real-time priority (`SCHED_FIFO`).

```bash
cd Task01
gcc -std=c11 -Wall -Wextra -O2 -o brake_latency brake_latency.c
./brake_latency normal 8        # general-purpose scheduler, 8 background tasks
sudo ./brake_latency rt 8       # SCHED_FIFO priority 90 (needs root)
sudo bash run_all.sh 3          # or everything at once: 3 runs, saved to output.txt
python3 plot.py                 # latency_plot.png from output.txt (needs numpy, matplotlib)
python3 complexity_model.py     # device / update / memory model -> complexity_plot.png
```

On Windows with WSL, double-clicking `RUN TASK 1.bat` runs `run_all.sh` as root in Ubuntu.

**Result** (all three runs, 22-12-2026, 180,000 checks per scheduler, `output.txt`):

| | SCHED_OTHER | SCHED_FIFO |
|---|---|---|
| Checks later than 5 ms | 80 | 0 |
| Worst delay | 11.4 ms | 4.7 ms |
| Average delay with 8 background tasks | 2.32 ms | 0.019 ms |

![Program output](Task01/screenshot_2_finished.png)

Real-time priority met every deadline in these runs, but it was late 6 times in the first trial on my laptop
(worst 8.5 ms, no background load), so the train-control unit needs a hard real-time OS. One desktop OS on all
178 devices of line 1 would need 2,136 OS updates per year (vs 928) and 480 train-unit re-certifications (vs 40).

| File | What it is |
|---|---|
| `brake_latency.c` | latency experiment |
| `run_all.sh`, `RUN TASK 1.bat` | compile, run every configuration and write `output.txt` |
| `output.txt` | output of all three runs |
| `screenshot_1` to `screenshot_3` | the final runs on the Linux virtual machine |
| `screenshot_4_laptop_first_version.jpg` | the first version running on my laptop |
| `normal_*.txt`, `rt_*.txt` | raw sorted delays of run 3, in nanoseconds |
| `output_first_version.txt` | first trial, on my laptop. The loop then slept again even when a check was already overdue, so with 8 tasks the `SCHED_OTHER` delays added up to seconds. That was an error of the program; it is corrected in `brake_latency.c` |
| `plot.py`, `latency_plot.png` | graph of the measurements |
| `complexity_model.py`, `complexity_output.txt`, `complexity_plot.png` | growth model |
| `Task01_Report.pdf` | report for Task 1 |

## Task02 – Judge the type of operating system for each environment

```bash
cd Task02 && bash run_all.sh     # failover.c, smp_amp.c (gcc) and cluster_model.py, saved to output.txt
```

- `failover.c`: a standby node takes over 63 ms (heartbeat 20 ms) to 1442 ms (heartbeat 500 ms) after the primary is killed, and no update is lost. A single machine stays down.
- `smp_amp.c`: 600 camera frames on 2 CPUs take 80.2 ms with SMP (speed-up 1.98) and 114.1 ms with AMP (speed-up 1.39). When one CPU fails, SMP still analyses 600 of 600 cameras, AMP only 376.
- `cluster_model.py`: availability, cost, throughput and memory of one mainframe-class machine and of a cluster.
- **Result:** hard real-time for the train-control unit, cluster for the control room, SMP for CCTV, handheld for staff, embedded for displays and kiosks, distributed for the inter-line link.

## Task03 – Evaluate operating-system structures

```bash
cd Task03 && bash run_all.sh     # service_cost.c, driver_fault.c (gcc) and kernel_size.sh (needs gcc-arm-none-eabi, libnewlib-arm-none-eabi)
python3 plot.py                  # structure_plot.png
```

- `service_cost.c`: one driver request takes 142 ns as a system call (monolithic) and 2,098 ns as messages to one driver process (microkernel), 0.04 % of the 5 ms brake deadline.
- `driver_fault.c`: a driver fault stops the monolithic version after 999 of 2,000 brake checks. The microkernel version makes all 2,000 despite 10 faults and restarts the driver in 0.70 ms on average.
- `decision_check.py`: 20,000 trials with other weights and scores. The microkernel wins at least 98.5 % for the train, the modular kernel 62 to 81 % for the control room (`output_decision.txt`).
- `kernel_size.sh`: a brake-only FreeRTOS kernel has 5,063 bytes of code, the Linux kernel of the test machine 19,707 KB.
- **Result:** microkernel for the train-control unit, modular Linux kernel for the control-room server.

## Task04 – Evaluate the services an operating system must provide

```bash
cd Task04 && sudo bash run_all.sh                # kiosk_isolation.c and rtos/removable_services.sh, saved to output.txt
bash kiosk_image/build.sh kiosk.img              # reduced kiosk OS (musl-tools, busybox-static, cpio)
sudo bash full_desktop/build.sh /tmp/full full.img   # full Ubuntu Desktop (mmdebstrap, about 8 GB)
bash boot_test.sh                                # boots both in QEMU (copy vmlinuz and initrd.img from /tmp/full/boot as vmlinuz and full.initrd)
python3 count_updates.py /tmp/full && python3 plot.py
```

- `kiosk_isolation.c`: with a separate user for each program the OS blocks 5 of 5 attempts to read the card number, with one shared user only 1 of 5. The card number is a published test number.
- `rtos/`: removing unneeded services cuts the train-control kernel from 17,444 to 5,063 bytes of code.
- Full desktop OS and reduced kiosk OS: start-up 115.7 s and 5.1 s (emulated PC), storage 3,199 MB and 16.3 MB, memory 400 MB and 47 MB, security updates needed by 559 of 1,574 packages and 2 of 3 components.
- **Result:** every environment keeps only the services it needs; the full desktop OS is rejected for the kiosks.

The report for Tasks 2, 3 and 4 is [`Tasks_2_3_4_Report.pdf`](Tasks_2_3_4_Report.pdf).

## Task05 – Examine system calls

```bash
cd Task05
gcc -std=c11 -Wall -Wextra -O2 -o event_count event_count.c && ./event_count
bash run_all.sh                  # strace, other buffer sizes and the alternative, saved to output.txt
```

- `event_count.c`: the completed program (TODO 1). Output: `lines 5, bytes 69, read() calls 3`, as expected.
- strace reports 4 read() calls, because the program loader reads the header of the C library. A static program shows 3.
- Buffers of 8, 64 and 4,096 bytes need 10, 3 and 2 calls.
- `raw_read.c` makes the system call without the C library. `count_stdio.c` is the alternative with fopen() and fgets().
- **Result:** a file of 4 MB needs 604 ms with a buffer of 1 byte and 1.6 ms with 4,096 bytes. fgets() is about as fast as the best read() loop.
- `read_errors.c`: every result that read() can give (EBADF, EFAULT, EISDIR, EAGAIN, EINTR, short read, end of data), output in `output_errors.txt`.

## Task06 – Evaluate process control system calls

```bash
cd Task06
gcc -std=c11 -Wall -Wextra -O2 -o run_jobs run_jobs.c && ./run_jobs
bash run_all.sh                  # takes about 30 seconds
```

- `run_jobs.c`: the completed program (TODO 1). Job A exits with 0, job B with 7, job C is killed by signal 9, as expected.
- `zombies.c`: the program without waitpid() and with sleep(30). `screenshot_zombies.png` shows ps in a second terminal.
- `start_1000.c`: 1,000 commands from a shell of 512 MB take 6.5 s with fork() + exec() and 0.8 s with posix_spawn().
- `cow.c`: after fork() nothing is copied. Writing to 10 % of 256 MB copies 25.6 MB.
- `isolation.c`: a faulty command stops only itself as a process, but the whole shell as a thread.
- `reap.c`: five ways to collect 1,000 jobs. One waitpid() for each SIGCHLD signal left 153 zombies, a loop with WNOHANG none.

## Task07 – Evaluate system programs, system design and implementation

```bash
cd Task07
bash run_all.sh [FREERTOS_DIR]   # policy and mechanism, C and assembly, three languages (needs the cross compilers and rustc)
sudo bash boot/boot_test.sh full.img KERNEL_HEADERS_DIR   # boots the Ubuntu image of Task04 with UEFI firmware in QEMU
```

- `boot/boot_output.txt`: firmware 1.6 s, boot loader 2.1 s, kernel 8.1 s, user space 52.0 s on an emulated PC, with the dmesg lines of each stage.
- `boot/brake_sensor.c`: a kernel module that adds `/proc/brake_sensor` to the running kernel.
- `asm_vs_c/`: the same routine takes 117.2 ns in C and 123.3 ns in assembly, but the assembly source works on only 1 of 4 processors.
- `languages/`: the same index mistake in C, C++ and Rust.
- `language_check.py`: C wins 96.8 to 100 % of 20,000 trials for the train-control OS, Rust 51 to 74 % for new services.

The report for Tasks 5, 6 and 7 is [`Tasks_5_6_7_Report.pdf`](Tasks_5_6_7_Report.pdf).

## Task08 – Evaluate CPU states and protection

```bash
cd Task08
sudo bash run_all.sh             # root is needed for real-time priority and physical page numbers, takes about 20 seconds
```

- `privileged.c`: cli, hlt, out, mov %cr3 and two forbidden memory accesses in user mode. All 6 end with a trap (signal 11).
- `two_programs.c`: two programs use the same address, but different physical pages. Reading the other program is not permitted.
- `poll_or_interrupt.c`: the alternative. Worst delay for 400 hazard signals: polling every 5 ms 4,977 µs, waiting for the event 182 µs. Polling all the time needs 97 % of a processor.
- `response_time.py`: worst response time of the brake task 1.02 ms, calculated and simulated. With one wrong priority it is more than 21 ms.

## Task09 – Evaluate the memory hierarchy and I/O systems

```bash
cd Task09
gcc -std=c11 -Wall -Wextra -O2 -o avg_access avg_access.c && ./avg_access
bash run_all.sh                  # needs about 400 MB of free disk space
gcc -std=c11 -Wall -Wextra -O2 -o latency latency.c && ./latency
```

- `avg_access.c`: the completed program (TODO 1). Output: 110.800 ns, 4.978 ns and 2.090 ns, as expected.
- `hit_ratio.c`: in case A the SSD causes 90 % of the time. +1 % cache hits saves 10.98 ns, +0.1 % memory hits saves 9.99 ns.
- `hit_curve.c`: the same function for other hit ratios. With 90 % cache hits both improvements are equal at a memory hit ratio of 99.1 % (`output_hit_curve.txt`).
- `timetable.c`: the page cache of the OS makes a look-up 154 times faster (384 times on my laptop).
- `cctv_copy.c`: 2 GB need 500,000,000 interrupts (1,000 s) with 4-byte words, but only 1,908 (0.004 s) with DMA and blocks of 1 MB.
- `dma_interrupts.sh`: counts the interrupts of a disk transfer. `latency.c`: measured access times of cache and memory.

## Task10 – Measure and compare

```bash
cd Task10
bash run_all.sh                  # needs strace and binutils, takes about 1 minute
```

- The number of read() calls is always n / b + 2, for 3 file sizes and 5 methods.
- 1,000,000 calls: getpid() 0.067 s (0.042 s of it in kernel mode), an ordinary function 0.39 ns per call.
- 1,000 processes with fork() and wait: 82 ms.
- `clock_gettime()` through the vDSO needs 22 ns, as a system call 108 ns.
- `output_laptop.txt` comes from two runs, because the first one was stopped by a time limit.
- `spread.c`: 2,000 values for each kind of call, with median and 95 % value.

## Task11 – Recommend and defend the operating-system plan

```bash
cd Task11
bash run_all.sh                  # needs python3 with matplotlib
```

- `plan_model.py`: compares the recommended plan with one real-time OS family for all embedded devices.
- **Result:** 130 against 520 train updates per year, and a faulty update stops 360 against 490 of 637 devices. In the plan no train is affected.
- `break_even.py`: when one real-time OS family would be the cheaper plan.

## Task12 – Design challenge: driverless trains and mobile ticketing

```bash
cd Task12
sudo bash run_all.sh             # root is needed for the real-time classes, takes about 1 minute
```

- `partition.c`: with a time partition the control misses 0 of 1,000 deadlines, even when another program gets a wrong priority.
- `radio_link.py`: a time-out of 5 s causes about 1 needless stop per day for 130 trains, 1 s causes 1,637 (assumed radio values).
- `voter.c`: 3 computers with a vote of 2 out of 3 make 307 instead of 99,296 wrong decisions in 100 million cycles.
- `passenger_id.py`: a simple hash of a card number is undone in 4 s, a hash with a secret key is not.
- `decision_check.py`: the chosen redesign wins 77 to 100 % of 20,000 trials with other weights and scores (`output_decision.txt`).
- `radio_auth.py`: old, changed and foreign radio messages are refused.
- **Decision:** redesign the train computer and the passenger records, modify kiosks, handhelds and control room, retain displays and CCTV.

The report for Tasks 8 to 12 is [`Tasks_8_to_12_Report.pdf`](Tasks_8_to_12_Report.pdf).

## Session_Programs

Small programs and measurements for Sessions 3 to 8, each with its output and a screenshot. The notes are in `Session_Reports`.

| Folder | Programs |
|---|---|
| Session3 | `interrupts.sh` (interrupts in one second), `latency.c` (memory hierarchy), `read_wait.c` (does the process wait?) |
| Session4 | `process.c`, `copy.c` (lab programs), `copy_sizes.c` (buffer sizes), `call_mix.sh` (the five categories in real commands), `printf_cases.c` |
| Session5 | `microcode.c` (small CPU with a control store), `locality.c`, `access_time.c` (average access time) |
| Session6 | `fd_limit.c` (missing close()), `buggy.c`, `fixed.c`, `calls.c`, `lost.c` (library calls and system calls), `count.c` (write calls counted by the kernel) |
| Session7 | Notes: review of Assignment 1, plan for the capstone project |
| Session8 | `states.c` (process states and PCB), `schedule.c` (FCFS, SJF, SRTF) |

`output_laptop.txt` and `screenshot_laptop_*.png` are from my own laptop (Ubuntu 26.04 on WSL 2).
