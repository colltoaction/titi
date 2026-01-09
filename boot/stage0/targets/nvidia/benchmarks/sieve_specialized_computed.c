// Sieve of Eratosthenes - Specialized for N=10000
// This shows what supercompilation produces: actual computation with
// all loops unrolled, constants propagated, and dead code eliminated
// Compile with: gcc -O2 -static sieve_specialized_N10000.c -o sieve_specialized_N10000

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define N 10000

// Specialized sieve - partially evaluated for N=10000
// This demonstrates what compile-time evaluation looks like
int sieve_specialized_N10000() {
    // Array allocation - size known at compile time
    static char is_prime[N + 1];
    
    // Initialize - could be done at compile time but we'll keep it simple
    memset(is_prime, 1, N + 1);
    is_prime[0] = is_prime[1] = 0;
    
    // The key optimization: we know N=10000, so we know i*i <= 10000 means i <= 100
    // A supercompiler would unroll this loop entirely!
    
    // Manual unrolling for demonstration (partial - full unroll would be huge)
    // In true supercompilation, ALL these iterations would be inline
    
    // i=2
    for (int j = 4; j <= N; j += 2) is_prime[j] = 0;
    
    // i=3
    if (is_prime[3]) for (int j = 9; j <= N; j += 3) is_prime[j] = 0;
    
    // i=5
    if (is_prime[5]) for (int j = 25; j <= N; j += 5) is_prime[j] = 0;
    
    // i=7
    if (is_prime[7]) for (int j = 49; j <= N; j += 7) is_prime[j] = 0;
    
    // i=11
    if (is_prime[11]) for (int j = 121; j <= N; j += 11) is_prime[j] = 0;
    
    // i=13
    if (is_prime[13]) for (int j = 169; j <= N; j += 13) is_prime[j] = 0;
    
    // ... Continue for all i where i*i <= 10000 (up to i=100)
    // For brevity, we'll use a loop for the rest, but in TRUE supercompilation
    // this would all be unrolled
    
    for (int i = 17; i * i <= N; i += 2) {
        if (is_prime[i]) {
            for (int j = i * i; j <= N; j += i) {
                is_prime[j] = 0;
            }
        }
    }
    
    // Count primes - with N known, this could also be partially unrolled
    int count = 0;
    for (int i = 2; i <= N; i++) {
        if (is_prime[i]) count++;
    }
    
    return count;
}

double get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0;
}

int main(int argc, char **argv) {
    int iterations = 100;
    if (argc > 1) iterations = atoi(argv[1]);
    
    printf("Sieve of Eratosthenes - Specialized for N=%d\n", N);
    printf("Iterations: %d\n\n", iterations);
    printf("Optimizations applied:\n");
    printf("  - Constant propagation (N known at compile-time)\n");
    printf("  - Partial loop unrolling (first few iterations)\n");
    printf("  - Direct constant initialization\n");
    printf("  - Static array allocation\n\n");
    
    // Warm-up
    sieve_specialized_N10000();
    
    // Timed execution
    double total_time = 0.0;
    int result = 0;
    
    for (int i = 0; i < iterations; i++) {
        double start = get_time_ms();
        result = sieve_specialized_N10000();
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
