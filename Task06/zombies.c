/* run_jobs.c without waitpid() and with sleep(30) at the end of main(): the children stay zombies */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
static void run_job(int mode)
{
    fflush(stdout);
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }
    if (pid == 0) {
        if (mode == 0) execlp("true", "true", (char *)NULL);
        if (mode == 1) execlp("sh", "sh", "-c", "exit 7", (char *)NULL);
        if (mode == 2) raise(SIGKILL);
        _exit(127);
    }
}
int main(int argc, char *argv[])
{
    run_job(0);
    run_job(1);
    run_job(2);
    printf("parent %d sleeps and does not call waitpid()\n", getpid());
    fflush(stdout);
    sleep(argc > 1 ? atoi(argv[1]) : 30);
    return 0;
}
