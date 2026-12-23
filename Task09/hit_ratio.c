/* which level costs most, and which better hit ratio is worth more? uses the function of avg_access.c */
#include <stdio.h>
#define main avg_access_main
#include "avg_access.c"
#undef main
static double cap(double x){ return x>1?1:x; }
int main(void){
    double c[3][2]={{.90,.990},{.98,.999},{.99,.9999}};
    printf("%-6s%12s%12s%12s%12s%22s%24s\n","case","cache ns","memory ns","SSD ns","total ns","cache ratio +1 %","memory ratio +0.1 %");
    for(int i=0;i<3;i++){
        double h1=c[i][0],h2=c[i][1],t=avg_access(h1,1,h2,100,1e5);
        double a=avg_access(cap(h1+.01),1,h2,100,1e5),b=avg_access(h1,1,cap(h2+.001),100,1e5);
        printf("%-6c%12.3f%12.3f%12.3f%12.3f%12.3f (-%6.3f)%14.3f (-%6.3f)\n",'A'+i,h1,(1-h1)*h2*100,(1-h1)*(1-h2)*1e5,t,a,t-a,b,t-b);
    }
    printf("case A step by step: ");
    for(double h1=.90;h1<.951;h1+=.01) printf(" cache %.0f %%: %.1f",h1*100,avg_access(h1,1,.99,100,1e5));
    printf("\n                     ");
    for(double h2=.990;h2<.9951;h2+=.001) printf(" memory %.1f %%: %.1f",h2*100,avg_access(.90,1,h2,100,1e5));
    printf("\n"); return 0;
}
