#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
/* Run one job in a child process. mode 0: the program "true"; mode 1: a shell
   that exits with status 7; mode 2: a child that is killed by a signal. */
static void run_job(const char *label, int mode)
{
    fflush(stdout);
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }
    if (pid == 0) {
        if (mode == 0) execlp("true", "true", (char *)NULL);
        if (mode == 1) execlp("sh", "sh", "-c", "exit 7", (char *)NULL);
        if (mode == 2) raise(SIGKILL);
        _exit(127);                  /* reached only if exec failed */
    }
    int status = 0;
    /* TODO 1 */
    if (waitpid(pid, &status, 0) < 0) { perror("waitpid"); return; }
    if (WIFEXITED(status))
        printf("job %s: exited with status %d\n", label, WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        printf("job %s: killed by signal %d\n", label, WTERMSIG(status));
}
int main(void)
{
    run_job("A", 0);
    run_job("B", 1);
    run_job("C", 2);
    return 0;
}
