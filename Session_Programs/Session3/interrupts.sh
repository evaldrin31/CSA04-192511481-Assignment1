#!/bin/bash
# how many interrupts and mode switches does the hardware produce in one second? (values from /proc)
lscpu | grep -E "^Model name|^CPU\(s\)|^Virtualization"
get(){ awk 'NR==1{n=NF} /LOC:/{for(i=2;i<=n+1;i++) t+=$i} NR>1{for(i=2;i<=n+1;i++) s+=$i} END{printf "%d %d ",t,s}' /proc/interrupts; awk '/^ctxt/{print $2}' /proc/stat; }
test(){ local a=($(get)); sleep 1; local b=($(get)); printf '%-38s%10d%16d%20d\n' "$1" $((b[0]-a[0])) $((b[1]-a[1])) $((b[2]-a[2])); }
echo; printf '%-38s%10s%16s%20s\n' "in one second" timer "all interrupts" "context switches"
test "machine is idle"
for i in $(seq $(nproc)); do timeout 1.4 bash -c 'while :; do :; done' & done; sleep .2; test "one endless loop on every CPU"; wait
head -c 400M /dev/zero > big.dat; sync
timeout 1.4 bash -c 'while :; do dd if=big.dat of=/dev/null bs=4k iflag=direct; done' 2>/dev/null & sleep .2; test "disk read in blocks of 4 KB"; wait
timeout 1.4 bash -c 'while :; do dd if=big.dat of=/dev/null bs=1M iflag=direct; done' 2>/dev/null & sleep .2; test "disk read in blocks of 1 MB"; wait
rm -f big.dat
