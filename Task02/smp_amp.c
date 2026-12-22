/* Task 2 - CCTV analytics: symmetric (SMP) vs asymmetric (AMP) multiprocessing
   One second of video from 600 cameras has to be analysed. Cameras 0-149 watch crowded platforms and
   need more work per frame than the others.
   SMP: every processor takes the next frame from one shared queue.
   AMP: every processor has its own fixed group of cameras, given by a master.
   Second test: one processor stops half-way, as if it had failed.
   Vino Aldrin E, 192511481 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <sched.h>
#include <stdatomic.h>
#include <unistd.h>

#define CAMS 600
#define W 160
#define H 90
static unsigned char frame[2][W * H];
static atomic_int next_cam, done;
static int P, amp, failing;
static volatile long sink;

static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec / 1e9; }
/* motion detection: compare the frame with the previous one, crowded cameras get more passes */
static void analyse(int cam) {
  int passes = cam < 150 ? 160 : 40; long sad = 0;
  for (int k = 0; k < passes; k++)
    for (int i = 0; i < W * H; i++) sad += abs(frame[0][i] - frame[1][i] + k);
  sink += sad; atomic_fetch_add(&done, 1);
}
static void *worker(void *arg) {
  int id = (int)(long)arg, mine = 0;
  cpu_set_t s; CPU_ZERO(&s); CPU_SET(id % sysconf(_SC_NPROCESSORS_ONLN), &s);
  pthread_setaffinity_np(pthread_self(), sizeof s, &s);
  int from = amp ? id * CAMS / P : 0, to = amp ? (id + 1) * CAMS / P : CAMS;
  for (int c = from; ; c++) {
    int cam = amp ? c : atomic_fetch_add(&next_cam, 1);
    if (cam >= to) break;
    if (failing && id == 1 && mine == CAMS / P / 4) { analyse(cam); break; }      /* this processor stops here */
    analyse(cam); mine++;
  }
  return NULL;
}
static double run(int procs, int is_amp, int fail, int *frames) {
  pthread_t t[64]; P = procs; amp = is_amp; failing = fail; next_cam = 0; done = 0;
  double t0 = now();
  for (long i = 0; i < P; i++) pthread_create(&t[i], NULL, worker, (void *)i);
  for (int i = 0; i < P; i++) pthread_join(t[i], NULL);
  *frames = done; return (now() - t0) * 1000;
}
static double best(int procs, int is_amp, int *frames) {          /* median of 7 runs */
  double v[7];
  for (int i = 0; i < 7; i++) v[i] = run(procs, is_amp, 0, frames);
  for (int i = 0; i < 7; i++) for (int j = i + 1; j < 7; j++) if (v[j] < v[i]) { double x = v[i]; v[i] = v[j]; v[j] = x; }
  return v[3];
}
int main(void) {
  int f, n = sysconf(_SC_NPROCESSORS_ONLN); srand(1);
  for (int i = 0; i < W * H; i++) { frame[0][i] = rand(); frame[1][i] = rand(); }
  double one = best(1, 0, &f);
  printf("%-22s %10s %14s %9s %12s\n", "design", "processors", "600 frames ms", "speed-up", "efficiency");
  printf("%-22s %10d %14.1f %9.2f %11.0f%%\n", "one processor", 1, one, 1.0, 100.0);
  double s = best(n, 0, &f), a = best(n, 1, &f);
  printf("%-22s %10d %14.1f %9.2f %11.0f%%\n", "SMP, shared queue", n, s, one / s, 100 * one / s / n);
  printf("%-22s %10d %14.1f %9.2f %11.0f%%\n", "AMP, fixed groups", n, a, one / a, 100 * one / a / n);
  double S = one / s; printf("serial part of the SMP version (Karp-Flatt): %.4f\n", (1 / S - 1.0 / n) / (1 - 1.0 / n));
  run(n, 0, 1, &f); printf("processor 1 fails, SMP: %d of %d cameras analysed\n", f, CAMS);
  run(n, 1, 1, &f); printf("processor 1 fails, AMP: %d of %d cameras analysed\n", f, CAMS);
  return 0;
}
