/* Task 3 - what a faulty device driver does to the train-control unit
   The unit makes one brake check per millisecond and needs a sensor reading for each one.
   monolithic:  the driver runs in the same address space as the kernel
   microkernel: the driver is its own process, and the process manager restarts it when it dies
   Vino Aldrin E, 192511481 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define CHECKS 2000
static double ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e3 + t.tv_nsec / 1e6; }
static void tick(struct timespec *n) {
  n->tv_nsec += 1000000; if (n->tv_nsec >= 1000000000) { n->tv_nsec -= 1000000000; n->tv_sec++; }
  clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, n, NULL);
}
static int driver_read(int check, int bad) {        /* the driver and its bug: a write through a null pointer */
  if (check == bad) { volatile int *p = NULL; *p = 1; }
  return check & 1;
}
static int chan[2]; static pid_t drv;
static void start_driver(int bad) {
  if (socketpair(AF_UNIX, SOCK_SEQPACKET, 0, chan)) exit(1);
  if ((drv = fork()) == 0) {
    int c, v; prctl(PR_SET_PDEATHSIG, SIGKILL); close(chan[0]);
    while (read(chan[1], &c, sizeof c) == sizeof c) { v = driver_read(c, bad); if (write(chan[1], &v, sizeof v) < 0) break; }
    _exit(0);
  }
  close(chan[1]);
}
static int ask(int c) { int v; return write(chan[0], &c, sizeof c) == sizeof c && read(chan[0], &v, sizeof v) == sizeof v; }

int main(void) {
  struct timespec n; int st;
  int *made = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  printf("%d brake checks, one per ms, and a sensor driver with a bug\n\n", CHECKS); fflush(stdout);
  /* 1. monolithic: kernel, brake logic and driver are one program */
  pid_t k = fork();
  if (k == 0) {
    clock_gettime(CLOCK_MONOTONIC, &n);
    for (int i = 1; i <= CHECKS; i++) { tick(&n); driver_read(i, 1000); (*made)++; }
    _exit(0);
  }
  waitpid(k, &st, 0);
  printf("monolithic:  driver fault at check 1000 -> signal %d, the whole system stops\n", WTERMSIG(st));
  printf("             %d of %d checks made, the brake is dead until a reboot\n\n", *made, CHECKS);
  /* 2. microkernel: a new fault every 200 checks */
  int done = 0, late = 0, faults = 0, sig = 0; double sum = 0, worst = 0;
  start_driver(200); clock_gettime(CLOCK_MONOTONIC, &n);
  for (int i = 1; i <= CHECKS; i++) {
    tick(&n); double t = ms();
    if (!ask(i)) {                                  /* the driver died: restart it and ask again */
      waitpid(drv, &st, 0); sig = WTERMSIG(st); close(chan[0]); start_driver(i + 200); faults++;
      if (!ask(i)) return 1;
      double r = ms() - t; sum += r; if (r > worst) worst = r;
    }
    done++; if (ms() - t > 5) late++;
  }
  kill(drv, SIGKILL); waitpid(drv, NULL, 0);
  printf("microkernel: %d driver faults -> signal %d, only the driver process stops each time\n", faults, sig);
  printf("             restarted in %.2f ms on average, %.2f ms at worst\n", sum / faults, worst);
  printf("             %d of %d checks made, %d later than 5 ms\n", done, CHECKS, late);
  return 0;
}
