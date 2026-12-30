/* average access time of cache and main memory, formula and one million simulated accesses
   Vino Aldrin E, 192511481 */
#include <stdio.h>
#include <stdlib.h>
#define N 1000000
int main(void) {
    double h[] = {0.80, 0.90, 0.95, 0.98}, cache = 10, memory = 100;
    srand(192511481);
    printf("cache %.0f ns, main memory %.0f ns, cache is checked first\n", cache, memory);
    printf("%-11s%-14s%-14s%s\n", "hit ratio", "formula", "simulation", "faster than memory alone");
    for (int i = 0; i < 4; i++) {
        double t = cache + (1 - h[i]) * memory, sum = 0;
        for (int k = 0; k < N; k++) {
            sum += cache;
            if (rand() / (RAND_MAX + 1.0) >= h[i]) sum += memory;
        }
        printf("%.0f %%       %5.1f ns      %5.2f ns      %.1f times\n", h[i] * 100, t, sum / N, memory / t);
    }
}
