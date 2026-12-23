/* the same mechanism with different policies: 1. CPU scheduling   2. memory protection */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sched.h>
#include <signal.h>
#include <setjmp.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>
/* two processes want the same CPU for one second, the policy decides who gets how much of it */
static void share(const char *policy,int nice_a,int nice_b,int fifo_a){
    pid_t p[2]; int go[2]; if(pipe(go)) return;
    for(int k=0;k<2;k++) if((p[k]=fork())==0){
        cpu_set_t c; CPU_ZERO(&c); CPU_SET(0,&c); sched_setaffinity(0,sizeof c,&c);
        setpriority(PRIO_PROCESS,0,k?nice_b:nice_a);
        struct sched_param s={.sched_priority=50};
        if(k==0&&fifo_a&&sched_setscheduler(0,SCHED_FIFO,&s)) _exit(9);
        char x; close(go[1]); if(read(go[0],&x,1)<0) _exit(1);
        for(volatile unsigned long i=0;;i++);
    }
    close(go[0]); usleep(100000); close(go[1]); usleep(1000000);
    double t[2]; int denied=0;
    for(int k=0;k<2;k++){ struct rusage r; int st; kill(p[k],SIGKILL); wait4(p[k],&st,0,&r); if(WIFEXITED(st)&&WEXITSTATUS(st)==9) denied=1; t[k]=r.ru_utime.tv_sec+r.ru_utime.tv_usec/1e6; }
    if(denied) printf("  %-44s needs root\n",policy);
    else printf("  %-44s A %5.1f %%   B %5.1f %%\n",policy,100*t[0]/(t[0]+t[1]),100*t[1]/(t[0]+t[1]));
    fflush(stdout);
}
static sigjmp_buf back;
static void fault(int s){ (void)s; siglongjmp(back,1); }
static void rights(const char *policy,char *page,int prot){
    mprotect(page,4096,prot); char line[200],r[5]=""; unsigned long a; FILE *f=fopen("/proc/self/maps","r");
    while(fgets(line,sizeof line,f)) if(sscanf(line,"%lx-%*x %4s",&a,r)==2&&a==(unsigned long)page) break;
    fclose(f);
    volatile int rd=0,wr=0; volatile char v,*p=page;
    if(!sigsetjmp(back,1)){ v=p[0]; rd=1; }
    if(!sigsetjmp(back,1)){ p[0]=1; wr=1; }
    (void)v; printf("  %-44s page rights %s   read %s   write %s\n",policy,r,rd?"allowed":"stopped",wr?"allowed":"stopped");
}
int main(void){
    printf("1. mechanism: timer interrupt and context switch, policy: who runs how long\n"); fflush(stdout);
    share("equal priority",0,0,0); share("A normal, B lower priority (nice 10)",0,10,0); share("A real-time priority (SCHED_FIFO)",0,0,1);
    printf("2. mechanism: rights in the page table, policy: who may read and write\n");
    struct sigaction s; memset(&s,0,sizeof s); s.sa_handler=fault; sigaction(SIGSEGV,&s,0);
    char *page=mmap(0,8192,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0); munmap(page+4096,4096);
    rights("own data of the brake program",page,PROT_READ|PROT_WRITE); rights("speed limits, read only",page,PROT_READ); rights("card data of another program",page,PROT_NONE);
    return 0;
}
