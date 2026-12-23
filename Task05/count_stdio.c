/* alternative concept: the same counting with fopen() and fgets() of the C library: ./count_stdio FILE */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <time.h>
int main(int argc,char *argv[]){
    if(argc<2) return 1;
    char line[256]; FILE *f=fopen(argv[1],"r");
    if(!f){ perror(argv[1]); return 1; }
    long lines=0,bytes=0; struct timespec s,e;
    clock_gettime(CLOCK_MONOTONIC,&s);
    while(fgets(line,sizeof line,f)){ size_t n=strlen(line); bytes+=n; if(line[n-1]=='\n') lines++; }
    clock_gettime(CLOCK_MONOTONIC,&e);
    printf("fgets() library buffer  lines %7ld  bytes %8ld                  %9.3f ms\n",lines,bytes,(e.tv_sec-s.tv_sec)*1e3+(e.tv_nsec-s.tv_nsec)/1e6);
    fclose(f); return 0;
}
