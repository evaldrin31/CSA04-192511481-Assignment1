/* FCFS and non-preemptive SJF on one CPU.  Vino Aldrin E, 192511481
   input: number of processes, then arrival and burst of each */
#include <stdio.h>
int n, at[20], bt[20];
void schedule(int sjf) {
    int done[20] = {0}, t = 0, w = 0, ta = 0;
    printf(sjf ? "SJF : " : "FCFS: ");
    for (int k = 0; k < n; k++) {
        int p = -1;
        while (p < 0) {
            for (int i = 0; i < n; i++)
                if (!done[i] && at[i] <= t)
                    if (p < 0 || (sjf ? bt[i] < bt[p]
                               : at[i] < at[p])) p = i;
            if (p < 0) t++;          /* CPU is idle */
        }
        w += t - at[p];
        t += bt[p];
        ta += t - at[p];
        done[p] = 1;
        printf("P%d(%d) ", p + 1, t);
    }
    printf("\n  waiting %.2f\n  turnaround %.2f\n",
           (double)w / n, (double)ta / n);
}
int main(void) {
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
        scanf("%d%d", &at[i], &bt[i]);
    schedule(0);
    schedule(1);
}
