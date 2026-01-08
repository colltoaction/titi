#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../core/automata.h"

// Hack: Externs from sh_grammar.c
// Note: We need to compile sh_grammar.c in a way that it exposes these, or include it directly.
// Including C file is ugly but effectively gives us access to static variables if we change them to non-static.
// For now, let's assume we link against it and these are accessible.
// Since they are defined in sh_grammar.c, we need to modify sh_grammar.c to not be static, or just include it here (simpler for now).

// We'll define a macro to prevent sh_grammar.c from defining main or conflicting things if any.
#define GENERATOR_MODE
#include "../core/sh_grammar.c"

void print_static_tables() {
    printf("// Auto-generated static shell grammar tables\n");
    printf("#include \"automata.h\"\n\n");
    
    // 1. Serialize Rules metadata
    printf("// Rules\n");
    printf("typedef struct { char *name; int start_state_id; int end_state_id; } StaticRule;\n");
    printf("static const StaticRule static_rules[] = {\n");
    for (int i = 0; i < rule_count; i++) {
        printf("    { \"%s\", %d, %d },\n", 
            rules[i].name, 
            rules[i].nfa.start->id, 
            rules[i].nfa.end->id);
    }
    printf("};\n");
    printf("static const int static_rule_count = %d;\n\n", rule_count);

    // 2. Serialize States and Transitions
    // We need to linearize transitions.
    // For each state, we store offset and count into a global transition array.
    
    // Count total transitions
    int total_transitions = 0;
    State *s = ctx.states; // Assuming ctx.states is a linked list of ALL states?
    // Wait, fa_new_state adds to ctx->states linked list (LBuf style).
    // But list order is reverse allocation order (LIFO). IDs are incremental.
    // We want to access states by ID efficiently.
    // Since IDs are 0..state_count-1, let's build an array of pointers first.
    
    State **state_map = calloc(ctx.state_count, sizeof(State*));
    State *curr = ctx.states;
    while (curr) {
        state_map[curr->id] = curr;
        curr = curr->next_alloc;
    }

    // Pass 1: Count transitions
    for (int i = 0; i < ctx.state_count; i++) {
        State *st = state_map[i];
        if (!st) continue; // Should not happen
        Transition *t = st->outs;
        while (t) {
            total_transitions++;
            t = t->next;
        }
    }

    // Print Transitions Array
    printf("// Transitions\n");
    printf("typedef struct { int type; int val; int target_id; const char *rule_name; } StaticTransition;\n");
    printf("static const StaticTransition static_transitions[] = {\n");
    
    int transition_offsets[ctx.state_count];
    int transition_counts[ctx.state_count];
    int current_offset = 0;
    
    for (int i = 0; i < ctx.state_count; i++) {
        State *st = state_map[i];
        transition_offsets[i] = current_offset;
        int cnt = 0;
        if (st) {
            Transition *t = st->outs;
            while (t) {
                // escape rule_name
                char *rname = "NULL";
                if (t->rule_name) {
                    // quote it
                    rname = malloc(strlen(t->rule_name) + 3);
                    sprintf(rname, "\"%s\"", t->rule_name);
                }
                
                printf("    { %d, %d, %d, %s }, // Idx %d (From State %d)\n", 
                    t->type, t->val, t->target->id, rname, current_offset + cnt, i);
                
                if (t->rule_name) free(rname);
                cnt++;
                t = t->next;
            }
        }
        transition_counts[i] = cnt;
        current_offset += cnt;
    }
    printf("};\n\n");

    // Print States Array
    printf("// States\n");
    printf("typedef struct { int id; int trans_offset; int trans_count; int is_final; } StaticState;\n");
    printf("static const StaticState static_states[] = {\n");
    for (int i = 0; i < ctx.state_count; i++) {
         State *st = state_map[i];
         printf("    { %d, %d, %d, %d },\n", i, transition_offsets[i], transition_counts[i], st ? st->is_final : 0);
    }
    printf("};\n");
    printf("static const int static_state_count = %d;\n", ctx.state_count);

    free(state_map);
}

int main() {
    // Initialize Grammar (builds the graph in memory)
    sh_grammar_init();
    
    // Dump to stdout
    print_static_tables();
    
    return 0;
}
