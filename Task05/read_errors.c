/* Vino Aldrin E, 192511481
   CSA04 Assignment 1, Task 5: what read() returns when something is not normal, and why the loop of TODO 1 needs n */
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
static void show(const char *what, ssize_t n)
{
    if (n < 0) printf("%-46s %4zd   %s: %s\n", what, n, strerrorname_np(errno), strerror(errno));
    else printf("%-46s %4zd\n", what, n);
}
static void alarm_handler(int s) { (void)s; }
int main(void)
{
    char buf[64];
    int p[2], fd = open("/etc/hostname", O_RDONLY);
    char *volatile forbidden = (char *)16;
    if (fd < 0 || pipe(p) < 0) return 1;
    show("descriptor 99, never opened", read(99, buf, sizeof buf));
    show("buffer at a forbidden address", read(fd, forbidden, sizeof buf));
    show("a directory instead of a file", read(open("/", O_RDONLY), buf, sizeof buf));
    show("descriptor opened only for writing", read(p[1], buf, sizeof buf));
    fcntl(p[0], F_SETFL, O_NONBLOCK);
    show("sensor pipe empty, non-blocking", read(p[0], buf, sizeof buf));
    fcntl(p[0], F_SETFL, 0);
    struct sigaction sa = {.sa_handler = alarm_handler};
    sigaction(SIGALRM, &sa, NULL);
    ualarm(50000, 0);
    show("signal arrives while read() waits", read(p[0], buf, sizeof buf));
    if (write(p[1], "BRAKE", 5) != 5) return 1;
    show("64 bytes asked, only 5 are there", read(p[0], buf, sizeof buf));
    close(p[1]);
    show("the writer has closed the pipe", read(p[0], buf, sizeof buf));
    /* the same 69 bytes, but they arrive in pieces of 3 */
    if (pipe(p) < 0) return 1;
    pid_t pid = fork();
    if (pid == 0) {
        const char *t = "train 12 arrived\ndoors opened\ndoors closed\nsignal green\nno fault, ok\n";
        for (size_t i = 0; i < strlen(t); i += 3) { size_t k = strlen(t) - i; if (write(p[1], t + i, k < 3 ? k : 3) < 0) _exit(1); usleep(1000); }
        _exit(0);
    }
    close(p[1]);
    long right = 0, wrong = 0, lines = 0, calls = 0;
    ssize_t n;
    while ((n = read(p[0], buf, sizeof buf)) > 0) { calls++; right += n; wrong += sizeof buf; for (ssize_t i = 0; i < n; i++) lines += buf[i] == '\n'; }
    waitpid(pid, NULL, 0);
    printf("\n69 bytes in pieces of 3: %ld read() calls with data, %ld lines\n", calls, lines);
    printf("adding n: %ld bytes (right)   adding sizeof buf: %ld bytes (wrong)\n", right, wrong);
    return 0;
}
