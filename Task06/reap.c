/* Vino Aldrin E, 192511481
   CSA04 Assignment 1, Task 6: four ways to deal with ended children, 1,000 jobs each, zombies counted in /proc */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
static volatile sig_atomic_t signals, taken;
static void one_wait(int s) { (void)s; signals++; if (waitpid(-1, NULL, WNOHANG) > 0) taken++; }
static void wait_loop(int s) { (void)s; signals++; while (waitpid(-1, NULL, WNOHANG) > 0) taken++; }
static int zombies(void)
{
    char f[300], line[512];
    int z = 0, ppid;
    DIR *d = opendir("/proc");
    for (struct dirent *e; (e = readdir(d));) {
        if (e->d_name[0] < '1' || e->d_name[0] > '9') continue;
        snprintf(f, sizeof f, "/proc/%s/stat", e->d_name);
        FILE *s = fopen(f, "r");
        if (!s) continue;
        char *q = fgets(line, sizeof line, s) ? strrchr(line, ')') : NULL, state;
        if (q && sscanf(q + 1, " %c %d", &state, &ppid) == 2 && ppid == getpid() && state == 'Z') z++;
        fclose(s);
    }
    closedir(d);
    return z;
}
static void test(const char *name, void (*h)(int), int wait_each)
{
    struct sigaction sa = {.sa_handler = h, .sa_flags = SA_RESTART};
    sigaction(SIGCHLD, &sa, NULL);
    signals = taken = 0;
    for (int i = 0; i < 1000; i++) {
        pid_t p = fork();
        if (p < 0) { perror("fork"); exit(1); }
        if (p == 0) _exit(0);
        if (wait_each) taken += waitpid(p, NULL, 0) == p;
    }
    for (int left = 2000000; left > 0;) { usleep(1000); left -= 1000; }
    printf("%-44s%10d%14d%10d\n", name, (int)signals, (int)taken, zombies());
    signal(SIGCHLD, SIG_DFL);
    while (waitpid(-1, NULL, 0) > 0);
}
int main(void)
{
    printf("%-44s%10s%14s%10s\n", "1,000 jobs", "signals", "status taken", "zombies");
    test("no wait at all", SIG_DFL, 0);
    test("waitpid() after every job (run_jobs.c)", SIG_DFL, 1);
    test("SIGCHLD handler, one waitpid()", one_wait, 0);
    test("SIGCHLD handler, waitpid() in a loop", wait_loop, 0);
    test("SIGCHLD ignored", SIG_IGN, 0);
    return 0;
}
