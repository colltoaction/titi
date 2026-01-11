// Specialized rapidhash for len = 128
#include <stdint.h>
#include "rapidhash.h"

uint64_t rapidhash_spec_128(const void *key) {
    const uint8_t *p = (const uint8_t *)key;
    uint64_t seed = 0;
    const uint64_t *secret = rapid_secret;
    seed ^= rapid_mix(seed ^ secret[2], secret[1]);
    uint64_t a = 0, b = 0;
    size_t i = 128;
    uint64_t see1 = seed, see2 = seed, see3 = seed, see4 = seed, see5 = seed, see6 = seed;
    seed = rapid_mix(rapid_read64(p + 0) ^ secret[0], rapid_read64(p + 8) ^ seed);
    see1 = rapid_mix(rapid_read64(p + 16) ^ secret[1], rapid_read64(p + 24) ^ see1);
    see2 = rapid_mix(rapid_read64(p + 32) ^ secret[2], rapid_read64(p + 40) ^ see2);
    see3 = rapid_mix(rapid_read64(p + 48) ^ secret[3], rapid_read64(p + 56) ^ see3);
    see4 = rapid_mix(rapid_read64(p + 64) ^ secret[4], rapid_read64(p + 72) ^ see4);
    see5 = rapid_mix(rapid_read64(p + 80) ^ secret[5], rapid_read64(p + 88) ^ see5);
    see6 = rapid_mix(rapid_read64(p + 96) ^ secret[6], rapid_read64(p + 104) ^ see6);
    seed ^= see1 ^ see2 ^ see3 ^ see4 ^ see5 ^ see6;
    p += 112;
    a = rapid_read64(p + 0) ^ 128;
    b = rapid_read64(p + 8);
    a ^= secret[1];
    b ^= seed;
    rapid_mum(&a, &b);
    return rapid_mix(a ^ secret[7], b ^ secret[1] ^ 128);
}
