/* 100,000 records of 16 bytes with write() and with fwrite()
   the kernel counts the write calls itself: syscw in /proc/self/io
   Vino Aldrin E, 192511481 */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#define CALLS 100000
#define RUNS 21
char rec[] = "gate 07 opened \n";
long write_calls(void) {
    char s[400];
    int fd = open("/proc/self/io", O_RDONLY), n;
    if (fd < 0 || (n = read(fd, s, sizeof s - 1)) < 0) { perror("/proc/self/io"); exit(1); }
    s[n] = 0;
    close(fd);
    return atol(strstr(s, "syscw: ") + 7);
}
int cmp(const void *a, const void *b) { double x = *(double *)a, y = *(double *)b; return (x > y) - (x < y); }
void test(const char *name, int library) {
    double ms[RUNS];
    long calls = 0;
    for (int r = 0; r < RUNS; r++) {
        struct timespec a, b;
        long before = write_calls();
        clock_gettime(CLOCK_MONOTONIC, &a);
        if (library) {
            FILE *f = fopen("out.txt", "w");
            if (!f) { perror("out.txt"); exit(1); }
            for (int i = 0; i < CALLS; i++) if (fwrite(rec, 1, 16, f) != 16) { perror("fwrite"); exit(1); }
            fclose(f);
        } else {
            int fd = open("out.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) { perror("out.txt"); exit(1); }
            for (int i = 0; i < CALLS; i++) if (write(fd, rec, 16) != 16) { perror("write"); exit(1); }
            close(fd);
        }
        clock_gettime(CLOCK_MONOTONIC, &b);
        calls = write_calls() - before;
        ms[r] = (b.tv_sec - a.tv_sec) * 1e3 + (b.tv_nsec - a.tv_nsec) / 1e6;
    }
    qsort(ms, RUNS, sizeof ms[0], cmp);
    printf("%-10s%10d%16ld%14.2f ms\n", name, CALLS, calls, ms[RUNS / 2]);
}
int main(void) {
    printf("%-10s%10s%16s%17s\n", "method", "records", "write calls", "median time");
    test("write()", 0);
    test("fwrite()", 1);
    remove("out.txt");
}
