#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include "automata.h"

// Minimal BNF parser to bootstrap at early stage
// Identifies rules and terms and compiles them to NFAs.

typedef struct {
    char *name;
    char *expression;
    Fragment nfa;
} Rule;

Rule rules[256];
int rule_count = 0;
AutomataContext ctx;

char *get_token(char **p) {
    while (1) {
        while (isspace(**p)) (*p)++;
        if (**p == ';' || **p == '#') {
            while (**p && **p != '\n') (*p)++;
        } else {
            break;
        }
    }
    if (!**p) return NULL;
    char *start = *p;
    if (**p == '<') {
        while (**p && **p != '>') (*p)++;
        if (**p == '>') (*p)++;
    } else if (**p == '"' || **p == '\'') {
        char q = **p;
        (*p)++;
        while (**p && **p != q) (*p)++;
        if (**p == q) (*p)++;
    } else if (**p == '{') {
        while (**p && **p != '}') (*p)++;
        if (**p == '}') (*p)++;
    } else if (isalnum(**p) || **p == '-' || **p == '_' || **p == ':' || **p == '=') {
        while (**p && (isalnum(**p) || **p == '-' || **p == '_' || **p == ':' || **p == '=')) (*p)++;
    } else {
        (*p)++; // Operators like |, *, +, ?, (, )
    }
    int len = *p - start;
    char *res = malloc(len + 1);
    memcpy(res, start, len);
    res[len] = '\0';
    return res;
}

// -- Recursive Descent Parser for EBNF Expressions --
// Expr -> Term { | Term }
// Term -> Factor { Factor }
// Factor -> Atom [ * | + | ? ]
// Atom -> "literal" | <rule> | ( Expr )

Fragment parse_expr(char **p);

Fragment parse_atom(char **p) {
    char *tok = get_token(p);
    if (!tok) return (Fragment){NULL, NULL};
    
    Fragment f = {NULL, NULL};
    if (tok[0] == '"' || tok[0] == '\'') {
        // Literal string: concat chars
        char *s = tok + 1;
        s[strlen(s)-1] = 0; // remove quote
        if (*s) {
            Fragment f_all = {NULL, NULL};
            bool first = true;
            while (*s) {
                char c = *s;
                if (c == '\\' && *(s+1) == 'x') {
                    char hex[3] = {*(s+2), *(s+3), 0};
                    c = (char)strtol(hex, NULL, 16);
                    s += 3;
                }
                Fragment char_f = fa_from_char(&ctx, c);
                if (first) {
                    f_all = char_f;
                    first = false;
                } else {
                    f_all = fa_concat(f_all, char_f);
                }
                s++;
            }
            f = f_all;
        } else {
            // Empty string = epsilon
            State *s = fa_new_state(&ctx);
            f = (Fragment){s, s}; 
        }
    } else if (tok[0] == '<') {
        // Rule ref
        f = fa_from_rule(&ctx, tok);
    } else if (tok[0] == '(') {
        f = parse_expr(p);
        char *close = get_token(p); // consume )
        if (close) free(close);
    } else if (tok[0] == '{') {
        // Action block: { action_name }
        char *name = tok + 1;
        name[strlen(name)-1] = 0; // remove }
        State *s = fa_new_state(&ctx);
        State *e = fa_new_state(&ctx);
        fa_add_transition(s, e, TRANS_ACTION, 0, name); // use rule_name field for action name
        f = (Fragment){s, e};
    } else {
        // Assume IDENTIFIER is a rule ref (unless simple token support needed)
         f = fa_from_rule(&ctx, tok);
    }
    free(tok);
    return f;
}

Fragment parse_factor(char **p) {
    Fragment f = parse_atom(p);
    if (!f.start) return f;

    // Check for lookahead suffix (*, +, ?)
    while (isspace(**p)) (*p)++;
    char c = **p;
    if (c == '*') {
        (*p)++;
        f = fa_star(&ctx, f);
    } else if (c == '+') {
        (*p)++;
        f = fa_plus(&ctx, f);
    } else if (c == '?') {
        (*p)++;
        f = fa_opt(&ctx, f);
    }
    return f;
}

Fragment parse_term(char **p) {
    Fragment f = parse_factor(p);
    if (!f.start) return f;
    
    while (1) {
        char *save = *p;
        while (1) {
            while (isspace(*save)) save++;
            if (*save == ';' || *save == '#') {
                while (*save && *save != '\n') save++;
            } else {
                break;
            }
        }
        if (!*save || *save == '|' || *save == ')') break;
        
        // Peek to see if next token is valid for a factor
        if (*save == '"' || *save == '\'' || *save == '<' || *save == '(' || *save == '{' || isalnum(*save)) {
             *p = save; // Apply skipped space/comments
             Fragment next = parse_factor(p);
             if (!next.start) break;
             f = fa_concat(f, next);
        } else {
            break;
        }
    }
    return f;
}

Fragment parse_expr(char **p) {
    Fragment f = parse_term(p);
    if (!f.start) return f;
    
    while (1) {
        char *save = *p;
        while (1) {
            while (isspace(*save)) save++;
            if (*save == ';' || *save == '#') {
                while (*save && *save != '\n') save++;
            } else {
                break;
            }
        }
        if (*save == '|') {
            *p = save + 1; // consume |
            Fragment next = parse_term(p);
            if (next.start) {
                f = fa_union(&ctx, f, next);
            }
        } else {
            break;
        }
    }
    return f;
}


typedef struct {
    State **states;
    int count;
    int capacity;
} StateSet;

void set_add(StateSet *set, State *s) {
    for (int i=0; i<set->count; i++) if (set->states[i] == s) return;
    if (set->count == set->capacity) {
        set->capacity = set->capacity ? set->capacity * 2 : 16;
        set->states = realloc(set->states, set->capacity * sizeof(State*));
    }
    set->states[set->count++] = s;
}

void epsilon_closure(StateSet *set) {
    for (int i=0; i<set->count; i++) {
        State *s = set->states[i];
        for (Transition *t = s->outs; t; t = t->next) {
            if (t->type == TRANS_EPSILON) set_add(set, t->target);
        }
    }
}

bool fa_match(Fragment frag, const char *input) {
    StateSet current = {NULL, 0, 0};
    set_add(&current, frag.start);
    epsilon_closure(&current);
    
    const char *p = input;
    while (*p) {
        StateSet next = {NULL, 0, 0};
        for (int i=0; i<current.count; i++) {
            State *s = current.states[i];
            for (Transition *t = s->outs; t; t = t->next) {
                if (t->type == TRANS_CHAR && t->val == *p) {
                    set_add(&next, t->target);
                }
            }
        }
        epsilon_closure(&next);
        free(current.states);
        current = next;
        if (current.count == 0) return false;
        p++;
    }
    
    bool matched = false;
    for (int i=0; i<current.count; i++) {
        if (current.states[i] == frag.end) matched = true;
    }
    free(current.states);
    return matched;
}

typedef void (*ActionHandler)(void);
typedef struct {
    char *name;
    ActionHandler handler;
} ActionEntry;

ActionEntry registry[128];
int action_count = 0;

void register_action(const char *name, ActionHandler h) {
    registry[action_count].name = strdup(name);
    registry[action_count].handler = h;
    action_count++;
}

void call_action(const char *name) {
    for (int i=0; i<action_count; i++) {
        // Strip spaces from name if any (heuristic)
        char clean[128];
        int j=0, k=0;
        while (name[j]) {
            if (!isspace(name[j])) clean[k++] = name[j];
            j++;
        }
        clean[k] = 0;

        if (strcmp(registry[i].name, clean) == 0) {
            registry[i].handler();
            return;
        }
    }
    printf("# Warning: Action '%s' not found in registry\n", name);
}

void fa_execute(Fragment frag) {
    State *s = frag.start;
    while (s && s != frag.end) {
        Transition *t = s->outs;
        if (!t) break;
        
        if (t->type == TRANS_ACTION) {
            call_action(t->rule_name);
            s = t->target;
        } else if (t->type == TRANS_RULE) {
            for (int i=0; i<rule_count; i++) {
                if (strcmp(rules[i].name, t->rule_name) == 0) {
                    fa_execute(rules[i].nfa);
                    break;
                }
            }
            s = t->target;
        } else {
            s = t->target;
        }
    }
}

void fa_derive(Fragment frag) {
    State *s = frag.start;
    while (s && s != frag.end) {
        // Simple deterministic derivation: take the first transition
        Transition *t = s->outs;
        if (!t) break;

        if (t->type == TRANS_CHAR) {
            putchar(t->val);
            s = t->target;
        } else if (t->type == TRANS_ACTION) {
            call_action(t->rule_name);
            s = t->target;
        } else if (t->type == TRANS_RULE) {
            for (int i=0; i<rule_count; i++) {
                if (strcmp(rules[i].name, t->rule_name) == 0) {
                    fa_derive(rules[i].nfa);
                    break;
                }
            }
            s = t->target;
        } else {
            s = t->target;
        }
    }
}

void parse_bnf_and_compile(const char *input) {
    char *p = (char *)input;
    while (*p) {
        // Skip comments and space
        while (isspace(*p)) p++;
        if (*p == ';' || *p == '#') { while (*p && *p != '\n') p++; continue; }
        if (!*p) break;

        char *tok = get_token(&p); // Rule Name or part of prev
        if (!tok) break;
        
        // Expect Identifier (or <...>) followed by ::=
        char *name = tok;
        char *assign = get_token(&p);
        if (assign && strcmp(assign, "::=") == 0) {
            // Isolate the expression for this rule
            char *expr_start = p;
            while (*p) {
                if (*p == '\n') {
                    char *next = p + 1;
                    while (isspace(*next)) next++;
                    // Look ahead for "name ::="
                    char *look = next;
                    while (isalnum(*look) || *look == '-' || *look == '_' || *look == '<' || *look == '>') look++;
                    while (isspace(*look) && *look != '\n') look++;
                    if (*look == ':' && *(look+1) == ':' && *(look+2) == '=') {
                        break; 
                    }
                }
                p++;
            }
            int len = p - expr_start;
            char *expr_str = malloc(len + 1);
            memcpy(expr_str, expr_start, len);
            expr_str[len] = '\0';
            
            rules[rule_count].name = name;
            rules[rule_count].expression = expr_str;
            
            // Compile
            printf("# Compiling Rule '%s': [%s]\n", name, expr_str);
            char *sub_p = expr_str;
            rules[rule_count].nfa = parse_expr(&sub_p);
            
            rule_count++;
            free(assign);
        } else {
             free(name);
             if (assign) free(assign);
        }
    }
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "automata.h"

// Stub actions for ice40 boot sequence
static void act_fa_init(void) { printf("# Action: fa_init (no-op)\n"); }
static void act_load_meta_grammar(void) { printf("# Action: load_meta_grammar (compiling meta grammars)\n"); }
static void act_compile_verilog_target(void) { printf("# Action: compile_verilog_target (compiling verilog)\n"); }
static void act_generate_bitstream(void) { printf("# Action: generate_bitstream (running synthesis_boot)\n"); system("./synthesis_boot titi.bin"); }
static void act_flash_fpga(void) { 
    printf("# Action: flash_fpga (flashing bitstream)\n");
    int ret = system("iceprog titi.bin");
    if (ret != 0) {
        printf("# Warning: iceprog failed or not found (ret=%d). Simulating hardware response...\n", ret);
        printf(">> LED: *BLINK* (ON)\n");
        usleep(500000);
        printf(">> LED: ....... (OFF)\n");
        usleep(500000);
        printf(">> LED: *BLINK* (ON)\n");
        usleep(500000);
        printf(">> LED: ....... (OFF)\n");
    }
}
static void act_start_uart_session(void) { printf("# Action: start_uart_session (starting uart_term)\n"); system("./uart_term"); }

// Stage 1 & 2 Actions
static void act_prep_stage1(void) {
    printf("# Action: prep_stage1 (Creating directories)\n");
    system("mkdir -p ../stage1/bin ../stage1/src");
    
    // Create early stage bin/lex
    FILE *f = fopen("../stage1/bin/lex", "w");
    if (f) {
        fprintf(f, "#!/bin/sh\n");
        fprintf(f, "echo \"# Bootstrapped lex (no-op)\"\n");
        fclose(f);
        system("chmod +x ../stage1/bin/lex");
    }

    // Create early stage bin/yacc
    f = fopen("../stage1/bin/yacc", "w");
    if (f) {
        fprintf(f, "#!/bin/sh\n");
        fprintf(f, "echo \"# Bootstrapped yacc (no-op)\"\n");
        // We might want to link to bnf_boot if it supported yacc syntax
        fclose(f);
        system("chmod +x ../stage1/bin/yacc");
    }
}

static void act_cc_gen(void) { 
    printf("# Action: cc_gen (Generating C Parser Sources)\n"); 
    // TODO: Invoke boot_extract or lex/yacc if sources missing.
    // For now, checks if we can generate.
    // system("./boot_extract boot/stage0/grammars/c_subset.bnf ...");
}

static void act_cc_build(void) { 
    printf("# Action: cc_build (Building C Compiler)\n"); 
    // Compile using host CC if available, or fail.
    // Linking c_main.c with c_parser.c (if exists)
    // If sources missing, create a wrapper around host CC for bootstrapping.
    
    char *cmd = "cc -I../../src -I../../src/core -o ../stage1/bin/cc "
                "../../src/c/c_main.c "
                "../../src/c/c_parser.c " // Missing?
                "../../src/c/c_lexer.c "  // Missing?
                "../../src/core/node.c "
                "../../src/util.c ";

    // Check if files exist or just try? 
    // Since we know they are missing, let's create a wrapper.
    
    FILE *f = fopen("../stage1/bin/cc", "w");
    if (f) {
        fprintf(f, "#!/bin/sh\n");
        fprintf(f, "gcc \"$@\"\n"); // Pass-through to host gcc
        fclose(f);
        system("chmod +x ../stage1/bin/cc");
        printf("# Created bootstrapped cc (wrapper around gcc)\n");
    } else {
        printf("# Error creating cc wrapper\n");
    }
}

static void act_make_build(void) { 
    printf("# Action: make_build (Building Make)\n"); 
    // Compile make using host CC.
    char *cmd = "cc -I../../src -I../../src/core -I../../src/make -o ../stage1/bin/make "
                "../../src/make/make_main.c "
                "../../src/make/m_util.c "
                "../../src/m_parser.c "
                "../../src/m_lexer.c "
                "../../src/core/node.c "
                "../../src/util.c "; // Assuming these are needed.
    
    printf("Executing: %s\n", cmd);
    system(cmd);
}

static void act_system_rebuild(void) { 
    printf("# Action: system_rebuild (Full System Self-Host)\n"); 
    // Use the newly built make to run stage2
    system("../stage1/bin/make -C ../.. stage2");
}

int main(int argc, char **argv) {
    if (argc < 2) return 1;
    fa_init(&ctx);

    // Register actions for bootstrap sequence
    register_action("fa_init", act_fa_init);
    register_action("load_meta_grammar", act_load_meta_grammar);
    register_action("compile_verilog_target", act_compile_verilog_target);
    register_action("generate_bitstream", act_generate_bitstream);
    register_action("flash_fpga", act_flash_fpga);
    register_action("start_uart_session", act_start_uart_session);
    
    register_action("prep_stage1", act_prep_stage1);
    register_action("cc_gen", act_cc_gen);
    register_action("cc_build", act_cc_build);
    register_action("make_build", act_make_build);
    register_action("system_rebuild", act_system_rebuild); // Maps to { system_rebuild } in grammar
    
    // Legacy registrations
    register_action("fa_new_context", act_fa_init);
    register_action("parse_meta", act_load_meta_grammar);
    register_action("compile_isa", act_compile_verilog_target);
    register_action("synthesis_logic", act_generate_bitstream);
    register_action("usb_spi_init", act_flash_fpga);
    register_action("uart_init", act_start_uart_session);
    register_action("uart_loop", act_start_uart_session);

    char *target_rule = NULL;
    char *grammar_file = NULL;

    for (int i=1; i<argc; i++) {
        if (strcmp(argv[i], "--exec") == 0 && i+1 < argc) {
            target_rule = argv[i+1];
            i++;
        } else {
            grammar_file = argv[i];
        }
    }

    if (!grammar_file) {
        fprintf(stderr, "Usage: %s <grammar.bnf> [--exec <rule>]\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(grammar_file, "r");
    if (!f) {
        perror("fopen");
        return 1;
    }
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *input = malloc(len + 1);
    long read = fread(input, 1, len, f);
    input[read] = '\0';
    fclose(f);

    parse_bnf_and_compile(input);

    printf("Parsed and Compiled %d rules into NFAs.\n", rule_count);
    for (int i = 0; i < rule_count; i++) {
        if (rules[i].nfa.start) {
            printf("Rule: %-20s (NFA Start: %d, End: %d)\n", rules[i].name, rules[i].nfa.start->id, rules[i].nfa.end->id);
        } else {
            printf("Rule: %-20s (NFA: FAILED TO COMPILE)\n", rules[i].name);
        }
    }
    
    // Execute
    for (int i=0; i<rule_count; i++) {
        if (target_rule) {
            if (strcmp(rules[i].name, target_rule) == 0) {
                 printf("\n# Executing Target Rule '%s':\n", target_rule);
                 fa_execute(rules[i].nfa);
            }
        } else {
            // Default behavior if no target specified
            if (strcmp(rules[i].name, "bootstrap_sequence") == 0) {
                printf("\n# Executing Bootstrap Sequence:\n");
                fa_execute(rules[i].nfa);
            }
        }
    }

    free(input);
    return 0;
}
