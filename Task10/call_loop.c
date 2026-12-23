/* one million calls of getpid(), of an ordinary function, or of the clock. ./call_loop getpid|function|clock|clock_syscall|nothing [MILLIONS] */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/syscall.h>
static pid_t saved;
__attribute__((noinline)) static pid_t own_getpid(void){ __asm__ volatile(""); return saved; }   /* the answer is already in user space */
int main(int argc,char *argv[]){
    const char *m=argc>1?argv[1]:"getpid"; long s=0,N=1000000L*(argc>2?atoi(argv[2]):1); struct timespec t; saved=getpid();
    if(!strcmp(m,"getpid")) for(long i=0;i<N;i++) s+=getpid();
    if(!strcmp(m,"function")) for(long i=0;i<N;i++) s+=own_getpid();
    if(!strcmp(m,"clock")) for(long i=0;i<N;i++){ clock_gettime(CLOCK_MONOTONIC,&t); s+=t.tv_nsec; }
    if(!strcmp(m,"clock_syscall")) for(long i=0;i<N;i++){ syscall(SYS_clock_gettime,CLOCK_MONOTONIC,&t); s+=t.tv_nsec; }
    return s==1;
}
