// Sieve of Eratosthenes - Generic Implementation
// This is the REAL algorithm that will be benchmarked
// Compile with: gcc -O2 -static sieve_generic_impl.c -o sieve_generic
// Or with musl: musl-gcc -O2 -static sieve_generic_impl.c -o sieve_musl_generic

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define MAX_N 100000

// True Sieve of Eratosthenes algorithm
int sieve_of_eratosthenes(int limit) {
    if (limit < 2) return 0;
    
    // Allocate sieve array
    char *is_prime = (char*)malloc(limit + 1);
    memset(is_prime, 1, limit + 1);
    is_prime[0] = is_prime[1] = 0;
    
    // Sieve algorithm
    for (int i = 2; i * i <= limit; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                is_prime[j] = 0;
            }
        }
    }
    
    // Count primes
    int count = 0;
    for (int i = 2; i <= limit; i++) {
        if (is_prime[i]) count++;
    }
    
    free(is_prime);
    return count;
}

double get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0;
}

int main(int argc, char **argv) {
    int limit = 10000;
    int iterations = 100;
    
    if (argc > 1) limit = atoi(argv[1]);
    if (argc > 2) iterations = atoi(argv[2]);
    
    printf("Sieve of Eratosthenes - Generic Implementation\n");
    printf("Limit: %d, Iterations: %d\n\n", limit, iterations);
    
    // Warm-up
    sieve_of_eratosthenes(limit);
    
    // Timed execution
    double total_time = 0.0;
    int result = 0;
    
    for (int i = 0; i < iterations; i++) {
        double start = get_time_ms();
        result = sieve_of_eratosthenes(limit);
        double end = get_time_ms();
        total_time += (end - start);
    }
    
    double avg_time = total_time / iterations;
    
    printf("Results:\n");
    printf("  Primes found: %d\n", result);
    printf("  Average time: %.6f ms\n", avg_time);
    printf("  Total time:   %.6f ms\n", total_time);
    printf("  Throughput:   %.2f ops/sec\n", 1000.0 / avg_time);
    
    return 0;
}
