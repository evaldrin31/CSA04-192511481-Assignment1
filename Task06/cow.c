/* copy-on-write: how much memory is really copied after fork()? the parent holds 256 MB */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#define MB 256
static void show(const char *when){
    char line[200]; long shared=0,priv=0,v; FILE *f=fopen("/proc/self/smaps_rollup","r");
    while(f&&fgets(line,sizeof line,f)){ if(sscanf(line,"Shared_Dirty: %ld",&v)==1) shared+=v; if(sscanf(line,"Private_Dirty: %ld",&v)==1) priv+=v; }
    if(f) fclose(f);
    printf("%-46s shared with the parent %6.1f MB   own copy %6.1f MB\n",when,shared/1024.0,priv/1024.0); fflush(stdout);
}
int main(void){
    size_t n=(size_t)MB<<20; char *m=aligned_alloc(4096,n); memset(m,1,n);
    printf("parent holds %d MB\n",MB); fflush(stdout);
    if(fork()==0){
        show("child after fork()");
        long s=0; for(size_t i=0;i<n;i+=4096) s+=m[i];
        show("child after reading everything");
        for(size_t i=0;i<n/10;i+=4096) m[i]=2;
        show("child after writing to 10% of the pages");
        execlp("sh","sh","-c","awk '/Shared_Dirty|Private_Dirty/{s+=$2} END{printf \"child after exec(): %.1f MB in use, the memory of the parent is gone\\n\",s/1024}' /proc/self/smaps_rollup",(char*)0);
        _exit(s!=0);
    }
    wait(0); return 0;
}
