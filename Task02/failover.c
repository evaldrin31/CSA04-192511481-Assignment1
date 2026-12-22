/* Task 2 - control-room server: cluster with fail-over vs one single machine
   Two server processes stand for two cluster nodes. The primary answers train-position updates and
   copies every update to the standby, and it sends a heartbeat. When the standby misses 3 heartbeats
   it takes over the service address. The client sends an update every 5 ms and measures how long the
   service is really away after the primary is killed.
   Vino Aldrin E, 192511481 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include <errno.h>
#include <unistd.h>
#include <poll.h>
#include <arpa/inet.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define SERVICE 7000      /* the "virtual address" of the control-room service */
#define CLUSTER 7001      /* private link between the nodes */
#define MISSED  3         /* heartbeats missed before the standby takes over */
typedef struct { int beat; long last; } msg;

static double ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e3 + t.tv_nsec / 1e6; }
static struct sockaddr_in addr(int port) {
  struct sockaddr_in a = { .sin_family = AF_INET, .sin_port = htons(port), .sin_addr.s_addr = htonl(INADDR_LOOPBACK) };
  return a;
}
static int sock(int port) {                         /* port 0: just a sending socket */
  int s = socket(AF_INET, SOCK_DGRAM, 0);
  struct sockaddr_in a = addr(port);
  if (port && bind(s, (struct sockaddr *)&a, sizeof a) != 0) { close(s); return -1; }
  return s;
}
/* answer updates; the primary also replicates and sends heartbeats every hb ms */
static void serve(int s, long last, int hb, int primary) {
  int link = sock(0); struct sockaddr_in peer = addr(CLUSTER), from; socklen_t len;
  double nextbeat = ms();
  for (;;) {
    int wait = primary ? (int)(nextbeat - ms()) + 1 : -1;
    struct pollfd p = { s, POLLIN, 0 };
    if (poll(&p, 1, primary && wait < 0 ? 0 : wait) > 0) {
      long u; len = sizeof from;
      if (recvfrom(s, &u, sizeof u, 0, (struct sockaddr *)&from, &len) == sizeof u) {
        if (u == last + 1) last = u;                /* apply the update once */
        if (primary) { msg m = { 0, last }; sendto(link, &m, sizeof m, 0, (struct sockaddr *)&peer, sizeof peer); }
        sendto(s, &last, sizeof last, 0, (struct sockaddr *)&from, len);
      }
    }
    if (primary && ms() >= nextbeat) {
      msg m = { 1, last }; sendto(link, &m, sizeof m, 0, (struct sockaddr *)&peer, sizeof peer); nextbeat += hb;
    }
  }
}
static void standby(int hb) {
  int l = sock(CLUSTER); long last = 0; double seen = ms() + 1000;   /* give the primary time to start */
  for (;;) {
    struct pollfd p = { l, POLLIN, 0 }; msg m;
    if (poll(&p, 1, 1) > 0 && recv(l, &m, sizeof m, 0) == sizeof m) { last = m.last; if (m.beat) seen = ms(); }
    if (ms() - seen > MISSED * hb) break;           /* primary is dead */
  }
  int s; while ((s = sock(SERVICE)) < 0) usleep(200);                /* take over the service address */
  serve(s, last, hb, 0);
}
static pid_t start(int node, int hb) {
  pid_t p = fork();
  if (p == 0) { prctl(PR_SET_PDEATHSIG, SIGKILL); if (node == 1) serve(sock(SERVICE), 0, hb, 1); else standby(hb); }
  return p;
}
/* one test: returns the outage in ms, or -1 if the service never came back within 3 s */
static double upd_ms; static long upd_n;            /* time of a normal update, for the replication cost */
static double trial(int cluster, int hb, long *lost) {
  pid_t a, b = 0;
  if (cluster) b = start(2, hb);
  usleep(20000); a = start(1, hb); usleep(50000);
  int c = sock(0); struct sockaddr_in to = addr(SERVICE); struct timeval tv = { 0, 5000 };
  setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
  long u = 1, back = 0, acked = 0; double begin = ms(), good = begin, killed = 0, gap = -1;
  while (ms() - begin < 4000) {
    double sent = ms(); sendto(c, &u, sizeof u, 0, (struct sockaddr *)&to, sizeof to);
    if (recv(c, &back, sizeof back, 0) == sizeof back) {
      if (killed) { gap = ms() - good; if (back < acked) *lost += acked - back; break; }   /* service is back */
      if (back >= u) { acked = back; good = ms(); upd_ms += good - sent; upd_n++; u++; usleep(5000); }
    } else if (errno == ECONNREFUSED) usleep(1000);
    if (!killed && ms() - begin > 500 + rand() % 50) {
      kill(a, SIGKILL); waitpid(a, NULL, 0); killed = ms();
      while (recv(c, &back, sizeof back, MSG_DONTWAIT) > 0) ;     /* drop old answers of the dead node */
    }
  }
  if (b) { kill(b, SIGKILL); waitpid(b, NULL, 0); }
  close(c); return gap;
}
int main(int argc, char *argv[]) {
  int n = argc > 1 ? atoi(argv[1]) : 10, hbs[] = { 20, 50, 100, 200, 500 };
  srand(192511481);
  printf("node A is killed while the client is working, %d tests per row\n", n);
  printf("%-26s %12s %12s %14s %12s\n", "design", "average ms", "worst ms", "updates lost", "update us");
  for (int i = 0; i < 5; i++) {
    double sum = 0, worst = 0; long lost = 0; upd_ms = 0; upd_n = 0;
    for (int k = 0; k < n; k++) { double g = trial(1, hbs[i], &lost); sum += g; if (g > worst) worst = g; }
    printf("cluster, heartbeat %3d ms   %11.1f %12.1f %14ld %12.0f\n", hbs[i], sum / n, worst, lost, upd_ms / upd_n * 1000); fflush(stdout);
  }
  long lost = 0; upd_ms = 0; upd_n = 0; double g = trial(0, 1000, &lost);
  if (g < 0) printf("single machine             still down when the test ended, 3.5 s later %13.0f\n", upd_ms / upd_n * 1000);
  else printf("single machine             %12.1f\n", g);
  return 0;
}
