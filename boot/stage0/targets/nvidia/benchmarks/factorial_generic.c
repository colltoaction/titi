// Factorial - Generic Implementation
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

long long factorial(int n) {
    long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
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
    
    printf("Factorial - Generic Implementation\n");
    printf("N: %d, Iterations: %d\n\n", n, iterations);
    
    factorial(n);  // Warm-up
    
    double total_time = 0.0;
    long long result = 0;
    
    for (int i = 0; i < iterations; i++) {
        double start = get_time_ms();
        result = factorial(n);
        double end = get_time_ms();
        total_time += (end - start);
    }
    
    double avg_time = total_time / iterations;
    
    printf("Results:\n");
    printf("  Factorial(%d) = %lld\n", n, result);
    printf("  Average time: %.6f ms\n", avg_time);
    printf("  Throughput:   %.2f ops/sec\n", 1000.0 / avg_time);
    
    return 0;
}
