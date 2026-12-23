/* driverless train: one computer, two computers that are compared, and a vote of 2 out of 3. simulation with assumed faults:
   in every cycle each computer gives a wrong brake decision with probability P, independent of the others. ./voter MILLION_CYCLES */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static uint64_t x=88172645463325252ULL;
static uint32_t rnd(void){ x^=x<<13; x^=x>>7; x^=x<<17; return x>>32; }
static int vote(int a,int b,int c){ return (a&b)|(a&c)|(b&c); }
int main(int argc,char *argv[]){
    long n=1000000L*(argc>1?atoi(argv[1]):100),wrong1=0,wrong2=0,stop2=0,wrong3=0; double P=.001; uint32_t limit=P*4294967296.0;
    for(long i=0;i<n;i++){
        int right=rnd()&1,a=right^(rnd()<limit),b=right^(rnd()<limit),c=right^(rnd()<limit);
        wrong1+=a!=right;
        if(a!=b) stop2++; else wrong2+=a!=right;
        wrong3+=vote(a,b,c)!=right;
    }
    printf("%ld million cycles, each computer is wrong in 1 of 1,000 cycles\n%-32s%18s%16s%24s\n",n/1000000,"design","wrong decisions","safety stops","calculated wrong");
    printf("%-32s%18ld%16d%24.0f\n","1 computer",wrong1,0,P*n); printf("%-32s%18ld%16ld%24.0f\n","2 computers, must be equal",wrong2,stop2,P*P*n); printf("%-32s%18ld%16d%24.0f\n","3 computers, 2 out of 3",wrong3,0,(3*P*P-2*P*P*P)*n);
    double A=.999,q[3]={A,A*A,3*A*A-2*A*A*A}; const char *d[]={"1 computer","2 computers, both needed","3 computers, 2 needed"};
    printf("each computer works %.1f %% of the time\n",A*100);
    for(int i=0;i<3;i++) printf("%-32sworks %.4f %% of the time, %7.1f minutes per train and year without service\n",d[i],q[i]*100,(1-q[i])*525600);
    return 0;
}
