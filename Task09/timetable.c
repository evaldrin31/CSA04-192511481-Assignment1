/* effect of caching on timetable look-ups: 128 MB of departures (64 bytes each), read from the SSD, the page cache, the memory and the CPU cache */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
typedef struct{ int line,station,train,minute; char text[48]; } dep;
#define N (128L*1024*1024/64)
static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec*1e9+t.tv_nsec; }
static unsigned long x=88172645463325252UL; static long rnd(long n){ x^=x<<13; x^=x>>7; x^=x<<17; return (long)(x%(unsigned long)n); }
static double base; static void out(const char *w,double ns){ if(!base) base=ns; printf("%-52s%12.1f ns%14.0f look-ups/s%12.0f x\n",w,ns,1e9/ns,base/ns); }
int main(void){
    dep *t=aligned_alloc(4096,N*sizeof*t); if(!t) return 1; long sum=0;
    for(long i=0;i<N;i++){ t[i]=(dep){.line=i%3,.station=i%45,.train=i%130,.minute=i%1440}; snprintf(t[i].text,48,"line %ld station %ld",i%3+1,i%45+1); }
    int f=open("timetable.dat",O_RDWR|O_CREAT|O_TRUNC,0644); for(long o=0;o<N*64;o+=1<<20) if(write(f,(char*)t+o,1<<20)!=1<<20) return 1;
    fsync(f); int d=open("timetable.dat",O_RDONLY|O_DIRECT); char *b=aligned_alloc(4096,4096); dep r; double s;
    int k=5000; s=now(); for(int i=0;i<k;i++){ long j=rnd(N); if(pread(d,b,4096,j*64/4096*4096)!=4096) return 1; sum+=((dep*)(b+j*64%4096))->minute; } out("record read from the SSD every time",(now()-s)/k);
    k=2000000; s=now(); for(int i=0;i<k;i++){ if(pread(f,&r,64,rnd(N)*64)!=64) return 1; sum+=r.minute; } out("file in the page cache of the OS (system call)",(now()-s)/k);
    long j=0; k=5000000; s=now(); for(int i=0;i<k;i++){ j=(rnd(N)+t[j].minute)%N; sum+=t[j].minute; } out("table in the memory of the program",(now()-s)/k);
    long hot=256; k=50000000; s=now(); for(int i=0;i<k;i++){ j=(rnd(hot)+t[j%hot].minute)%hot; sum+=t[j].minute; } out("the next 256 departures, all in the CPU cache",(now()-s)/k);
    unlink("timetable.dat");
    return sum==42;
}
