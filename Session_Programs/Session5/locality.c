/* the same sum over a 4096 x 4096 matrix, by rows and by columns: time and hit ratio of a simulated 48 KB cache */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 4096
static int a[N][N];
static long tag[64][12],used[64][12],tick;
static int hit(long addr){                       /* 64 sets, 12 ways, lines of 64 bytes, least recently used line leaves */
    long line=addr/64; int s=line%64,old=0;
    for(int w=0;w<12;w++){ if(tag[s][w]==line+1){ used[s][w]=++tick; return 1; } if(used[s][w]<used[s][old]) old=w; }
    tag[s][old]=line+1; used[s][old]=++tick; return 0;
}
static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec*1e3+t.tv_nsec/1e6; }
static int cmp(const void *x,const void *y){ double d=*(double*)x-*(double*)y; return d<0?-1:d>0; }
int main(void){
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) a[i][j]=(i+j)%7;
    printf("sum of a %d x %d matrix (64 MB)\n%-12s%12s%14s%16s%12s\n",N,N,"order","time","per element","cache hits","sum");
    for(int byrow=1;byrow>=0;byrow--){
        double t[7]; long s=0,h=0;
        for(int r=0;r<7;r++){
            double t0=now(); volatile long keep; s=0;
            if(byrow){ for(int i=0;i<N;i++) for(int j=0;j<N;j++) s+=a[i][j]; }
            else for(int j=0;j<N;j++) for(int i=0;i<N;i++) s+=a[i][j];
            keep=s; (void)keep; t[r]=now()-t0;
        }
        qsort(t,7,sizeof *t,cmp);
        for(int x=0;x<N;x++) for(int y=0;y<N;y++) h+=byrow?hit((x*(long)N+y)*4):hit((y*(long)N+x)*4);
        printf("%-12s%9.1f ms%11.2f ns%14.2f %%%12ld\n",byrow?"by rows":"by columns",t[3],t[3]*1e6/N/N,100.0*h/N/N,s);
    }
    return 0;
}
