/* paging: two programs use the same address for different data */
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/uio.h>
#include <sys/prctl.h>
#define ADDR ((char*)0x500000000000UL)
static unsigned long frame(void *a){      /* physical page, only root can see it */
    unsigned long v=0; int f=open("/proc/self/pagemap",O_RDONLY); if(f<0||pread(f,&v,8,(unsigned long)a/4096*8)!=8) v=0; if(f>=0) close(f); return v&((1UL<<55)-1);
}
static void program(const char *name,const char *data){
    char *m=mmap(ADDR,4096,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED,-1,0); strcpy(m,data); usleep(100000);
    unsigned long f=frame(m); printf("%-22s address %p holds \"%s\", ",name,(void*)m,m);
    if(f) printf("physical page %#lx\n",f); else printf("physical page: only root may see it\n");
    fflush(stdout);
}
int main(void){
    pid_t card=fork(); if(card==0){ prctl(PR_SET_DUMPABLE,0); program("card-payment program","card 4111 1111 1111 1111"); sleep(1); _exit(0); }
    pid_t ad=fork(); if(ad==0){
        program("advertising program","next train 10:42"); if(getuid()==0&&setuid(65534)) _exit(1);
        char buf[32]=""; struct iovec l={buf,24},r={ADDR,24}; ssize_t n=process_vm_readv(card,&l,1,&r,1,0);
        printf("advertising program    asks the OS for the memory of the card program: %s\n",n<0?strerror(errno):buf); fflush(stdout); _exit(0);
    }
    while(wait(0)>0);
    return 0;
}
