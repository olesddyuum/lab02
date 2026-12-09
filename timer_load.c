#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec start, end;
    volatile unsigned long long acc = 0;
   unsigned long long iters = 14000000000ULL;


    timespec_get(&start, TIME_UTC);
    for (unsigned long long i = 0; i < iters; i++) {
        acc += i;
    }
    timespec_get(&end, TIME_UTC);

    double sec = (double)(end.tv_sec - start.tv_sec)
               + (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;

    printf("acc  = %llu\n", acc);
    printf("time = %.2f s\n", sec);
    return 0;
}
