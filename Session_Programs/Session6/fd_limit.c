/* Vino Aldrin E, 192511481: open() without close(). which numbers does the kernel give, and when does it refuse? */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include <unistd.h>
int main(void)
{
    struct rlimit l = {64, 64};
    setrlimit(RLIMIT_NOFILE, &l);
    int a = open("/etc/hostname", O_RDONLY), b = open("/etc/hostname", O_RDONLY), c = open("/etc/hostname", O_RDONLY);
    printf("three times open():           %d %d %d\n", a, b, c);
    close(b);
    printf("close(%d), then open():        %d   (the smallest free number)\n", b, open("/etc/hostname", O_RDONLY));
    int n = 0, last = 0, fd;
    while ((fd = open("/etc/hostname", O_RDONLY)) >= 0) { n++; last = fd; }
    printf("limit 64, without close():    %d more files, last number %d, then %s: %s\n", n, last, strerrorname_np(errno), strerror(errno));
    for (int i = 3; i < 64; i++) close(i);
    int ok = 0;
    for (int i = 0; i < 100000; i++) { fd = open("/etc/hostname", O_RDONLY); if (fd >= 0) { ok++; last = fd; close(fd); } }
    printf("limit 64, with close():       %d of 100000 files opened, every one with the number %d\n", ok, last);
    ssize_t r = read(last, &n, 1);
    printf("read() after close():         %zd, %s: %s\n", r, strerrorname_np(errno), strerror(errno));
    return 0;
}
