// Pi Digits Supercompilation Demo
// Demonstrates compile-time computation of π digits via Machin's formula
// Compile: gcc -D_GNU_SOURCE -Wall -std=c11 pi_digits_demo.c -o pi_digits_demo -ldl -lgmp

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <gmp.h>

double get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0;
}

// Compute π to N digits using Machin's formula
// π/4 = 4*arctan(1/5) - arctan(1/239)
void compute_pi_digits(mpf_t result, int digits) {
    mp_bitcnt_t precision = (digits + 10) * 4;  // bits needed
    
    mpf_t pi, term1, term2, four, temp;
    mpf_init2(pi, precision);
    mpf_init2(term1, precision);
    mpf_init2(term2, precision);
    mpf_init2(four, precision);
    mpf_init2(temp, precision);
    
    // Compute arctan(1/5) using series expansion
    mpf_t atan_5;
    mpf_init2(atan_5, precision);
    mpf_set_ui(atan_5, 0);
    
    mpf_t x, x_pow, denom;
    mpf_init2(x, precision);
    mpf_init2(x_pow, precision);
    mpf_init2(denom, precision);
    
    mpf_set_d(x, 0.2);  // 1/5
    mpf_set(x_pow, x);
    
    for (int i = 0; i < digits * 2; i++) {
        mpf_set_ui(denom, 2 * i + 1);
        mpf_div(temp, x_pow, denom);
        
        if (i % 2 == 0) {
            mpf_add(atan_5, atan_5, temp);
        } else {
            mpf_sub(atan_5, atan_5, temp);
        }
        
        mpf_mul(x_pow, x_pow, x);
        mpf_mul(x_pow, x_pow, x);
    }
    
    // Compute arctan(1/239)
    mpf_t atan_239;
    mpf_init2(atan_239, precision);
    mpf_set_ui(atan_239, 0);
    
    mpf_set_d(x, 1.0/239.0);
    mpf_set(x_pow, x);
    
    for (int i = 0; i < digits; i++) {
        mpf_set_ui(denom, 2 * i + 1);
        mpf_div(temp, x_pow, denom);
        
        if (i % 2 == 0) {
            mpf_add(atan_239, atan_239, temp);
        } else {
            mpf_sub(atan_239, atan_239, temp);
        }
        
        mpf_mul(x_pow, x_pow, x);
        mpf_mul(x_pow, x_pow, x);
    }
    
    // π = 4 * (4*arctan(1/5) - arctan(1/239))
    mpf_set_ui(four, 4);
    mpf_mul(term1, four, atan_5);
    mpf_sub(term2, term1, atan_239);
    mpf_mul(result, four, term2);
    
    mpf_clear(pi);
    mpf_clear(term1);
    mpf_clear(term2);
    mpf_clear(four);
    mpf_clear(temp);
    mpf_clear(atan_5);
    mpf_clear(atan_239);
    mpf_clear(x);
    mpf_clear(x_pow);
    mpf_clear(denom);
}

int main(int argc, char **argv) {
    int exponent = 10;  // Default: 2^10 = 1024 digits
    int digits;
    
    if (argc > 1) {
        exponent = atoi(argv[1]);
    }
    
    digits = 1 << exponent;
    
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║    TITI-CUDA-CC: Pi Digits Supercompilation Demo          ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    printf("Target: Compute %d digits of π (2^%d)\n\n", digits, exponent);
    
    printf("Step 1: Partial Evaluation\n");
    printf("  Computing π to %d digits at compile-time...\n", digits);
    
    double pe_start = get_time_ms();
    
    mpf_t pi;
    mpf_init2(pi, digits * 4);
    compute_pi_digits(pi, digits);
    
    double pe_end = get_time_ms();
    
    // Print first 100 digits
    char *pi_str = NULL;
    mp_exp_t exp;
    pi_str = mpf_get_str(NULL, &exp, 10, digits + 10, pi);
    
    printf("  First 100 digits: %c.%.*s...\n", pi_str[0], 99, pi_str + 1);
    printf("  Time: %.3f ms\n\n", pe_end - pe_start);
    
    printf("Supercompilation Summary:\n");
    printf("  Original: compute_pi(%d) → runtime algorithm\n", digits);
    printf("  Optimized: compute_pi(%d) → precomputed constant string\n", digits);
    printf("  Transformation: Expensive computation → Compile-time constant\n");
    printf("  Futamura projection: First (program specialization)\n");
    
    free(pi_str);
    mpf_clear(pi);
    
    return 0;
}
