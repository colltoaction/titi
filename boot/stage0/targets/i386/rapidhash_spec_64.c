// Specialized rapidhash for len = 64
#include <stdint.h>
#include "rapidhash.h"

uint64_t rapidhash_spec_64(const void *key) {
    const uint8_t *p = (const uint8_t *)key;
    uint64_t seed = 0;
    const uint64_t *secret = rapid_secret;
    seed ^= rapid_mix(seed ^ secret[2], secret[1]);
    uint64_t a = 0, b = 0;
    size_t i = 64;
    seed = rapid_mix(rapid_read64(p) ^ secret[2], rapid_read64(p + 8) ^ seed);
    seed = rapid_mix(rapid_read64(p + 16) ^ secret[2], rapid_read64(p + 24) ^ seed);
    seed = rapid_mix(rapid_read64(p + 32) ^ secret[1], rapid_read64(p + 40) ^ seed);
    a = rapid_read64(p + 48) ^ 64;
    b = rapid_read64(p + 56);
    a ^= secret[1];
    b ^= seed;
    rapid_mum(&a, &b);
    return rapid_mix(a ^ secret[7], b ^ secret[1] ^ 64);
}
