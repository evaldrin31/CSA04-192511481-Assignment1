/* FCFS, SJF and SRTF on one CPU, time runs in steps of 1
   Vino Aldrin E, 192511481 */
#include <stdio.h>
#include <string.h>
#define N 4
int at[N] = {0, 2, 4, 5}, bt[N] = {7, 4, 1, 4};
enum {FCFS, SJF, SRTF};
void run(const char *name, int how) {
    int left[N], end[N], first[N], done = 0, t = 0, cur = -1;
    double w = 0, ta = 0, r = 0;
    char gantt[100] = "";
    memcpy(left, bt, sizeof left);
    while (done < N) {
        if (cur < 0 || how == SRTF)                 /* only SRTF may take the CPU away */
            for (int i = 0; i < N; i++) {
                if (!left[i] || at[i] > t) continue;
                if (cur < 0 || (how != FCFS && left[i] < left[cur])) cur = i;
            }
        if (cur < 0) { t++; strcat(gantt, " -"); continue; }
        if (left[cur] == bt[cur]) first[cur] = t;
        sprintf(gantt + strlen(gantt), " %d", cur + 1);
        t++;
        if (!--left[cur]) { end[cur] = t; done++; cur = -1; }
    }
    printf("\n%s, process in every time unit:\n %s\n%-9s%9s%7s%12s%12s%9s%10s\n", name, gantt, "process", "arrival", "burst", "completion", "turnaround", "waiting", "response");
    for (int i = 0; i < N; i++) {
        int T = end[i] - at[i];
        printf("P%d%16d%7d%12d%12d%9d%10d\n", i + 1, at[i], bt[i], end[i], T, T - bt[i], first[i] - at[i]);
        ta += T;
        w += T - bt[i];
        r += first[i] - at[i];
    }
    printf("average%42.2f%9.2f%10.2f\n", ta / N, w / N, r / N);
}
int main(void) {
    run("FCFS", FCFS);
    run("SJF", SJF);
    run("SRTF", SRTF);
}
