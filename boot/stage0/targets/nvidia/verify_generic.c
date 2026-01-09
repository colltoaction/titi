// Generic Prime Sieve - CPU Implementation for Verification
// Compile: gcc -O2 prime_sieve_generic.c -o prime_sieve_generic
// Run: ./prime_sieve_generic 100
//      ./prime_sieve_generic 500
//      ./prime_sieve_generic 1000
//      ./prime_sieve_generic 5000

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

double get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0;
}

// Generic sieve algorithm (what GPU generic kernel would do)
int count_primes_sieve(int limit) {
    int count = 0;
    
    // Simple trial division sieve
    for (int n = 2; n <= limit; n++) {
        int is_prime = 1;
        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) {
                is_prime = 0;
                break;
            }
        }
        if (is_prime) {
            count++;
        }
    }
    
    return count;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <limit>\n", argv[0]);
        printf("Example: %s 1000\n", argv[0]);
        return 1;
    }
    
    int limit = atoi(argv[1]);
    
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║  GENERIC Prime Sieve - CPU Simulation                     ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    printf("Computing primes up to %d using generic algorithm...\n", limit);
    
    // Warm-up
    count_primes_sieve(limit);
    
    // Timed runs (average of 10)
    double total_time = 0.0;
    int result = 0;
    
    for (int i = 0; i < 10; i++) {
        double start = get_time_ms();
        result = count_primes_sieve(limit);
        double end = get_time_ms();
        total_time += (end - start);
    }
    
    double avg_time = total_time / 10.0;
    
    printf("\n");
    printf("Results:\n");
    printf("  Primes found: %d\n", result);
    printf("  Average time: %.4f ms (over 10 iterations)\n", avg_time);
    printf("  Total time:   %.4f ms\n", total_time);
    printf("\n");
    printf("Algorithm: O(n√n) trial division\n");
    printf("Complexity: Scales with problem size\n");
    
    return 0;
}
