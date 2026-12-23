/* what fflush(stdout) before fork() prevents: ./flush_demo 0|1 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
int main(int argc,char *argv[]){
    int flush=argc>1&&atoi(argv[1]);
    printf("timetable loaded\n");
    if(flush) fflush(stdout);
    if(fork()==0) exit(0);      /* exit() empties the copy of the buffer that the child got */
    wait(0);
    return 0;
}
