/* one of three commands makes an invalid memory access: what happens to the others and to the shell? ./isolation process|thread */
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <sys/wait.h>
static void command(int k){
    usleep(50000*(k+1));
    if(k==1){ volatile int *bad=0; *bad=1; }
    printf("  command %d finished\n",k+1); fflush(stdout);
}
static void *th(void *x){ command((int)(long)x); return 0; }
int main(int argc,char *argv[]){
    int threads=argc>1&&!strcmp(argv[1],"thread");
    printf("three commands as %s\n",threads?"threads of the shell":"processes"); fflush(stdout);
    if(threads){ pthread_t t[3]; for(long k=0;k<3;k++) pthread_create(&t[k],0,th,(void*)k); for(int k=0;k<3;k++) pthread_join(t[k],0); }
    else{
        pid_t p[3]; for(int k=0;k<3;k++) if((p[k]=fork())==0){ command(k); _exit(0); }
        for(int k=0;k<3;k++){ int s; waitpid(p[k],&s,0); if(WIFSIGNALED(s)) printf("  command %d killed by signal %d (%s)\n",k+1,WTERMSIG(s),strsignal(WTERMSIG(s))); }
    }
    printf("the shell is still running\n"); return 0;
}
