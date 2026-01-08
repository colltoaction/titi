#include <stdio.h>
#include <stdlib.h>

void generate_ptx(FILE *out) {
    fprintf(out, ".version 7.0\n");
    fprintf(out, ".target sm_50\n");
    fprintf(out, ".address_size 64\n");
    fprintf(out, "\n");
    fprintf(out, ".visible .entry titi_kernel(\n");
    fprintf(out, "    .param .u64 out_ptr\n");
    fprintf(out, ")\n");
    fprintf(out, "{\n");
    fprintf(out, "    .reg .u64 %%rd<2>;\n");
    fprintf(out, "    .reg .u32 %%r<20>;\n");
    fprintf(out, "    \n");
    fprintf(out, "    ld.param.u64 %%rd1, [out_ptr];\n");
    fprintf(out, "    \n");
    fprintf(out, "    // \"TITI: - .. - ..\"\n");
    fprintf(out, "    mov.u32 %%r1, 0x54; st.global.u8 [%%rd1], %%r1;    // T\n");
    fprintf(out, "    mov.u32 %%r1, 0x49; st.global.u8 [%%rd1+1], %%r1;  // I\n");
    fprintf(out, "    mov.u32 %%r1, 0x54; st.global.u8 [%%rd1+2], %%r1;  // T\n");
    fprintf(out, "    mov.u32 %%r1, 0x49; st.global.u8 [%%rd1+3], %%r1;  // I\n");
    fprintf(out, "    mov.u32 %%r1, 0x3A; st.global.u8 [%%rd1+4], %%r1;  // :\n");
    fprintf(out, "    mov.u32 %%r1, 0x20; st.global.u8 [%%rd1+5], %%r1;  //  \n");
    fprintf(out, "    mov.u32 %%r1, 0x2D; st.global.u8 [%%rd1+6], %%r1;  // -\n");
    fprintf(out, "    mov.u32 %%r1, 0x20; st.global.u8 [%%rd1+7], %%r1;  //  \n");
    fprintf(out, "    mov.u32 %%r1, 0x2E; st.global.u8 [%%rd1+8], %%r1;  // .\n");
    fprintf(out, "    mov.u32 %%r1, 0x2E; st.global.u8 [%%rd1+9], %%r1;  // .\n");
    fprintf(out, "    mov.u32 %%r1, 0x20; st.global.u8 [%%rd1+10], %%r1; //  \n");
    fprintf(out, "    mov.u32 %%r1, 0x2D; st.global.u8 [%%rd1+11], %%r1; // -\n");
    fprintf(out, "    mov.u32 %%r1, 0x20; st.global.u8 [%%rd1+12], %%r1; //  \n");
    fprintf(out, "    mov.u32 %%r1, 0x2E; st.global.u8 [%%rd1+13], %%r1; // .\n");
    fprintf(out, "    mov.u32 %%r1, 0x2E; st.global.u8 [%%rd1+14], %%r1; // .\n");
    fprintf(out, "    mov.u32 %%r1, 0x00; st.global.u8 [%%rd1+15], %%r1; // \\0\n");
    fprintf(out, "    \n");
    fprintf(out, "    ret;\n");
    fprintf(out, "}\n");
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <output.ptx>\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "w");
    if (!f) return 1;
    printf("# Generating PTX kernel for RTX bootstrap...\n");
    generate_ptx(f);
    fclose(f);
    printf("# Done. Saved to %s\n", argv[1]);
    return 0;
}
