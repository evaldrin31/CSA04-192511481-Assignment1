#!/bin/bash
# Task 9: compiles and runs everything, the output is saved in output.txt
exec > >(tee output.txt) 2>&1
echo "$(. /etc/os-release; echo $PRETTY_NAME), Linux $(uname -r), $(gcc --version | head -1), $(date '+%d-%m-%Y %H:%M')"
F="-std=c11 -Wall -Wextra -O2"
for p in avg_access hit_ratio timetable cctv_copy; do gcc $F -o $p $p.c || exit 1; done
echo; echo "== 1. completed program: gcc $F -o avg_access avg_access.c"; ./avg_access
echo; echo "== 2. share of each level and better hit ratios"; ./hit_ratio
echo; echo "== 3. timetable look-ups"; ./timetable
echo; echo "== 4. CCTV recorder"; ./cctv_copy
echo; echo "== 5. interrupts of a real disk transfer (DMA)"; bash dma_interrupts.sh
rm -f avg_access hit_ratio timetable cctv_copy
