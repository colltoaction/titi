#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "rapidhash.h"

// Prototypes for supercompiled functions
uint64_t rapidhash_spec_8(const void *key);
uint64_t rapidhash_spec_16(const void *key);
uint64_t rapidhash_spec_24(const void *key);
uint64_t rapidhash_spec_32(const void *key);
uint64_t rapidhash_spec_48(const void *key);
uint64_t rapidhash_spec_64(const void *key);
uint64_t rapidhash_spec_128(const void *key);

void print_hash(const char *label, uint64_t hash) {
    printf("%-20s: 0x%016lx\n", label, hash);
}

int main(int argc, char **argv) {
    if (argc > 1) {
        char *key = argv[1];
        size_t len = strlen(key);
        printf("User Key: \"%s\" (len=%zu)\n", key, len);
        
        // Calculate Generic Hash (Runtime)
        uint64_t generic_hash = rapidhash(key, len);
        print_hash("rapidhash_generic", generic_hash);

        // Calculate Specialized Hash (if available)
        if (len == 8) {
            uint64_t spec_hash = rapidhash_spec_8(key);
            print_hash("rapidhash_spec_8", spec_hash);
        } else if (len == 16) {
            uint64_t spec_hash = rapidhash_spec_16(key);
            print_hash("rapidhash_spec_16", spec_hash);
        } else if (len == 24) {
            uint64_t spec_hash = rapidhash_spec_24(key);
            print_hash("rapidhash_spec_24", spec_hash);
        } else if (len == 32) {
            uint64_t spec_hash = rapidhash_spec_32(key);
            print_hash("rapidhash_spec_32", spec_hash);
        } else if (len == 48) {
            uint64_t spec_hash = rapidhash_spec_48(key);
            print_hash("rapidhash_spec_48", spec_hash);
        } else if (len == 64) {
            uint64_t spec_hash = rapidhash_spec_64(key);
            print_hash("rapidhash_spec_64", spec_hash);
        } else if (len == 128) {
            uint64_t spec_hash = rapidhash_spec_128(key);
            print_hash("rapidhash_spec_128", spec_hash);
        } else {
            printf("No specialized kernel pre-compiled for length %zu.\n", len);
        }
        return 0;
    }

    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║  TITI RAPIDHASH: Supercompiled ARM64 Target (M1/M2)        ║\n");
    printf("║  Optimized O(1) straight-line execution                    ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");

    const char *data_128 = "rapidhash is a very fast, high quality, platform-independent hashing algorithm. This 128-byte block is hashed with O(1) logic.";
    const char *data_64  = "rapidhash uses specialized C morphisms for maximal throughput.";
    const char *data_48  = "forty-eight-byte-string-for-hash-verification!!!";
    const char *data_32  = "titi-supercompilation-common-32";
    const char *data_24  = "twenty-four-byte-string!";
    const char *data_16  = "sixteen-bytes-sc";
    const char *data_8   = "eight-sc";

    printf("🚀 Executing Supercompiled Morphisms:\n\n");

    print_hash("rapidhash_spec_8",   rapidhash_spec_8(data_8));
    print_hash("rapidhash_spec_16",  rapidhash_spec_16(data_16));
    print_hash("rapidhash_spec_24",  rapidhash_spec_24(data_24));
    print_hash("rapidhash_spec_32",  rapidhash_spec_32(data_32));
    print_hash("rapidhash_spec_48",  rapidhash_spec_48(data_48));
    print_hash("rapidhash_spec_64",  rapidhash_spec_64(data_64));
    print_hash("rapidhash_spec_128", rapidhash_spec_128(data_128));

    printf("\n✅ Success: ARM64 target utilized O(1) specialized kernels.\n");

    return 0;
}
