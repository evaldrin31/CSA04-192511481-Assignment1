#!/bin/bash
# which of the five categories do everyday commands use? counted with strace -c
FILE="open openat read write close stat fstat newfstatat statx lstat lseek access faccessat faccessat2 pread64 getdents64 readlink readlinkat chmod fchmodat rename renameat2 unlink unlinkat getcwd fcntl fadvise64 dup2 dup dup3 statfs mkdir umask copy_file_range utimensat ftruncate lgetxattr listxattr"
PROC="fork vfork clone clone3 execve wait4 waitid exit exit_group kill rt_sigaction rt_sigprocmask rt_sigreturn arch_prctl prctl set_tid_address set_robust_list rseq brk mprotect munmap futex sigaltstack"
INFO="getpid getppid getuid geteuid getgid getegid getpgrp gettid uname sysinfo clock_gettime clock_nanosleep prlimit64 getrlimit getrandom time setpgid getpgid getgroups getresuid getresgid sched_getaffinity"
COMM="pipe pipe2 socket connect bind sendto recvfrom sendmsg recvmsg mmap poll shmget ppoll getpeername"
touch notes.txt
printf '%-26s%9s%7s%8s%13s%15s%7s\n' command process file device information communication other
for c in "true" "cat notes.txt" "cp notes.txt b.txt" "ls -l" "date" "bash -c 'ls | wc -l'"; do
  eval "strace -f -c -o st.txt $c" > /dev/null
  awk -v c="$c" -v F="$FILE" -v P="$PROC" -v I="$INFO" -v C="$COMM" 'BEGIN{split(F,a," ");for(i in a)k[a[i]]="f";split(P,a," ");for(i in a)k[a[i]]="p";split(I,a," ");for(i in a)k[a[i]]="i";split(C,a," ");for(i in a)k[a[i]]="c";k["ioctl"]="d"}
  $1 ~ /^[0-9.]+$/ && $NF!="total"{if($NF in k) n[k[$NF]]+=$4; else {n["o"]+=$4; o=o" "$NF}} END{printf "%-26s%9d%7d%8d%13d%15d%7d%s\n",c,n["p"],n["f"],n["d"],n["i"],n["c"],n["o"],o}' st.txt
done
rm -f notes.txt b.txt st.txt
