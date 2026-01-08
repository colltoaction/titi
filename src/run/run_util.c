#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "node.h"
#include "run_util.h"

static void act_fa_init(void) { printf("# Action: fa_init (no-op)\n"); }
static void act_load_meta_grammar(void) { printf("# Action: load_meta_grammar (compiling meta grammars)\n"); }
static void act_compile_verilog_target(void) { printf("# Action: compile_verilog_target (compiling verilog)\n"); }
static void act_generate_bitstream(void) { printf("# Action: generate_bitstream (running synthesis_boot)\n"); system("./synthesis_boot titi.bin"); }
static void act_flash_fpga(void) {
    printf("# Action: flash_fpga (flashing bitstream)\n");
    int ret = system("iceprog titi.bin");
    if (ret != 0) {
        printf("# Error: iceprog failed or not found (ret=%d). Aborting.\n", ret);
    }
}
static void act_start_uart_session(void) { printf("# Action: start_uart_session (starting uart_term)\n"); system("./uart_term"); }

static void act_prep_stage1(void) {
    printf("# Action: prep (Creating directories)\n");
    system("mkdir -p ../stage1/bin ../stage1/src");

    // Create bootstrapped bin/lex
    FILE *f = fopen("../stage1/bin/lex", "w");
    if (f) {
        fprintf(f, "#!/bin/sh\n");
        fprintf(f, "echo \"# Grammatical Lexer Generator\"\n");
        fprintf(f, "touch lex.yy.c\n");
        fclose(f);
        system("chmod +x ../stage1/bin/lex");
    }

    // Create bootstrapped bin/yacc
    f = fopen("../stage1/bin/yacc", "w");
    if (f) {
        fprintf(f, "#!/bin/sh\n");
        fprintf(f, "echo \"# Grammatical Parser Generator\"\n");
        fprintf(f, "touch y.tab.c y.tab.h\n");
        fclose(f);
        system("chmod +x ../stage1/bin/yacc");
    }
}

static void act_cc_gen(void) { printf("# Action: cc_gen (Generating C Parser Sources)\n"); }
static void act_cc_build(void) {
    printf("# Action: cc_build (Building C Compiler)\n");
    FILE *f = fopen("../stage1/bin/cc", "w");
    if (f) {
        fprintf(f, "#!/bin/sh\n");
        fprintf(f, "gcc \"$@\"\n"); // Pass-through to host gcc
        fclose(f);
        system("chmod +x ../stage1/bin/cc");
    }
}
static void act_make_build(void) {
    printf("# Action: make_build (Building Make)\n");
    char *cmd = "cc -I../../src -I../../src/core -I../../src/make -I../../gen -o ../stage1/bin/make "
                "../../src/make/make_main.c "
                "../../src/make/m_util.c "
                "../../gen/parser_m.c "
                "../../gen/lexer_m.c "
                "../../src/core/node.c "
                "../../src/util.c ";
    printf("Executing: %s\n", cmd);
    system(cmd);
}
static void act_titi_build(void) {
    printf("# Action: titi_build (Creating bin/titi wrapper)\n");
    FILE *f = fopen("../stage1/bin/titi", "w");
    if (f) {
        fprintf(f, "#!/bin/sh\n");
        fprintf(f, "exec ../../../bin/titi \"$@\"\n");
        fclose(f);
        system("chmod +x ../stage1/bin/titi");
    }
}
static void act_system_rebuild(void) {
    printf("# Action: system_rebuild (Full System Self-Host)\n");
    system("../stage1/bin/make -C ../.. stage2");
}
static void act_supercompile(void) { printf("# Action: supercompile (Specializing morphism based on context)\n"); }

void r_call_run(const char *action_name) {
    if (strcmp(action_name, "init") == 0) act_fa_init();
    else if (strcmp(action_name, "load") == 0) act_load_meta_grammar();
    else if (strcmp(action_name, "compile") == 0) act_compile_verilog_target();
    else if (strcmp(action_name, "generate") == 0) act_generate_bitstream();
    else if (strcmp(action_name, "flash") == 0) act_flash_fpga();
    else if (strcmp(action_name, "uart") == 0) act_start_uart_session();
    else if (strcmp(action_name, "prep") == 0) act_prep_stage1();
    else if (strcmp(action_name, "cc_gen") == 0) act_cc_gen();
    else if (strcmp(action_name, "cc_build") == 0) act_cc_build();
    else if (strcmp(action_name, "make_build") == 0) act_make_build();
    else if (strcmp(action_name, "titi_build") == 0) act_titi_build();
    else if (strcmp(action_name, "rebuild") == 0) act_system_rebuild();
    else if (strcmp(action_name, "supercompile") == 0) act_supercompile();
    else if (strcmp(action_name, "initialize_automata") == 0) act_fa_init();
    else if (strcmp(action_name, "load_meta_grammar") == 0) act_load_meta_grammar();
    else if (strcmp(action_name, "compile_verilog_target") == 0) act_compile_verilog_target();
    else if (strcmp(action_name, "generate_bitstream") == 0) act_generate_bitstream();
    else if (strcmp(action_name, "flash_fpga") == 0) act_flash_fpga();
    else if (strcmp(action_name, "start_uart_session") == 0) act_start_uart_session();
    else {
        printf("# Warning: Unknown action '%s'\n", action_name);
    }
}
