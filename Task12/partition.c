/* driverless train: the drive and brake control shares the computer with passenger information. who guarantees its CPU time?
   every 5 ms the control needs 0.5 ms of CPU time and must be ready before the next 5 ms. 1,000 periods (5 s) per test, run as root */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <sched.h>
#include <signal.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#define PERIOD 5000000L
#define N 1000
struct attr{ uint32_t size,policy; uint64_t flags; int32_t nice; uint32_t prio; uint64_t runtime,deadline,period; };
struct result{ volatile int runs,on_time,failed; double ms[N+1]; } *r;      /* shared with the control process */
static long now(clockid_t c){ struct timespec t; clock_gettime(c,&t); return t.tv_sec*1000000000L+t.tv_nsec; }
static void wait_until(long t){ clock_nanosleep(CLOCK_MONOTONIC,TIMER_ABSTIME,&(struct timespec){t/1000000000,t%1000000000},0); }
static int cmp(const void *a,const void *b){ double x=*(double*)a-*(double*)b; return x<0?-1:x>0; }
static void control(int mode,long start){
    struct sched_param p={.sched_priority=80}; struct attr a={.size=sizeof a,.policy=6,.runtime=1500000,.deadline=PERIOD,.period=PERIOD};   /* 6 = SCHED_DEADLINE */
    if((mode==1&&sched_setscheduler(0,SCHED_FIFO,&p))||(mode==2&&syscall(SYS_sched_setattr,0,&a,0))){ r->failed=1; _exit(1); }
    for(long next=start;next<start+N*PERIOD;){
        wait_until(next);
        long s=now(CLOCK_THREAD_CPUTIME_ID); while(now(CLOCK_THREAD_CPUTIME_ID)-s<500000);
        long took=now(CLOCK_MONOTONIC)-next; r->ms[r->runs++]=took/1e6; if(took<=PERIOD) r->on_time++;
        next+=(took/PERIOD+1)*PERIOD;
    }
    _exit(0);
}
static void test(const char *name,int mode,int wrong_priority){
    int k=2*sysconf(_SC_NPROCESSORS_ONLN); pid_t hog[256]; r->runs=r->on_time=r->failed=0;
    long start=now(CLOCK_MONOTONIC)+300000000L; pid_t c=fork(); if(c==0) control(mode,start);
    for(int i=0;i<k;i++) if((hog[i]=fork())==0){
        struct sched_param p={.sched_priority=99}; if(wrong_priority&&sched_setscheduler(0,SCHED_FIFO,&p)) r->failed=1;
        for(volatile unsigned long x=0;;x++);
    }
    wait_until(start+N*PERIOD);
    for(int i=0;i<k;i++) kill(hog[i],SIGKILL);
    kill(c,SIGKILL); while(wait(0)>0);
    if(r->failed){ printf("%-66s     not possible on this machine\n",name); return; }
    int m=r->runs; qsort(r->ms,m,sizeof*r->ms,cmp);
    printf("%-66s%6d of %d",name,N-r->on_time,N); if(m) printf("%11.2f ms%11.2f ms\n",r->ms[m/2],r->ms[m-1]); else printf("   the control did not run at all\n");
    fflush(stdout);
}
int main(void){
    r=mmap(0,sizeof*r,PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);
    printf("%-66s%14s%14s%14s\n","control and passenger information on one computer","missed","median","worst"); fflush(stdout);
    test("1. one normal scheduler for everything",0,0);
    test("2. control with real-time priority",1,0);
    test("3. as 2, but passenger information got a higher priority by mistake",1,1);
    test("4. time partition: 1.5 ms of every 5 ms reserved, same mistake as 3",2,1);
    return 0;
}
