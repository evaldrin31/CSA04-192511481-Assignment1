/* creates 1,000 processes with fork() and waits for each of them */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>
int main(void){
    struct timespec a,b; clock_gettime(CLOCK_MONOTONIC,&a);
    for(int i=0;i<1000;i++){ pid_t p=fork(); if(p<0) return 1; if(p==0) _exit(0); waitpid(p,0,0); }
    clock_gettime(CLOCK_MONOTONIC,&b); double ms=(b.tv_sec-a.tv_sec)*1e3+(b.tv_nsec-a.tv_nsec)/1e6;
    printf("1000 processes created and collected in %.1f ms, %.1f us each\n",ms,ms); return 0;
}
