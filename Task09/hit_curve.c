/* Vino Aldrin E, 192511481
   CSA04 Assignment 1, Task 9: average access time against the memory hit ratio, and the value of one better hit ratio */
#include <stdio.h>
double avg_access(double h1, double t1, double h2, double t2, double t3) { return h1*t1 + (1-h1) * (h2*t2 + (1-h2)*t3); }
int main(void)
{
    double h1[] = {0.90, 0.95, 0.98, 0.99}, h2[] = {0.99, 0.995, 0.999, 0.9995, 0.9999, 1.0};
    printf("memory hit ratio");
    for (int i = 0; i < 6; i++) printf("%9.2f%%", h2[i] * 100);
    printf("\n");
    for (int k = 0; k < 4; k++) {
        printf("cache %4.0f%%, ns  ", h1[k] * 100);
        for (int i = 0; i < 6; i++) printf("%10.2f", avg_access(h1[k], 1, h2[i], 100, 100000));
        printf("\n");
    }
    printf("\nsaving in ns: +1%% cache hits / +0.1%% memory hits\n");
    for (int k = 0; k < 3; k++) {
        printf("cache %4.0f%%      ", h1[k] * 100);
        for (int i = 0; i < 3; i++) {
            double now = avg_access(h1[k], 1, h2[i], 100, 100000);
            printf("  %7.3f / %.3f", now - avg_access(h1[k] + 0.01, 1, h2[i], 100, 100000), now - avg_access(h1[k], 1, h2[i] + 0.001, 100, 100000));
        }
        printf("   (memory 99.00, 99.50, 99.90%%)\n");
    }
    return 0;
}
