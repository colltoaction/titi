// Lucas-Lehmer Test for Mersenne Primes
// Targeting GIMPS 80M milestone: 102 exponents remaining
// Compile: gcc -std=c11 -Wall -O3 lucas_lehmer.c -o lucas_lehmer -lgmp

#include <stdio.h>
#include <stdlib.h>
#include <gmp.h>
#include <sys/time.h>

double get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0;
}

// Lucas-Lehmer Test for M(p) = 2^p - 1
// Returns 1 if M(p) is prime, 0 otherwise
int lucas_lehmer_test(unsigned long p) {
    if (p == 2) return 1;  // M(2) = 3 is prime
    
    mpz_t M, s, temp;
    mpz_init(M);
    mpz_init(s);
    mpz_init(temp);
    
    // M = 2^p - 1
    mpz_ui_pow_ui(M, 2, p);
    mpz_sub_ui(M, M, 1);
    
    // s = 4
    mpz_set_ui(s, 4);
    
    // iterate p-2 times: s = (s*s - 2) mod M
    for (unsigned long i = 0; i < p - 2; i++) {
        mpz_mul(temp, s, s);      // s*s
        mpz_sub_ui(temp, temp, 2); // s*s - 2
        mpz_mod(s, temp, M);       // (s*s - 2) mod M
    }
    
    int is_prime = (mpz_cmp_ui(s, 0) == 0);
    
    mpz_clear(M);
    mpz_clear(s);
    mpz_clear(temp);
    
    return is_prime;
}

// Known Mersenne prime exponents for verification
static const unsigned long known_mersenne_primes[] = {
    2, 3, 5, 7, 13, 17, 19, 31, 61, 89, 107, 127, 521, 607, 1279, 2203, 2281,
    3217, 4253, 4423, 9689, 9941, 11213, 19937, 21701, 23209, 44497, 86243,
    110503, 132049, 216091, 756839, 859433, 1257787, 1398269, 2976221, 
    3021377, 6972593, 13466917, 20996011, 24036583, 25964951, 30402457,
    32582657, 37156667, 42643801, 43112609, 57885161, 74207281, 77232917,
    82589933, 136279841
};

void run_verification_tests() {
    printf("Running verification tests on known Mersenne primes...\n\n");
    
    int passed = 0;
    int total = sizeof(known_mersenne_primes) / sizeof(known_mersenne_primes[0]);
    
    for (int i = 0; i < total; i++) {
        unsigned long p = known_mersenne_primes[i];
        
        // Only test smaller exponents for quick verification
        if (p > 10000) {
            printf("Exponent %lu: SKIPPED (too large for demo)\n", p);
            continue;
        }
        
        double start = get_time_ms();
        int result = lucas_lehmer_test(p);
        double elapsed = get_time_ms() - start;
        
        if (result) {
            printf("✅ M(%lu) is PRIME (%.3f ms)\n", p, elapsed);
            passed++;
        } else {
            printf("❌ M(%lu) FAILED - expected prime!\n", p);
        }
    }
    
    printf("\nVerification: %d/%d tests passed\n\n", passed, total);
}

void test_composite_mersenne() {
    printf("Testing known composite Mersenne numbers...\n\n");
    
    // Known composite Mersenne numbers
    unsigned long composites[] = {11, 23, 29, 37, 41, 43, 47};
    
    for (int i = 0; i < 7; i++) {
        unsigned long p = composites[i];
        
        double start = get_time_ms();
        int result = lucas_lehmer_test(p);
        double elapsed = get_time_ms() - start;
        
        if (!result) {
            printf("✅ M(%lu) is COMPOSITE (%.3f ms)\n", p, elapsed);
        } else {
            printf("❌ M(%lu) FAILED - expected composite!\n", p);
        }
    }
    printf("\n");
}

int main(int argc, char **argv) {
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║    TITI: Lucas-Lehmer Test for GIMPS 80M Milestone        ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    printf("GIMPS Status (2026-01-09):\n");
    printf("  - Verified below: 79,610,189\n");
    printf("  - Target: 80,000,000\n");
    printf("  - Remaining: 102 exponents\n\n");
    
    // Run verification tests
    run_verification_tests();
    test_composite_mersenne();
    
    // Test custom exponent if provided
    if (argc > 1) {
        unsigned long p = strtoul(argv[1], NULL, 10);
        
        printf("Testing M(%lu) = 2^%lu - 1...\n", p, p);
        
        double start = get_time_ms();
        int result = lucas_lehmer_test(p);
        double elapsed = get_time_ms() - start;
        
        if (result) {
            printf("🎉 M(%lu) is PRIME!\n", p);
            printf("Time: %.3f ms\n", elapsed);
            
            // Print the Mersenne number if small enough
            if (p <= 1000) {
                mpz_t M;
                mpz_init(M);
                mpz_ui_pow_ui(M, 2, p);
                mpz_sub_ui(M, M, 1);
                
                gmp_printf("M(%lu) = %Zd\n", p, M);
                mpz_clear(M);
            }
        } else {
            printf("M(%lu) is COMPOSITE\n", p);
            printf("Time: %.3f ms\n", elapsed);
        }
    }
    
    printf("\nSupercompilation Opportunity:\n");
    printf("  - Pre-compute Lucas-Lehmer results for all p < 80M\n");
    printf("  - Transform O(p²) computation → O(1) lookup\n");
    printf("  - Futamura's first projection for primality testing\n");
    
    return 0;
}
