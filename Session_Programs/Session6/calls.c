/* 100,000 records written with one method:  ./calls write|fwrite|unbuffered|big FILE SIZE [time] */
#define _DEFAULT_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <time.h>
#include <unistd.h>
#define CALLS 100000
static char big[65536],rec[65536];
int main(int argc,char *argv[]){
    if(argc<4) return 2;
    size_t n=atoi(argv[3]); struct timespec a,b; struct rusage u;
    for(size_t i=0;i<n;i++) rec[i]="gate 07 opened \n"[i%16];
    clock_gettime(CLOCK_MONOTONIC,&a);
    if(!strcmp(argv[1],"write")){
        int fd=open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0644); if(fd<0){ perror(argv[2]); return 1; }
        for(int i=0;i<CALLS;i++) if(write(fd,rec,n)!=(ssize_t)n){ perror("write"); return 1; }
        if(close(fd)<0){ perror("close"); return 1; }
    } else {
        FILE *f=fopen(argv[2],"w"); if(!f){ perror(argv[2]); return 1; }
        if(!strcmp(argv[1],"unbuffered")) setvbuf(f,NULL,_IONBF,0);
        if(!strcmp(argv[1],"big")) setvbuf(f,big,_IOFBF,sizeof big);
        for(int i=0;i<CALLS;i++) if(fwrite(rec,1,n,f)!=n){ perror("fwrite"); return 1; }
        if(fclose(f)){ perror("fclose"); return 1; }
    }
    clock_gettime(CLOCK_MONOTONIC,&b); getrusage(RUSAGE_SELF,&u);
    if(argc>4) printf("%.3f %.3f %.3f\n",(b.tv_sec-a.tv_sec)*1e3+(b.tv_nsec-a.tv_nsec)/1e6,u.ru_utime.tv_sec*1e3+u.ru_utime.tv_usec/1e3,u.ru_stime.tv_sec*1e3+u.ru_stime.tv_usec/1e3);
    return 0;
}
