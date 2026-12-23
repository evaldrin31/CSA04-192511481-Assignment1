#!/bin/bash
# Task 5: compiles and runs everything, the output is saved in output.txt
exec > >(tee output.txt) 2>&1
echo "$(. /etc/os-release; echo $PRETTY_NAME), Linux $(uname -r), $(gcc --version | head -1), $(date '+%d-%m-%Y %H:%M')"
F="-std=c11 -Wall -Wextra -O2"
echo; echo "== 1. completed program: gcc $F -o event_count event_count.c"
gcc $F -o event_count event_count.c && ./event_count
echo; echo "== 2. strace -e trace=read,write,openat ./event_count"
strace -e trace=read,write,openat ./event_count 2>&1 >/dev/null | cut -c1-112
echo; echo "== 3. strace -c ./event_count"
strace -c -o c.txt ./event_count >/dev/null; cut -c1-70 c.txt
echo; echo "== 4. the same program linked statically (no shared library to load)"
gcc $F -static -o event_static event_count.c && strace -c -e trace=read -o c.txt ./event_static; grep read c.txt
echo; echo "== 5. other buffer sizes, only the line char buf[64] is changed"
for b in 8 64 4096; do sed "s/char buf\[64\]/char buf[$b]/" event_count.c > v.c; gcc $F -o v v.c; printf 'buffer %5d: ' $b; ./v; done
echo; echo "== 6. registers and trap without the C library"
printf 'train 12 arrived\nplatform 2 clear\n' > sample.log; gcc $F -o raw_read raw_read.c && ./raw_read
strace -e trace=read,write ./raw_read 2>&1 >/dev/null | tail -4 | cut -c1-100
echo; echo "== 7. the wrapper read() inside the C library"
L=$(ldd event_count | awk '/libc.so/{print $3}'); A=$(objdump -T $L | awk '$NF=="read"{print $1; exit}')
objdump -d --no-show-raw-insn --start-address=0x$A --stop-address=$((0x$A+32)) $L | tail -n +8 | sed 's/^ *[0-9a-f]*:\t//'
echo; echo "== 8. large file: read() with different buffers and fgets()"
gcc $F -o count_read count_read.c; gcc $F -o count_stdio count_stdio.c
yes 'train 12 arrived at platform 2, doors closed, signal green, no fault' | head -c 4194304 > big.log; cat big.log > /dev/null
for b in 1 8 64 512 4096 65536; do ./count_read big.log $b; done
./count_stdio big.log
for n in 65536 1048576 4194304; do head -c $n big.log > part.log; strace -c -e trace=read -o c.txt ./count_stdio part.log >/dev/null; echo "fgets(), file of $n bytes: $(awk '$NF=="read"{print $4}' c.txt) read() calls in strace, n / 4096 = $((n/4096))"; done
rm -f c.txt v v.c event_count event_static raw_read count_read count_stdio sample.log big.log part.log
