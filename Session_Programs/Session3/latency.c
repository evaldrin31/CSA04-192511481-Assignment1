/* measures the time of one memory access for data sets of different size */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void){
    for(size_t kb=4;kb<=262144;kb*=2){
        size_t n=kb*1024/64; void **p=aligned_alloc(4096,n*64); size_t *o=malloc(n*sizeof*o);
        for(size_t i=0;i<n;i++) o[i]=i;
        for(size_t i=n-1;i>0;i--){ size_t j=(((size_t)rand()<<31)^rand())%i,t=o[i]; o[i]=o[j]; o[j]=t; }
        for(size_t i=0;i<n;i++) p[o[i]*8]=&p[o[(i+1)%n]*8];
        void **q=p; size_t loops=20000000; if(kb>16384) loops=8000000;
        for(size_t i=0;i<n;i++) q=*q;
        double best=1e9;
        for(int r=0;r<3;r++){
            struct timespec a,b; clock_gettime(CLOCK_MONOTONIC,&a);
            for(size_t i=0;i<loops;i++) q=*q;
            clock_gettime(CLOCK_MONOTONIC,&b);
            double t=((b.tv_sec-a.tv_sec)*1e9+(b.tv_nsec-a.tv_nsec))/loops; if(t<best) best=t;
        }
        printf("%zu %.2f %d\n",kb,best,q==NULL); fflush(stdout); free(p); free(o);
    }
}
