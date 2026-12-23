#!/bin/bash
# how many interrupts does a real disk transfer cause? reads 256 MB past the cache and compares /proc/interrupts
dd if=/dev/zero of=big.dat bs=1M count=256 conv=fsync 2>/dev/null
c(){ awk '/virtio|nvme|blk|ahci|sd[a-z]|vmbus|Hypervisor callback/{for(i=2;i<=NF;i++) if($i ~ /^[0-9]+$/) s+=$i} END{print s+0}' /proc/interrupts; }
TIMEFORMAT='%R %U %S'
for b in 4k 64k 1M; do
  a=$(c); s=$( { time dd if=big.dat of=/dev/null bs=$b iflag=direct 2>/dev/null; } 2>&1 ); e=$(c)
  printf '256 MB read in blocks of %-4s %7d disk interrupts, time %s s, CPU %s s\n' $b $((e-a)) $(echo $s | awk '{print $1, $2+$3}')
done
echo "one interrupt per 4-byte word would be $((256*1024*1024/4)) interrupts"
rm -f big.dat
