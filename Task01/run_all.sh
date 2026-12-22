#!/bin/bash
# compiles brake_latency.c, runs every configuration and saves everything to output.txt
# usage: sudo bash run_all.sh [number of runs]     (sudo is needed for SCHED_FIFO)
cd "$(dirname "$0")" || exit 1
runs=${1:-2}
command -v gcc >/dev/null || { apt-get update -q && apt-get install -y -q gcc libc6-dev; }
# some kernels (WSL) allow real-time priority only from the top control group
{ echo $$ > /sys/fs/cgroup/cgroup.procs; } 2>/dev/null
{
  echo "CSA04 Assignment 1 - Task 1 - Vino Aldrin E - 192511481"
  echo "$(TZ=IST-5:30 date '+%d-%m-%Y %H:%M:%S IST')   $(whoami)@$(hostname)"
  echo "$(grep PRETTY_NAME /etc/os-release | cut -d'"' -f2), $(uname -sr), $(nproc) CPUs:$(grep -m1 'model name' /proc/cpuinfo | cut -d: -f2-)"
  gcc --version | head -1
  echo "\$ gcc -std=c11 -Wall -Wextra -O2 -o brake_latency brake_latency.c"
  gcc -std=c11 -Wall -Wextra -O2 -o brake_latency brake_latency.c || exit 1
  for r in $(seq "$runs"); do
    echo "--- run $r ---"
    for t in 0 4 8; do
      for m in normal rt; do
        echo "\$ ./brake_latency $m $t ${m}_$t.txt"
        ./brake_latency "$m" "$t" "${m}_$t.txt"
      done
    done
  done
} 2>&1 | tee output.txt
s=$(awk '/^SCHED_.*tasks=/ {gsub(/[=:] +/,"="); for (i=2;i<=NF;i++) {split($i,p,"="); v[p[1]]=p[2]}
  k=$1" "v["tasks"]; if (!(k in n)) o[++c]=k
  n[k]+=v["checks"]; t[k]+=v["avg"]*v["checks"]; l[k]+=v["ms"]; if (v["worst"]+0>w[k]+0) w[k]=v["worst"]}
  END {printf "%-12s %6s %8s %11s %11s %16s\n","scheduler","tasks","checks","average ms","worst ms","later than 5 ms"
  for (i=1;i<=c;i++) {split(o[i],p," "); printf "%-12s %6d %8d %11.3f %11.2f %16d\n",p[1],p[2],n[o[i]],t[o[i]]/n[o[i]]/1000,w[o[i]]/1000,l[o[i]]}}' output.txt)
printf -- '--- all %s runs together ---\n%s\n' "$runs" "$s" | tee -a output.txt
