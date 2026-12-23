#!/bin/bash
# Task 6: compiles and runs everything, the output is saved in output.txt
exec > >(tee output.txt) 2>&1
echo "$(. /etc/os-release; echo $PRETTY_NAME), Linux $(uname -r), $(gcc --version | head -1), $(date '+%d-%m-%Y %H:%M')"
F="-std=c11 -Wall -Wextra -O2"
for p in run_jobs zombies orphan flush_demo start_1000 cow isolation; do gcc $F -pthread -o $p $p.c || exit 1; done
echo; echo "== 1. completed program: gcc $F -o run_jobs run_jobs.c"
./run_jobs
echo; echo "== 2. the same program under strace: fork, exec, exit and wait"
strace -f -e trace=clone,execve,exit_group,wait4,tgkill -o s.txt ./run_jobs > /dev/null; grep -v 'ENOENT\|--- SIGCHLD\|"./run_jobs"' s.txt | sed 's/child_stack=NULL, flags=CLONE_CHILD_CLEARTID|CLONE_CHILD_SETTID|SIGCHLD, child_tidptr=0x[0-9a-f]*/.../; s/, 0x[0-9a-f]* .*vars \*\//, .../' | cut -c1-110
echo; echo "== 3. zombies: ps from a second process while the parent sleeps"
./zombies 3 & Z=$!; sleep 1; ps -o pid,ppid,stat,cmd -p $Z --ppid $Z; C=$(ps -o pid= --ppid $Z | tr -s ' \n' ' ' | sed 's/^ //; s/ $//; s/ /,/g'); wait $Z
echo "right after the end of the parent, the zombies belong to process 1:"; ps -o pid,ppid,stat,cmd -p $C
for t in $(seq 1 100); do [ -z "$(ps -o pid= -p $C)" ] && break; sleep .1; done; echo "$(ps -o pid= -p $C | wc -l) of 3 zombies left after at most 10 s, process 1 has collected their exit status"
echo; echo "== 4. orphan"
./orphan; sleep .5
echo; echo "== 5. fflush(stdout) before fork(), output goes into a file"
./flush_demo 0 > f0.txt; ./flush_demo 1 > f1.txt; echo "child ends with exit(): without fflush $(wc -l < f0.txt) lines, with fflush $(wc -l < f1.txt) line"
sed '/fflush/d' run_jobs.c > nf.c; gcc $F -o nf nf.c; ./nf > f2.txt; echo "run_jobs.c without fflush: $(wc -l < f2.txt) lines for 3 jobs (its children end with exec, _exit or a signal, which never empty the buffer)"
echo; echo "== 6. how a shell gets the exit status"
sh -c 'true; echo "true -> $?"; sh -c "exit 7"; echo "exit 7 -> $?"; sh -c "kill -9 \$\$"; echo "killed by signal 9 -> $? (128 + 9)"; nosuchprogram; echo "not found -> $?"' 2>&1 | grep -v "not found$"
echo; echo "== 7. time to start 1,000 commands"
./start_1000 0; ./start_1000 512; ./start_1000 512 huge
echo; echo "== 8. copy-on-write"
./cow
echo; echo "== 9. isolation"
./isolation process; ./isolation thread; echo "exit status of the program with threads: $? (128 + 11 = SIGSEGV)"
rm -f run_jobs zombies orphan flush_demo start_1000 cow isolation s.txt nf nf.c f0.txt f1.txt f2.txt
