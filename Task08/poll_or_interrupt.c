/* brake sensor: polling every 5 ms, busy polling, or waiting for the event (interrupt-driven). ./poll_or_interrupt EVENTS */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdatomic.h>
#include <pthread.h>
#include <sched.h>
#include <time.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/eventfd.h>
#include <sys/resource.h>
static atomic_long hazard; static atomic_int stop; static int efd,mode; static double *delay; static int seen; static double cpu;
static long now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec*1000000000L+t.tv_nsec; }
static void rest(long ns){ nanosleep(&(struct timespec){ns/1000000000,ns%1000000000},0); }
static void check(void){ long t=atomic_exchange(&hazard,0); if(t) delay[seen++]=(now()-t)/1e3; }
static void *unit(void *x){
    struct sched_param p={.sched_priority=80}; pthread_setschedparam(pthread_self(),SCHED_FIFO,&p);
    struct timespec next; clock_gettime(CLOCK_MONOTONIC,&next); uint64_t v;
    while(!atomic_load(&stop)){
        if(mode==0){ next.tv_nsec+=5000000; if(next.tv_nsec>=1000000000){ next.tv_nsec-=1000000000; next.tv_sec++; } clock_nanosleep(CLOCK_MONOTONIC,TIMER_ABSTIME,&next,0); check(); }
        if(mode==1) check();
        if(mode==2){ if(read(efd,&v,8)==8) check(); }
    }
    struct rusage r; getrusage(RUSAGE_THREAD,&r); cpu=r.ru_utime.tv_sec+r.ru_stime.tv_sec+(r.ru_utime.tv_usec+r.ru_stime.tv_usec)/1e6;
    return x;
}
static int cmp(const void *a,const void *b){ double x=*(double*)a-*(double*)b; return x<0?-1:x>0; }
int main(int argc,char *argv[]){
    int n=argc>1?atoi(argv[1]):400; const char *name[]={"polling every 5 ms","polling all the time","waiting for the event"};
    printf("%d hazard signals at random moments\n%-24s%14s%14s%14s%18s\n",n,"method","average","99 of 100","worst","CPU time used");
    for(mode=0;mode<3;mode++){
        delay=calloc(n+1,sizeof*delay); seen=0; atomic_store(&stop,0); atomic_store(&hazard,0); efd=eventfd(0,0); srand(7);
        pthread_t t; pthread_create(&t,0,unit,0); rest(50000000); long s=now();
        for(int i=0;i<n;i++){ rest(6000000+rand()%7000000); atomic_store(&hazard,now()); uint64_t one=1; if(mode==2&&write(efd,&one,8)<0) perror("write"); }
        rest(20000000); double sec=(now()-s)/1e9; atomic_store(&stop,1); uint64_t one=1; if(write(efd,&one,8)<0) perror("write"); pthread_join(t,0);
        qsort(delay,seen,sizeof*delay,cmp); double sum=0; for(int i=0;i<seen;i++) sum+=delay[i];
        printf("%-24s%11.1f us%11.1f us%11.1f us%16.3f %%\n",name[mode],sum/seen,delay[seen*99/100],delay[seen-1],100*cpu/sec); fflush(stdout); free(delay); close(efd);
    }
    return 0;
}
