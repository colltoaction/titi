#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../rapidhash.h"

void generate_specialized_c(FILE *out, size_t len) {
    fprintf(out, "// Specialized rapidhash for len = %zu\n", len);
    fprintf(out, "#include <stdint.h>\n");
    fprintf(out, "#include \"rapidhash.h\"\n\n");
    fprintf(out, "uint64_t rapidhash_spec_%zu(const void *key) {\n", len);
    fprintf(out, "    const uint8_t *p = (const uint8_t *)key;\n");
    fprintf(out, "    uint64_t seed = 0;\n");
    fprintf(out, "    const uint64_t *secret = rapid_secret;\n");
    fprintf(out, "    seed ^= rapid_mix(seed ^ secret[2], secret[1]);\n");
    fprintf(out, "    uint64_t a = 0, b = 0;\n");
    fprintf(out, "    size_t i = %zu;\n", len);

    if (len <= 16) {
        if (len >= 4) {
            fprintf(out, "    seed ^= %zu;\n", len);
            if (len >= 8) {
                fprintf(out, "    a = rapid_read64(p);\n");
                fprintf(out, "    b = rapid_read64(p + %zu);\n", len - 8);
            } else {
                fprintf(out, "    a = rapid_read32(p);\n");
                fprintf(out, "    b = rapid_read32(p + %zu);\n", len - 4);
            }
        } else if (len > 0) {
            fprintf(out, "    a = (((uint64_t)p[0])<<45)|p[%zu];\n", len - 1);
            fprintf(out, "    b = p[%zu];\n", len >> 1);
        } else {
            fprintf(out, "    a = b = 0;\n");
        }
    } else {
        size_t rem = len;
        const char *p_off = "p";
        if (len > 112) {
            fprintf(out, "    uint64_t see1 = seed, see2 = seed, see3 = seed, see4 = seed, see5 = seed, see6 = seed;\n");
            int blocks = 0;
            while (rem > 112) {
                fprintf(out, "    seed = rapid_mix(rapid_read64(p + %d) ^ secret[0], rapid_read64(p + %d) ^ seed);\n", blocks * 112, blocks * 112 + 8);
                fprintf(out, "    see1 = rapid_mix(rapid_read64(p + %d) ^ secret[1], rapid_read64(p + %d) ^ see1);\n", blocks * 112 + 16, blocks * 112 + 24);
                fprintf(out, "    see2 = rapid_mix(rapid_read64(p + %d) ^ secret[2], rapid_read64(p + %d) ^ see2);\n", blocks * 112 + 32, blocks * 112 + 40);
                fprintf(out, "    see3 = rapid_mix(rapid_read64(p + %d) ^ secret[3], rapid_read64(p + %d) ^ see3);\n", blocks * 112 + 48, blocks * 112 + 56);
                fprintf(out, "    see4 = rapid_mix(rapid_read64(p + %d) ^ secret[4], rapid_read64(p + %d) ^ see4);\n", blocks * 112 + 64, blocks * 112 + 72);
                fprintf(out, "    see5 = rapid_mix(rapid_read64(p + %d) ^ secret[5], rapid_read64(p + %d) ^ see5);\n", blocks * 112 + 80, blocks * 112 + 88);
                fprintf(out, "    see6 = rapid_mix(rapid_read64(p + %d) ^ secret[6], rapid_read64(p + %d) ^ see6);\n", blocks * 112 + 96, blocks * 112 + 104);
                rem -= 112;
                blocks++;
            }
            fprintf(out, "    seed ^= see1 ^ see2 ^ see3 ^ see4 ^ see5 ^ see6;\n");
            fprintf(out, "    p += %d;\n", blocks * 112);
        }
        if (rem > 16) {
            fprintf(out, "    seed = rapid_mix(rapid_read64(p) ^ secret[2], rapid_read64(p + 8) ^ seed);\n");
            if (rem > 32) {
                fprintf(out, "    seed = rapid_mix(rapid_read64(p + 16) ^ secret[2], rapid_read64(p + 24) ^ seed);\n");
                if (rem > 48) {
                    fprintf(out, "    seed = rapid_mix(rapid_read64(p + 32) ^ secret[1], rapid_read64(p + 40) ^ seed);\n");
                    if (rem > 64) {
                        fprintf(out, "    seed = rapid_mix(rapid_read64(p + 48) ^ secret[1], rapid_read64(p + 56) ^ seed);\n");
                        if (rem > 80) {
                            fprintf(out, "    seed = rapid_mix(rapid_read64(p + 64) ^ secret[2], rapid_read64(p + 72) ^ seed);\n");
                            if (rem > 96) {
                                fprintf(out, "    seed = rapid_mix(rapid_read64(p + 80) ^ secret[1], rapid_read64(p + 88) ^ seed);\n");
                            }
                        }
                    }
                }
            }
        }
        fprintf(out, "    a = rapid_read64(p + %zu) ^ %zu;\n", rem - 16, len);
        fprintf(out, "    b = rapid_read64(p + %zu);\n", rem - 8);
    }

    fprintf(out, "    a ^= secret[1];\n");
    fprintf(out, "    b ^= seed;\n");
    fprintf(out, "    rapid_mum(&a, &b);\n");
    fprintf(out, "    return rapid_mix(a ^ secret[7], b ^ secret[1] ^ %zu);\n", len);
    fprintf(out, "}\n");
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <len>\n", argv[0]);
        return 1;
    }
    size_t len = atoll(argv[1]);
    generate_specialized_c(stdout, len);
    return 0;
}
