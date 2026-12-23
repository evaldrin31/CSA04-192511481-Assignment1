/* time to start and finish 1,000 commands (/bin/true) with fork+exec, posix_spawn and threads
   ./start_1000 MEGABYTES_USED_BY_THE_SHELL [huge]    without "huge" the memory consists of 4 KB pages */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <spawn.h>
#include <pthread.h>
#include <time.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <sys/mman.h>
#define N 1000
extern char **environ;
static char *cmd[]={"/bin/true",0};
static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec*1e3+t.tv_nsec/1e6; }
static long faults(void){ struct rusage r; getrusage(RUSAGE_SELF,&r); return r.ru_minflt; }
static void *work(void *x){ return x; }     /* a thread cannot run another program, it can only run a function */
static void by_fork(void){ pid_t p=fork(); if(p==0){ execve(cmd[0],cmd,environ); _exit(127); } waitpid(p,0,0); }
static void by_spawn(void){ pid_t p; if(posix_spawn(&p,cmd[0],0,0,cmd,environ)==0) waitpid(p,0,0); }
static void by_thread(void){ pthread_t t; if(pthread_create(&t,0,work,0)==0) pthread_join(t,0); }
static void by_fork_only(void){ pid_t p=fork(); if(p==0) _exit(0); waitpid(p,0,0); }
int main(int argc,char *argv[]){
    size_t mb=argc>1?strtoul(argv[1],0,10):0; char *m=mb?aligned_alloc(2<<20,mb<<20):0;
    if(m){ madvise(m,mb<<20,argc>2?MADV_HUGEPAGE:MADV_NOHUGEPAGE); memset(m,1,mb<<20); }
    struct { const char *name; void (*f)(void); } T[]={{"fork() + exec()",by_fork},{"posix_spawn()",by_spawn},{"fork() without exec",by_fork_only},{"thread, no new program",by_thread}};
    printf("shell uses %zu MB%s\n",mb,!mb?"":argc>2?" in huge pages (2 MB)":" in 4 KB pages");
    for(int i=0;i<4;i++){
        for(int k=0;k<20;k++) T[i].f();
        long f=faults(); double t=now(); for(int k=0;k<N;k++) T[i].f(); t=now()-t;
        printf("  %-24s %8.1f ms for %d   %7.3f ms each   %4ld page faults of the shell each\n",T[i].name,t,N,t/N,(faults()-f)/N);
    }
    free(m); return 0;
}
