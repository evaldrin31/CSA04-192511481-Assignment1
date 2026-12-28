#!/bin/bash
# counts the write() calls that printf() causes, once on the terminal and once into a file
gcc -Wall -o printf_cases printf_cases.c || exit 1
for c in 1 2 3 4 5; do strace -e trace=write -o t$c.txt ./printf_cases $c; done
for c in 1 2 3 4 5; do strace -e trace=write -o f$c.txt ./printf_cases $c > out$c.txt; done
clear
text=("" "three lines, each with a newline" "three texts without a newline" "fflush(stdout) after the first two" "10,000 characters without a newline" "no newline, then _exit()")
printf '%-6s%-38s%-22s%-18s%s\n' case program "write() on terminal" "write() to file" "characters in file"
for c in 1 2 3 4 5; do printf '%-6s%-38s%-22s%-18s%s\n' $c "${text[$c]}" $(grep -c ^write t$c.txt) $(grep -c ^write f$c.txt) $(wc -c < out$c.txt); done
echo; echo "case 1 on the terminal:"; grep ^write t1.txt; echo "case 1 into a file:"; grep ^write f1.txt; echo "case 4 into a file:"; grep ^write f4.txt | cut -c1-12,45-90
