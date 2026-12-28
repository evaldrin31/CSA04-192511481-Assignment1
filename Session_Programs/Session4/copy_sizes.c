/* Vino Aldrin E, 192511481: the copy program of the lab with other buffer sizes, 8 MB file, median of 5 runs */
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <time.h>
#include <unistd.h>
#define SIZE (8 << 20)
static char buf[1 << 20];
static int cmp(const void *a, const void *b) { double x = *(double *)a, y = *(double *)b; return (x > y) - (x < y); }
int main(void)
{
    int b[] = {64, 256, 1024, 4096, 16384, 65536, 1 << 20};
    int fd = open("source.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    for (int i = 0; i < SIZE; i += sizeof buf) if (write(fd, buf, sizeof buf) < 0) return 1;
    close(fd);
    printf("%12s%14s%14s%12s\n", "buffer", "read calls", "write calls", "time ms");
    for (int k = 0; k < 7; k++) {
        double t[5]; long r = 0, w = 0;
        for (int j = 0; j < 5; j++) {
            struct timespec p, q; ssize_t n; r = w = 0;
            int in = open("source.dat", O_RDONLY), out = open("target.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (in < 0 || out < 0) { perror("open"); return 1; }
            clock_gettime(CLOCK_MONOTONIC, &p);
            while (r++, (n = read(in, buf, b[k])) > 0) { w++; if (write(out, buf, n) != n) { perror("write"); return 1; } }
            clock_gettime(CLOCK_MONOTONIC, &q);
            t[j] = (q.tv_sec - p.tv_sec) * 1e3 + (q.tv_nsec - p.tv_nsec) / 1e6;
            close(in); close(out);
        }
        qsort(t, 5, sizeof t[0], cmp);
        printf("%12d%14ld%14ld%12.2f\n", b[k], r, w, t[2]);
    }
    unlink("source.dat"); unlink("target.dat");
    return 0;
}
