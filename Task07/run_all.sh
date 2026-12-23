#!/bin/bash
# Task 7: compiles and runs everything except the boot test (boot/boot_test.sh), the output is saved in output.txt
exec > >(tee output.txt) 2>&1
echo "$(. /etc/os-release; echo $PRETTY_NAME), Linux $(uname -r), $(gcc --version | head -1), $(date '+%d-%m-%Y %H:%M')"
echo; echo "== 1. policy and mechanism"
gcc -std=c11 -Wall -Wextra -O2 -o pm policy_mechanism.c && ./pm
echo; echo "== 2. system programs are ordinary programs that use system calls"
for c in "ls /" "ps" "sed s/a/b/ /etc/hostname" "ld.so --version"; do p=$c; [ "$c" = "ld.so --version" ] && p="/lib64/ld-linux-x86-64.so.2 --version"; strace -f -c -o s.txt $p > /dev/null 2>&1; printf '  %-28s %5s system calls\n' "$c" "$(awk '$NF=="total"{print $4}' s.txt)"; done
echo "  programs in /usr/bin: $(ls /usr/bin | wc -l)"
echo; echo "== 3. alternative concept: assembly language or C"
(cd asm_vs_c && bash run.sh "$1")
echo; echo "== 4. choice of language: the same mistake in C, C++ and Rust"
cd languages; for o in O0 O2; do gcc -w -$o -o c doors.c && echo "$(./c)   (gcc -$o)"; done; g++ -O1 -o cpp doors.cpp && ./cpp; if command -v rustc > /dev/null; then rustc -O -o rs doors.rs 2>/dev/null && ./rs 2>&1 | grep -v "RUST_BACKTRACE\|^$" | cut -c1-120; else echo "Rust: not installed on this machine"; fi
rm -f c cpp rs; cd ..; rm -f pm s.txt
