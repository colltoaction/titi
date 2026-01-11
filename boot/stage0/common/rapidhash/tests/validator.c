#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <stdint.h>
#include "../rapidhash.h"

// Specialized headers will be generated and included here
#include "specialized_hashes.h"

double get_time_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1e9 + (double)ts.tv_nsec;
}

typedef struct {
    const char *id;
    const char *input;
    size_t len;
    uint64_t expected;
    uint64_t (*generic_func)(const void*, size_t);
    uint64_t (*spec_func)(const void*);
} TestCase;

void run_test(TestCase *tc) {
    uint64_t hash_gen = tc->generic_func(tc->input, tc->len);
    uint64_t hash_spec = tc->spec_func(tc->input);

    printf("  - id: \"%s\"\n", tc->id);
    printf("    input: \"%s\"\n", tc->input);
    printf("    length: %zu\n", tc->len);
    printf("    expected_hash: \"0x%lx\"\n", tc->expected);
    printf("    actual_generic: \"0x%lx\"\n", hash_gen);
    printf("    actual_specialized: \"0x%lx\"\n", hash_spec);
    
    int correctness = (hash_gen == tc->expected && hash_spec == tc->expected);
    printf("    correctness: %s\n", correctness ? "PASS" : "FAIL");

    // Micro-benchmark
    int iterations = 1000000;
    double start, end;

    // Warmup
    for(int i=0; i<1000; i++) tc->generic_func(tc->input, tc->len);
    
    start = get_time_ns();
    for(int i=0; i<iterations; i++) tc->generic_func(tc->input, tc->len);
    end = get_time_ns();
    double gen_time = (end - start) / iterations;

    // Warmup
    for(int i=0; i<1000; i++) tc->spec_func(tc->input);

    start = get_time_ns();
    for(int i=0; i<iterations; i++) tc->spec_func(tc->input);
    end = get_time_ns();
    double spec_time = (end - start) / iterations;

    printf("    generic_latency_ns: %.2f\n", gen_time);
    printf("    specialized_latency_ns: %.2f\n", spec_time);
    printf("    speedup: %.2fx\n", gen_time / spec_time);
}

int main() {
    printf("rapidhash_validation_results:\n");
    printf("  timestamp: \"%ld\"\n", time(NULL));
    printf("  measurements:\n");

    TestCase cases[] = {
        {"short_string", "titi", 4, 0xf6f293870d9389a9, rapidhash, rapidhash_spec_4},
        {"medium_string", "https://github.com/Nicoshev/rapidhash", 37, 0x6eb344e7ceeda9c9, rapidhash, rapidhash_spec_37},
        {"long_string", "rapidhash is a very fast, high quality, platform-independent hashing algorithm based on wyhash.", 93, 0xd53fed46d5026118, rapidhash, rapidhash_spec_93}
    };

    for (int i = 0; i < 3; i++) {
        run_test(&cases[i]);
    }

    return 0;
}
