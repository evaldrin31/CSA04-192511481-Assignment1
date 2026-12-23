#!/bin/bash
# Task 8: compiles and runs everything, the output is saved in output.txt
exec > >(tee output.txt) 2>&1
echo "$(. /etc/os-release; echo $PRETTY_NAME), Linux $(uname -r), $(gcc --version | head -1), $(date '+%d-%m-%Y %H:%M')"
F="-std=c11 -Wall -Wextra -O2"
for p in privileged two_programs poll_or_interrupt; do gcc $F -pthread -o $p $p.c || exit 1; done
echo; echo "== 1. privileged instructions and foreign memory"; ./privileged
echo; echo "== 2. paging keeps two programs apart"; ./two_programs
echo; echo "== 3. timer interrupts of the processors in one second"
t(){ awk '/LOC:|HVS:/{for(i=2;i<=NF;i++) if($i ~ /^[0-9]+$/) s+=$i} END{print s+0}' /proc/interrupts; }
a=$(t); sleep 1; b=$(t); echo "idle machine: $((b-a)) timer interrupts"
P=; for c in $(seq $(nproc)); do timeout 1.5 sh -c 'while :; do :; done' & P="$P $!"; done; sleep .2; a=$(t); sleep 1; b=$(t); wait $P; echo "$(nproc) busy processors: $((b-a)) timer interrupts, an endless loop cannot keep a processor for itself"
echo; echo "== 4. brake sensor: polling or interrupt-driven"; ./poll_or_interrupt 400
rm -f privileged two_programs poll_or_interrupt
