/* the parent ends first: who is the parent of the child afterwards? */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <time.h>
int main(void){
    printf("parent %d creates a child and ends at once\n",getpid()); fflush(stdout);
    if(fork()==0){
        printf("child  %d: my parent is %d\n",getpid(),getppid()); fflush(stdout);
        nanosleep(&(struct timespec){0,300000000},0);
        printf("child  %d: my parent is %d now\n",getpid(),getppid());
        return 0;
    }
    nanosleep(&(struct timespec){0,100000000},0);
    return 0;
}
