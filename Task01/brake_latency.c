/* Task 1 - emergency-brake response measurement
   A hazard check is due every 1 ms. The "brake task" sleeps until the next check is due and records
   how late each check is really handled: this is the extra delay before the brake could be applied.
   Run once as a normal task (SCHED_OTHER, like a general-purpose OS) and once as a
   real-time task (SCHED_FIFO), each time with background load on the same CPU.
   Vino Aldrin E, 192511481 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sched.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/prctl.h>
#include <signal.h>

#define PERIOD_NS 1000000L   /* 1 ms */
#define SAMPLES   20000

static long diff_ns(struct timespec a, struct timespec b) {
  return (b.tv_sec - a.tv_sec) * 1000000000L + (b.tv_nsec - a.tv_nsec);
}
static int cmp(const void *a, const void *b) {
  long x = *(long *)a, y = *(long *)b;
  return (x > y) - (x < y);
}

int main(int argc, char *argv[]) {
  int rt = argc > 1 && strcmp(argv[1], "rt") == 0;
  int hogs = argc > 2 ? atoi(argv[2]) : 0;
  pid_t kids[64];
  /* background activity: CPU hogs, like updates / antivirus / logging on a desktop OS */
  if (hogs > 64) hogs = 64;
  for (int i = 0; i < hogs; i++) {
    kids[i] = fork();
    if (kids[i] < 0) { perror("fork"); hogs = i; break; }
    if (kids[i] == 0) {
      prctl(PR_SET_PDEATHSIG, SIGKILL);             /* never outlive the brake task */
      volatile unsigned long x = 0; for (;;) x++;
    }
  }
  cpu_set_t set; CPU_ZERO(&set); CPU_SET(0, &set);
  sched_setaffinity(0, sizeof set, &set);           /* share CPU 0 with the hogs */
  if (rt) {
    struct sched_param sp = { .sched_priority = 90 };
    if (sched_setscheduler(0, SCHED_FIFO, &sp) != 0) {
      perror("SCHED_FIFO needs root, run with sudo");
      for (int i = 0; i < hogs; i++) { kill(kids[i], SIGKILL); waitpid(kids[i], NULL, 0); }
      return 1;
    }
  }
  for (int i = 0; i < hogs; i++) sched_setaffinity(kids[i], sizeof set, &set);

  long *late = malloc(sizeof(long) * SAMPLES);
  struct timespec next, now;
  clock_gettime(CLOCK_MONOTONIC, &next);
  for (int i = 0; i < SAMPLES; i++) {
    next.tv_nsec += PERIOD_NS;
    if (next.tv_nsec >= 1000000000L) { next.tv_nsec -= 1000000000L; next.tv_sec++; }
    clock_gettime(CLOCK_MONOTONIC, &now);
    if (diff_ns(next, now) < 0) {                   /* not due yet, so sleep until it is */
      clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next, NULL);
      clock_gettime(CLOCK_MONOTONIC, &now);
    }                                               /* already due: handle it at once, no second sleep */
    late[i] = diff_ns(next, now);
  }
  for (int i = 0; i < hogs; i++) { kill(kids[i], SIGKILL); waitpid(kids[i], NULL, 0); }

  qsort(late, SAMPLES, sizeof(long), cmp);
  double sum = 0; int miss = 0;
  for (int i = 0; i < SAMPLES; i++) { sum += late[i]; if (late[i] > 5000000L) miss++; }
  printf("%-11s tasks=%-2d checks=%d  avg=%8.1f us  p99=%9.1f us  worst=%9.1f us  later than 5 ms: %d\n",
         rt ? "SCHED_FIFO" : "SCHED_OTHER", hogs, SAMPLES, sum / SAMPLES / 1000.0,
         late[SAMPLES * 99 / 100] / 1000.0, late[SAMPLES - 1] / 1000.0, miss);
  if (argc > 3) {                                   /* optional: save sorted samples for plotting */
    FILE *f = fopen(argv[3], "w");
    for (int i = 0; i < SAMPLES; i++) fprintf(f, "%ld\n", late[i]);
    fclose(f);
  }
  free(late);
  return 0;
}
