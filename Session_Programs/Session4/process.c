#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(void){
    printf("Before fork: PID = %d, parent PID = %d\n",getpid(),getppid());
    fflush(stdout);
    pid_t pid=fork();
    if(pid<0){ perror("fork"); return 1; }
    if(pid==0){
        printf("Child : PID = %d, parent PID = %d\n",getpid(),getppid());
        return 7;
    }
    int status;
    wait(&status);
    printf("Parent: PID = %d, child %d ended with exit code %d\n",getpid(),pid,WEXITSTATUS(status));
    return 0;
}
