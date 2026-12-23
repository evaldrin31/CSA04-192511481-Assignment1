#!/bin/bash
# Task 10: all measurements, the output is saved in output.txt
exec > >(tee output.txt) 2>&1
echo "$(. /etc/os-release; echo $PRETTY_NAME), Linux $(uname -r), $(gcc --version | head -1), $(date '+%d-%m-%Y %H:%M')"
echo "$(awk -F': ' '/model name/{print $2; exit}' /proc/cpuinfo), $(nproc) processors"
F="-std=c11 -Wall -Wextra -O2"
gcc $F -o count_read ../Task05/count_read.c; gcc $F -o count_stdio ../Task05/count_stdio.c; for p in call_loop fork_1000 vdso_calls; do gcc $F -o $p $p.c || exit 1; done
reads(){ strace -c -e trace=read -o c.txt "$@" > /dev/null; awk '$NF=="read"{print $4}' c.txt; }
echo; echo "== 1. read() system calls counted by strace -c (one of them belongs to the program loader)"
printf '%-14s%12s%12s%12s%12s%14s\n' "file size" "64 bytes" "512 bytes" "4 KB" "64 KB" "fgets()"
for n in 65536 1048576 8388608; do
  yes 'train 12 arrived at platform 2, doors closed, signal green, no fault' | head -c $n > log.txt; printf '%-14s' "$((n/1024)) KB"
  for b in 64 512 4096 65536; do printf '%12s' "$(reads ./count_read log.txt $b)"; done; printf '%14s\n' "$(reads ./count_stdio log.txt)"
done
echo; echo "== 2. time of the largest file"
for b in 64 512 4096 65536; do ./count_read log.txt $b; done; ./count_stdio log.txt
echo; echo "== 3. one million calls, measured with time (median of 5 runs)"
TIMEFORMAT='%R %U %S'
printf '%-52s%9s%9s%9s%16s\n' "" "real s" "user s" "sys s" "ns per call"
row(){ for i in 1 2 3 4 5; do { time ./call_loop $1; } 2>&1; done | sort -n | sed -n 3p | awk -v t="$2" '{printf "%-52s%9.3f%9.3f%9.3f%16.1f\n",t,$1,$2,$3,$1*1000}'; }
row nothing "program without calls"; row function "ordinary function"; row getpid "getpid(), system call"; row clock "clock_gettime() through the vDSO"; row clock_syscall "clock_gettime() as a system call"
{ time ./call_loop function 1000; } 2>&1 | awk '{printf "the ordinary function called 1,000 million times: %.2f s, so one call takes %.2f ns\n",$1,$1}'
echo; echo "== 4. switches into the kernel for these calls (strace -c)"
for m in function getpid clock clock_syscall; do strace -c -o c.txt ./call_loop $m; printf '%-16s%10s system calls in all\n' $m "$(awk '$NF=="total"{print $4}' c.txt)"; done
echo; echo "== 5. 1,000 processes"
for i in 1 2 3; do ./fork_1000; done; { time ./fork_1000 > /dev/null; } 2>&1 | awk '{print "time: real "$1" s, user "$2" s, sys "$3" s"}'
echo; echo "== 6. functions that the kernel offers in the vDSO"
./vdso_calls; objdump -T vdso.so 2>/dev/null | awk '/__vdso/{printf "%s ",$NF} END{print ""}'
rm -f count_read count_stdio call_loop fork_1000 vdso_calls vdso.so c.txt log.txt
