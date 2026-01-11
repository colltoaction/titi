// Specialized rapidhash for len = 16
#include <stdint.h>
#include "rapidhash.h"

uint64_t rapidhash_spec_16(const void *key) {
    const uint8_t *p = (const uint8_t *)key;
    uint64_t seed = 0;
    const uint64_t *secret = rapid_secret;
    seed ^= rapid_mix(seed ^ secret[2], secret[1]);
    uint64_t a = 0, b = 0;
    size_t i = 16;
    seed ^= 16;
    a = rapid_read64(p);
    b = rapid_read64(p + 8);
    a ^= secret[1];
    b ^= seed;
    rapid_mum(&a, &b);
    return rapid_mix(a ^ secret[7], b ^ secret[1] ^ 16);
}
