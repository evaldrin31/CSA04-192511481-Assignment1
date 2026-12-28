#!/bin/bash
# 100,000 write() calls against 100,000 fwrite() calls, output in calls_output.txt
exec > >(tee calls_output.txt) 2>&1
for p in calls lost; do gcc -std=c11 -Wall -Wextra -O2 -o $p $p.c || exit 1; done
echo "$(. /etc/os-release; echo $PRETTY_NAME), Linux $(uname -r), $(date '+%d-%m-%Y %H:%M')"
row(){ for i in $(seq 21); do ./calls $1 out.txt $2 time; done | sort -n | awk '{r[NR]=$1; u+=$2; s+=$3} END{printf "%10.2f ms %9.2f %9.2f", r[int((NR+1)/2)], u/NR, s/NR}'; }
count(){ strace -c -o st.txt -e trace=write ./calls $1 out.txt $2; awk '$NF=="write"{print $4}' st.txt; }
echo; echo "== 1. 100,000 records of 16 bytes (median of 21 runs, user and sys: mean)"
printf '%-34s%13s%10s%10s%14s\n' method real "user ms" "sys ms" "write calls"
for m in "write write(), no buffer" "unbuffered fwrite(), buffer switched off" "fwrite fwrite(), 4 KB buffer" "big fwrite(), 64 KB buffer"; do
  printf '%-34s%s%14s\n' "${m#* }" "$(row ${m%% *} 16)" "$(count ${m%% *} 16)"; done
echo; echo "== 2. strace -c for write() and for fwrite()"
for m in write fwrite; do strace -c -o st.txt ./calls $m out_$m.txt 16; sed -n '1,3p;$p' st.txt; done
cmp out_write.txt out_fwrite.txt && echo "both files are equal: $(stat -c %s out_write.txt) bytes"
echo; echo "== 3. other record sizes, 100,000 calls each"
printf '%10s%16s%16s%14s%14s\n' "record" "write()" "fwrite()" "calls write" "calls fwrite"
for s in 1 16 128 1024 4096; do w=$(row write $s | awk '{print $1}'); f=$(row fwrite $s | awk '{print $1}'); printf '%8d B%13s ms%13s ms%14s%14s\n' $s $w $f $(count write $s) $(count fwrite $s); done
echo; echo "== 4. the program stops suddenly after 100 records (1,600 bytes)"
for m in write fwrite flush; do ./lost $m l.txt; printf '%-34s%5d bytes in the file\n' "$(case $m in write) echo 'write()';; fwrite) echo 'fwrite()';; *) echo 'fwrite() and fflush()';; esac)" $(stat -c %s l.txt); done
rm -f calls lost out.txt out_write.txt out_fwrite.txt l.txt st.txt
