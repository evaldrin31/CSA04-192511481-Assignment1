/* Vino Aldrin E, 192511481
   CSA04 Assignment 1, Task 10: how much do the measurements vary? 2,000 values for each kind of call */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#define R 2000
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }
static int cmp(const void *a, const void *b) { double x = *(double *)a, y = *(double *)b; return (x > y) - (x < y); }
static double v[R];
static void report(const char *name, const char *unit)
{
    double m = 0;
    for (int i = 0; i < R; i++) m += v[i] / R;
    qsort(v, R, sizeof v[0], cmp);
    printf("%-26s%9.1f%9.1f%9.1f%9.1f%9.1f%10.1f  %s\n", name, v[0], v[R/4], v[R/2], v[R*95/100], m, v[R-1], unit);
}
int main(void)
{
    struct timespec ts;
    printf("%-26s%9s%9s%9s%9s%9s%10s\n", "2,000 values", "least", "25 %", "median", "95 %", "mean", "largest");
    for (int i = 0; i < R; i++) { double t = now(); for (int k = 0; k < 1000; k++) syscall(SYS_getpid); v[i] = (now() - t) / 1000; }
    report("getpid(), system call", "ns");
    for (int i = 0; i < R; i++) { double t = now(); for (int k = 0; k < 1000; k++) clock_gettime(CLOCK_MONOTONIC, &ts); v[i] = (now() - t) / 1000; }
    report("clock_gettime(), vDSO", "ns");
    for (int i = 0; i < R; i++) { double t = now(); pid_t p = fork(); if (p == 0) _exit(0); waitpid(p, NULL, 0); v[i] = (now() - t) / 1000; }
    report("fork() and waitpid()", "us");
    return 0;
}
