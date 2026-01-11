#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../rapidhash.h"

// Generate PTX code for a specialized rapidhash result
void generate_specialized_ptx(FILE *out, uint64_t hash_val) {
    fprintf(out, ".version 7.0\n");
    fprintf(out, ".target sm_50\n");
    fprintf(out, ".address_size 64\n\n");
    fprintf(out, ".visible .entry rapidhash_specialized(\n");
    fprintf(out, "    .param .u64 out_ptr\n");
    fprintf(out, ")\n{\n");
    fprintf(out, "    .reg .u64 %%rd<3>;\n\n");
    fprintf(out, "    ld.param.u64 %%rd1, [out_ptr];\n\n");
    fprintf(out, "    // Supercompiled: Result pre-computed at compile-time\n");
    fprintf(out, "    mov.u64 %%rd2, 0x%lx;\n", hash_val);
    fprintf(out, "    st.global.u64 [%%rd1], %%rd2;\n");
    fprintf(out, "\n    ret;\n}\n");
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <string_to_hash>\n", argv[0]);
        return 1;
    }

    const char *input = argv[1];
    uint64_t hash = rapidhash(input, strlen(input));

    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║  RAPIDHASH SUPERCOMPILER: Specialized GPU Hashing          ║\n");
    printf("║  Input: \"%s\"\n", input);
    printf("║  Computed Hash: 0x%lx\n", hash);
    printf("╚════════════════════════════════════════════════════════════╝\n\n");

    FILE *f = fopen("rapidhash_specialized.ptx", "w");
    if (!f) return 1;
    generate_specialized_ptx(f, hash);
    fclose(f);

    printf("✅ Generated rapidhash_specialized.ptx\n");
    printf("   This kernel contains a single constant load, effectively O(1).\n");
    
    return 0;
}
