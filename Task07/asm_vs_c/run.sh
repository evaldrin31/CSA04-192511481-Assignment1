#!/bin/bash
# Task 7, alternative concept: one kernel routine in C and in assembly language: speed, size, lines, portability
F="-std=c11 -Wall -Wextra"
for o in O0 O2 Os; do gcc $F -$o -c -o c_$o.o crc16.c; done
gcc -c -o a.o crc16_x86.S
size_of(){ ${2:-}size -A "$1" | awk '$1==".text"{print $2}'; }
for o in O0 O2 Os; do gcc $F -O2 -o bench bench.c c_$o.o a.o; echo "C compiled with -$o: $(size_of c_$o.o) bytes, assembly: $(size_of a.o) bytes"; ./bench | tail -n $([ $o = O0 ] && echo 2 || echo 1); done
echo "lines of source without comments and empty lines: C $(grep -vc '^ *\(/\*.*\*/\)\? *$' crc16.c), assembly $(grep -vc '^ *\(/\*.*\*/\)\? *$' crc16_x86.S)"
echo; echo "portability: the same two files for four processors"
for t in "x86-64 (kiosk, server):gcc:" "ARM Cortex-M4 (train unit):arm-none-eabi-gcc:-mcpu=cortex-m4 -mthumb" "ARM 64-bit (handheld):aarch64-linux-gnu-gcc:" "RISC-V 64-bit:riscv64-linux-gnu-gcc:"; do
  IFS=: read -r name cc opt <<< "$t"; p=${cc%gcc}
  if $cc $F $opt -Os -c -o x.o crc16.c 2>/dev/null; then c="C: works, $(size_of x.o $p) bytes"; else c="C: error"; fi
  n=$($cc $opt -c -o y.o crc16_x86.S 2>&1 | grep -c "Error"); [ "$n" = 0 ] && a="assembly: works" || a="assembly: $n errors"
  printf '  %-28s %-24s %s\n' "$name" "$c" "$a"
done
if [ -d "$1" ]; then
  echo; echo "how much of a real kernel is assembly language? FreeRTOS kernel, lines without comments"
  code(){ cat "$@" | gcc -fpreprocessed -dD -E -P -x c - 2>/dev/null | grep -c '[^ ]'; }
  core=$(code "$1"/{tasks,queue,list,timers,event_groups,stream_buffer}.c)
  for p in ARM_CM4F RISC-V; do
    d=$1/portable/GCC/$p; pc=$(code $d/*.c $d/*.h); s=$(ls $d/*.S 2>/dev/null); as=0; [ -n "$s" ] && as=$(code $s)
    inl=$(cat $d/*.c $d/*.h | grep -cE '^ *"[^"]*\\n"|^ *" .*" *(//.*|/\*.*)?$')
    printf '  %-10s common C code %5d lines, code for this processor %4d lines, of these about %3d lines of assembly = %.1f %%\n' $p $core $((pc+as)) $((as+inl)) "$(echo "100*($as+$inl)/($core+$pc+$as)" | bc -l)"
  done
fi
rm -f *.o bench
