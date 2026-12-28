/* reads 4 KB blocks from the buffer cache and from the disk, and counts how often the process had to wait */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <sys/resource.h>
#define BLOCKS 2000
static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec*1e6+t.tv_nsec/1e3; }
static void test(const char *name,int flags){
    int fd=open("blocks.dat",O_RDONLY|flags);
    if(fd<0){ perror("open"); return; }
    char *buf; if(posix_memalign((void**)&buf,4096,4096)) return;
    if(!flags) for(int i=0;i<BLOCKS;i++) if(pread(fd,buf,4096,(off_t)i*4096)<0) perror("pread");   /* fill the cache */
    struct rusage a,b; getrusage(RUSAGE_SELF,&a); double t=now();
    for(int i=0;i<BLOCKS;i++) if(pread(fd,buf,4096,(off_t)((i*1237L)%BLOCKS)*4096)!=4096) perror("pread");
    t=now()-t; getrusage(RUSAGE_SELF,&b);
    printf("%-22s %8.2f us per read   process had to wait %ld times in %d reads\n",name,t/BLOCKS,b.ru_nvcsw-a.ru_nvcsw,BLOCKS);
    close(fd); free(buf);
}
int main(void){
    char *z=malloc(4096); for(int i=0;i<4096;i++) z[i]=i;
    int fd=open("blocks.dat",O_WRONLY|O_CREAT|O_TRUNC,0644);
    for(int i=0;i<BLOCKS;i++) if(write(fd,z,4096)!=4096) return 1;
    fsync(fd); close(fd);
    test("from the buffer cache",0);
    test("from the disk",O_DIRECT);
    unlink("blocks.dat"); return 0;
}
