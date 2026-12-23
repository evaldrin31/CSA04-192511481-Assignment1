/* the same counting for any file and any buffer size: ./count_read FILE BUFFER_BYTES */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
int main(int argc,char *argv[]){
    if(argc<3) return 1;
    size_t b=strtoul(argv[2],0,10); char *buf=malloc(b); int fd=open(argv[1],O_RDONLY);
    if(fd<0||!buf){ perror(argv[1]); return 1; }
    long lines=0,bytes=0,calls=0; ssize_t n; struct timespec s,e;
    clock_gettime(CLOCK_MONOTONIC,&s);
    do{
        n=read(fd,buf,b); calls++;
        for(ssize_t i=0;i<n;i++) if(buf[i]=='\n') lines++;
        if(n>0) bytes+=n;
    }while(n>0);
    clock_gettime(CLOCK_MONOTONIC,&e);
    printf("read()  buffer %6zu  lines %7ld  bytes %8ld  calls %8ld  %9.3f ms\n",b,lines,bytes,calls,(e.tv_sec-s.tv_sec)*1e3+(e.tv_nsec-s.tv_nsec)/1e6);
    return 0;
}
