/* when does printf() reach write()? run under strace: ./printf_cases <case> */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc,char *argv[]){
    int c=argc>1?atoi(argv[1]):1;
    if(c==1){ printf("one\n"); printf("two\n"); printf("three\n"); }              /* newline each time */
    if(c==2){ printf("one "); printf("two "); printf("three"); }                  /* no newline */
    if(c==3){ printf("one "); fflush(stdout); printf("two "); fflush(stdout); printf("three"); }
    if(c==4){ for(int i=0;i<1000;i++) printf("0123456789"); }                     /* 10,000 characters */
    if(c==5){ printf("lost"); _exit(0); }                                         /* ends without emptying the buffer */
    return 0;
}
