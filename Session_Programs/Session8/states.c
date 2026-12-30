/* one program, five processes in different states
   Vino Aldrin E, 192511481 */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
int main(void) {
    pid_t p[4];
    char cmd[200];
    for (int i = 0; i < 4; i++) {
        if ((p[i] = fork()) < 0) { perror("fork"); return 1; }
        if (p[i] == 0) {
            if (i == 0) while (1);              /* uses the CPU: running or ready */
            if (i == 1) while (1) sleep(10);    /* waits for a timer */
            if (i == 2) while (1) pause();      /* is stopped by the parent */
            exit(0);                            /* has ended, nobody waits: zombie */
        }
    }
    kill(p[2], SIGSTOP);
    sleep(1);
    printf("parent %d, children: %d busy, %d sleeping, %d stopped, %d ended\n\n", getpid(), p[0], p[1], p[2], p[3]);
    fflush(stdout);
    sprintf(cmd, "ps -o pid,ppid,stat,pri,time,vsz,args -p %d,%d,%d,%d,%d", getpid(), p[0], p[1], p[2], p[3]);
    if (system(cmd)) return 1;
    printf("\nPCB data of the busy child, from /proc/%d/status:\n", p[0]);
    fflush(stdout);
    sprintf(cmd, "grep -E '^(Name|State|Pid|PPid|FDSize|VmStk|VmData|VmExe|Threads|volun|nonvol)' /proc/%d/status", p[0]);
    if (system(cmd)) return 1;
    for (int i = 0; i < 4; i++) kill(p[i], SIGKILL);
    while (wait(NULL) > 0);
}
