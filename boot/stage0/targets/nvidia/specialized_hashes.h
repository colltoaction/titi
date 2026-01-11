#include "rapidhash.h"
// Specialized rapidhash for len = 4
#include <stdint.h>
#include "rapidhash.h"

uint64_t rapidhash_spec_4(const void *key) {
    const uint8_t *p = (const uint8_t *)key;
    uint64_t seed = 0;
    const uint64_t *secret = rapid_secret;
    seed ^= rapid_mix(seed ^ secret[2], secret[1]);
    uint64_t a = 0, b = 0;
    size_t i = 4;
    seed ^= 4;
    a = rapid_read32(p);
    b = rapid_read32(p + 0);
    a ^= secret[1];
    b ^= seed;
    rapid_mum(&a, &b);
    return rapid_mix(a ^ secret[7], b ^ secret[1] ^ 4);
}
// Specialized rapidhash for len = 37
#include <stdint.h>
#include "rapidhash.h"

uint64_t rapidhash_spec_37(const void *key) {
    const uint8_t *p = (const uint8_t *)key;
    uint64_t seed = 0;
    const uint64_t *secret = rapid_secret;
    seed ^= rapid_mix(seed ^ secret[2], secret[1]);
    uint64_t a = 0, b = 0;
    size_t i = 37;
    seed = rapid_mix(rapid_read64(p) ^ secret[2], rapid_read64(p + 8) ^ seed);
    seed = rapid_mix(rapid_read64(p + 16) ^ secret[2], rapid_read64(p + 24) ^ seed);
    a = rapid_read64(p + 21) ^ 37;
    b = rapid_read64(p + 29);
    a ^= secret[1];
    b ^= seed;
    rapid_mum(&a, &b);
    return rapid_mix(a ^ secret[7], b ^ secret[1] ^ 37);
}
// Specialized rapidhash for len = 93
#include <stdint.h>
#include "rapidhash.h"

uint64_t rapidhash_spec_93(const void *key) {
    const uint8_t *p = (const uint8_t *)key;
    uint64_t seed = 0;
    const uint64_t *secret = rapid_secret;
    seed ^= rapid_mix(seed ^ secret[2], secret[1]);
    uint64_t a = 0, b = 0;
    size_t i = 93;
    seed = rapid_mix(rapid_read64(p) ^ secret[2], rapid_read64(p + 8) ^ seed);
    seed = rapid_mix(rapid_read64(p + 16) ^ secret[2], rapid_read64(p + 24) ^ seed);
    seed = rapid_mix(rapid_read64(p + 32) ^ secret[1], rapid_read64(p + 40) ^ seed);
    seed = rapid_mix(rapid_read64(p + 48) ^ secret[1], rapid_read64(p + 56) ^ seed);
    seed = rapid_mix(rapid_read64(p + 64) ^ secret[2], rapid_read64(p + 72) ^ seed);
    a = rapid_read64(p + 77) ^ 93;
    b = rapid_read64(p + 85);
    a ^= secret[1];
    b ^= seed;
    rapid_mum(&a, &b);
    return rapid_mix(a ^ secret[7], b ^ secret[1] ^ 93);
}
