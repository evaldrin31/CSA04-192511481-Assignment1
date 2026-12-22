/* Task 3 - time of one service request in different OS structures
   The brake program asks the sensor driver for one 64-byte reading.
     simple      the driver is a function in the same program (no protection)
     monolithic  the driver is inside the kernel: one system call
     microkernel the driver is a separate process: request and answer are messages
   Everything shares one CPU, like on a single-core train-control unit.
   Vino Aldrin E, 192511481 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <sched.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/wait.h>

#define N 200000
#define SIZE 64
static int dev;                                     /* /dev/zero stands for the sensor device */
static char buf[SIZE];
static long lat[N];
static int down[3][2], up[3][2];                    /* message channels between client and servers */

static long now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000000000L + t.tv_nsec; }
static int cmp(const void *a, const void *b) { long x = *(long *)a, y = *(long *)b; return (x > y) - (x < y); }

static __attribute__((noinline)) void direct(void) { memset(buf, 0, SIZE); __asm__ volatile("" ::: "memory"); }
static void mono(void) { if (pread(dev, buf, SIZE, 0) != SIZE) exit(1); }
static void ask(int level) {                        /* send a request to server "level" and wait for the answer */
  char req = 'r';
  if (write(down[level][1], &req, 1) != 1 || read(up[level][0], buf, SIZE) != SIZE) exit(1);
}
static void micro(void) { ask(0); }
/* server i: the last one owns the device, the others pass the request on */
static void server(int i, int servers) {
  char req;
  while (read(down[i][0], &req, 1) == 1 && req != 'q') {
    if (i == servers - 1) mono(); else ask(i + 1);
    if (write(up[i][1], buf, SIZE) != SIZE) break;
  }
  if (i < servers - 1) { req = 'q'; if (write(down[i + 1][1], &req, 1) != 1) exit(1); }
  exit(0);
}
static void test(const char *name, void (*call)(void), int servers, int syscalls) {
  struct rusage a, b, c, d; pid_t kid[3];
  getrusage(RUSAGE_CHILDREN, &c); getrusage(RUSAGE_SELF, &a);
  for (int i = 0; i < servers; i++) if (pipe(down[i]) || pipe(up[i])) exit(1);
  for (int i = 0; i < servers; i++) if ((kid[i] = fork()) == 0) server(i, servers);
  for (int i = 0; i < 1000; i++) call();            /* warm up */
  long t0 = now();
  for (int i = 0; i < N; i++) call();
  double avg = (double)(now() - t0) / N;
  for (int i = 0; i < N; i++) { long t = now(); call(); lat[i] = now() - t; }
  if (servers) { char q = 'q'; if (write(down[0][1], &q, 1) != 1) exit(1); }
  for (int i = 0; i < servers; i++) waitpid(kid[i], NULL, 0);
  getrusage(RUSAGE_SELF, &b); getrusage(RUSAGE_CHILDREN, &d);
  double sw = (double)(b.ru_nvcsw + b.ru_nivcsw - a.ru_nvcsw - a.ru_nivcsw + d.ru_nvcsw + d.ru_nivcsw - c.ru_nvcsw - c.ru_nivcsw) / (2 * N + 1000);
  qsort(lat, N, sizeof(long), cmp);
  printf("%-26s %9.0f %9ld %9.1f %9d %10.1f %12.4f%%\n", name, avg, lat[N * 99 / 100], lat[N - 1] / 1000.0, syscalls, sw, avg / 5e6 * 100);
  fflush(stdout);
  for (int i = 0; i < servers; i++) { close(down[i][0]); close(down[i][1]); close(up[i][0]); close(up[i][1]); }
}
int main(void) {
  cpu_set_t s; CPU_ZERO(&s); CPU_SET(0, &s); sched_setaffinity(0, sizeof s, &s);
  dev = open("/dev/zero", O_RDONLY);
  printf("one request = 64 bytes from the sensor driver, %d requests, one CPU\n", N);
  printf("%-26s %9s %9s %9s %9s %10s %13s\n", "structure", "avg ns", "p99 ns", "worst us", "syscalls", "switches", "of 5 ms");
  test("simple, function call", direct, 0, 0);
  test("monolithic, system call", mono, 0, 1);
  test("microkernel, 1 server", micro, 1, 5);
  test("microkernel, 2 servers", micro, 2, 9);
  test("microkernel, 3 servers", micro, 3, 13);
  return 0;
}
