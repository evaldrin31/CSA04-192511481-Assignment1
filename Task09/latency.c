/* time of one random memory access for data sets of different size: shows the levels of the memory hierarchy */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/mman.h>
int main(void){
    printf("%12s%14s\n","data set","ns per access");
    for(size_t kb=16;kb<=262144;kb*=4){
        size_t n=kb*1024/64; void **p=aligned_alloc(2<<20,(n*64+(2<<20)-1)/(2<<20)*(2<<20)); size_t *o=malloc(n*sizeof*o); if(!p||!o) return 1;
        madvise(p,n*64,MADV_HUGEPAGE);
        for(size_t i=0;i<n;i++) o[i]=i;
        for(size_t i=n-1;i>0;i--){ size_t j=(((size_t)rand()<<31)^(size_t)rand())%i,t=o[i]; o[i]=o[j]; o[j]=t; }
        for(size_t i=0;i<n;i++) p[o[i]*8]=&p[o[(i+1)%n]*8];
        void **q=p; size_t loops=kb>16384?10000000:20000000; double best=1e9;
        for(size_t i=0;i<n;i++) q=*q;
        for(int r=0;r<3;r++){
            struct timespec a,b; clock_gettime(CLOCK_MONOTONIC,&a);
            for(size_t i=0;i<loops;i++) q=*q;
            clock_gettime(CLOCK_MONOTONIC,&b);
            double t=((b.tv_sec-a.tv_sec)*1e9+(b.tv_nsec-a.tv_nsec))/loops; if(t<best) best=t;
        }
        if(kb<1024) printf("%9zu KB",kb); else printf("%9zu MB",kb/1024);
        printf("%14.1f%s\n",best,q?"":" "); fflush(stdout); free(p); free(o);
    }
    return 0;
}
