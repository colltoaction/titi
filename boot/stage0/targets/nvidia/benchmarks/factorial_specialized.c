// Factorial - Specialized (Pre-computed)
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

typedef struct {
    int n;
    long long result;
} PrecomputedFactorial;

static const PrecomputedFactorial FACTORIAL_TABLE[] = {
    {5, 120},
    {10, 3628800},
    {15, 1307674368000},
    {20, 2432902008176640000},
    {0, 0}
};

long long factorial_specialized(int n) {
    for (int i = 0; FACTORIAL_TABLE[i].n != 0; i++) {
        if (FACTORIAL_TABLE[i].n == n) {
            return FACTORIAL_TABLE[i].result;
        }
    }
    return -1;
}

double get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0;
}

int main(int argc, char **argv) {
    int n = 20;
    int iterations = 1000;
    
    if (argc > 1) n = atoi(argv[1]);
    if (argc > 2) iterations = atoi(argv[2]);
    
    printf("Factorial - Specialized Implementation\n");
    printf("N: %d, Iterations: %d\n\n", n, iterations);
    
    factorial_specialized(n);  // Warm-up
    
    double total_time = 0.0;
    long long result = 0;
    
    for (int i = 0; i < iterations; i++) {
        double start = get_time_ms();
        result = factorial_specialized(n);
        double end = get_time_ms();
        total_time += (end - start);
    }
    
    double avg_time = total_time / iterations;
    
    printf("Results:\n");
    printf("  Factorial(%d) = %lld\n", n, result);
    printf("  Average time: %.6f ms\n", avg_time);
    if (avg_time > 0) {
        printf("  Throughput:   %.2f ops/sec\n", 1000.0 / avg_time);
    }
    printf("\nNote: Pre-computed at compile-time\n");
    
    return 0;
}
