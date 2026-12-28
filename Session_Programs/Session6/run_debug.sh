#!/bin/bash
# the faulty program and the corrected one with the same files, output in debug_output.txt
exec > >(tee debug_output.txt) 2>&1
echo "$(. /etc/os-release; echo $PRETTY_NAME), Linux $(uname -r), $(date '+%d-%m-%Y %H:%M')"
for p in buggy fixed; do echo "\$ gcc -Wall -O2 -o $p $p.c"; gcc -Wall -O2 -o $p $p.c 2>&1 | grep warning; done
mkdir -p many; echo "platform 3, train 12" > a.txt; echo "platform 1, train 40" > b.txt; : > empty.txt; rm -f missing.txt
for i in $(seq 2000); do echo "file $i" > many/$i; done
for p in buggy fixed; do echo; echo "\$ ./$p a.txt missing.txt b.txt empty.txt ."; stdbuf -o0 ./$p a.txt missing.txt b.txt empty.txt .; e=$?; [ $p = fixed ] && echo; echo "exit status $e"; done
echo; echo "2,000 files, limit $(ulimit -n) open files for each process"
for p in buggy fixed; do
  ./$p $(seq -f many/%g 2000) 2>/dev/null | awk -v p=$p -F': ' '{split($1,q,"/"); if($2!="file " q[2]){ if(!w) f=q[2]; w++ }} END{printf "%-6s %4d of %d lines show wrong data", p, w, NR; if(w) printf ", the first one is file %d", f; print ""}'
  strace -c -o st.txt -e trace=openat,close ./$p $(seq -f many/%g 2000) >/dev/null 2>&1; awk -v p=$p '$NF=="openat"{o=$4; if(NF==6) x=$5} $NF=="close"{c=$4} END{printf "%-6s openat() %d times, %d of them failed, close() %d times\n", p, o, x, c}' st.txt
done
rm -rf many a.txt b.txt empty.txt st.txt buggy fixed
