#!/bin/bash
# compiles brake_latency.c, runs every configuration and saves everything to output.txt
# usage: sudo bash run_all.sh [number of runs]     (sudo is needed for SCHED_FIFO)
cd "$(dirname "$0")" || exit 1
runs=${1:-3}
gcc -std=c11 -Wall -Wextra -O2 -o brake_latency brake_latency.c || exit 1
{
  grep PRETTY_NAME /etc/os-release; uname -sr; gcc --version | head -1
  for r in $(seq "$runs"); do
    echo "--- run $r ---"
    for h in 0 4 8; do
      for m in normal rt; do
        echo "\$ ./brake_latency $m $h"
        ./brake_latency "$m" "$h" "${m}_$h.txt"
      done
    done
  done
} 2>&1 | tee output.txt
