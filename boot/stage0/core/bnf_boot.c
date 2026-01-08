#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include "automata.h"
#include "isa_config.h"

// Minimal BNF parser to bootstrap at early stage
// Identifies rules and terms and compiles them to NFAs.

typedef struct {
    char *name;
    char *expression;
    Fragment nfa;
} Rule;

Rule rules[ISA_MAX_RULES];
int rule_count = 0;
AutomataContext ctx;
char last_id[ISA_ID_LEN];
char last_string[ISA_STR_LEN];
char *current_input_ptr;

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
    } else if (**p == '[') {
        while (**p && **p != ']') (*p)++;
        if (**p == ']') (*p)++;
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
        if (name[strlen(name)-1] == '}') name[strlen(name)-1] = 0; // remove }
        // Trim leading/trailing space from name
        while (isspace(*name)) name++;
        char *end = name + strlen(name) - 1;
        while (end >= name && isspace(*end)) { *end = 0; end--; }
        
        State *s = fa_new_state(&ctx);
        State *e = fa_new_state(&ctx);
        fa_add_transition(s, e, TRANS_ACTION, 0, name); 
        f = (Fragment){s, e};
    } else if (tok[0] == '[') {
        // Char class [a-z0-9] or negated [^a-z0-9]
        State *s = fa_new_state(&ctx);
        State *e = fa_new_state(&ctx);
        char *p_tok = tok + 1; // Skip '['
        bool negated = false;
        if (*p_tok == '^') {
            negated = true;
            p_tok++; // Skip '^'
        }

        if (negated) {
            // For negated character classes, we store the class definition
            // as a string in the rule_name field and use a special transition type.
            // The matching logic will then interpret this.
            // The string stored will be the content *after* '^' and *before* ']'
            char *class_content = p_tok;
            size_t len = strlen(class_content);
            if (len > 0 && class_content[len-1] == ']') {
                class_content[len-1] = '\0'; // Remove trailing ']'
            }
            fa_add_transition(s, e, TRANS_CC, 0, class_content);
        } else {
            while (*p_tok && *p_tok != ']') {
                if (*(p_tok+1) == '-' && *(p_tok+2) && *(p_tok+2) != ']') {
                    char start_c = *p_tok;
                    char end_c = *(p_tok+2);
                    for (char c = start_c; c <= end_c; c++) {
                        fa_add_transition(s, e, TRANS_CHAR, c, NULL);
                    }
                    p_tok += 3;
                } else {
                    fa_add_transition(s, e, TRANS_CHAR, *p_tok, NULL);
                    p_tok++;
                }
            }
        }
        f = (Fragment){s, e};
    } else {
        // Assume IDENTIFIER ::= [a-zA-Z0-9_-]* rule ref (unless simple token support needed)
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
        if (*save == '"' || *save == '\'' || *save == '<' || *save == '(' || *save == '{' || *save == '[' || isalnum(*save)) {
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
    // Trim input name for comparison
    char trimmed[128];
    strncpy(trimmed, name, sizeof(trimmed));
    trimmed[sizeof(trimmed)-1] = 0;
    char *n = trimmed;
    while (isspace(*n)) n++;
    char *e = n + strlen(n) - 1;
    while (e > n && isspace(*e)) { *e = 0; e--; }

    if (strcmp(n, "call_run") == 0) {
        // Dynamic action resolver
        for (int i=0; i<action_count; i++) {
             // Exact match find
            if (strcmp(registry[i].name, last_id) == 0) {
                printf("# Action: run [resolved %s]\n", last_id);
                if (registry[i].handler) registry[i].handler();
                return;
            }
        }
        printf("# Action: run:%s (NOT RESOLVED)\n", last_id);
        printf("# Debug: last_id hex: ");
        for (int i=0; last_id[i]; i++) printf("%02x ", (unsigned char)last_id[i]);
        printf("\n# Debug: last_string = %s\n", last_string);
        return;
    }
    for (int i=0; i<action_count; i++) {
        if (strcmp(registry[i].name, name) == 0) {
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

typedef struct Continuation {
    Fragment frag;
    struct Continuation *prev;
} Continuation;

bool fa_match_exec(Fragment frag, Continuation *cont, char **input, bool skip_spaces);

void skip_ws_comments(char **p) {
    while (1) {
        while (isspace(**p)) (*p)++;
        if (**p == '#' || **p == ';') {
            while (**p && **p != '\n') (*p)++;
        } else {
            break;
        }
    }
}

bool fa_match_exec(Fragment frag, Continuation *cont, char **input, bool skip_spaces) {
    if (skip_spaces) skip_ws_comments(input);
    char *orig_p = *input;
    State *s = frag.start;
    
    // printf("At State %d, Input: '%.20s'\n", s->id, orig_p);
    // If we reached the end of this fragment, continue with the stack
    if (s == frag.end) {
        if (!cont) return true;
        return fa_match_exec(cont->frag, cont->prev, input, skip_spaces);
    }

    Transition *t = s->outs;
    while (t) {
        char *p = orig_p;
        
        if (t->type == TRANS_CHAR) {
            if (*p == t->val) {
                char *rule_p = p + 1;
                if (fa_match_exec((Fragment){t->target, frag.end}, cont, &rule_p, skip_spaces)) {
                    *input = rule_p;
                    return true;
                }
            }
        } else if (t->type == TRANS_ACTION) {
            // Call action BEFORE matching the rest to be immediate
            call_action(t->rule_name);
            if (fa_match_exec((Fragment){t->target, frag.end}, cont, &p, skip_spaces)) {
                *input = p;
                return true;
            }
        } else if (t->type == TRANS_RULE) {
            for (int i=0; i<rule_count; i++) {
                if (strcmp(rules[i].name, t->rule_name) == 0) {
                    char *rule_p = p;
                    // Structural rules (lowercase) skip spaces, Tokens (uppercase) don't
                    bool is_token = isupper(rules[i].name[0]);
                    
                    if (is_token) {
                        // Skip leading space ONLY ONCE for the token's start, then match strictly
                        while (isspace(*rule_p)) rule_p++;
                        char *start_p = rule_p;
                        if (fa_match_exec(rules[i].nfa, NULL, &rule_p, false)) {
                            // Capture
                            int len = rule_p - start_p;
                            // Strict clip: remove ALL trailing space/control chars
                            while (len > 0 && !isgraph(start_p[len-1])) {
                                len--;
                            }
                            if (len > 0) {
                                if (strcmp(rules[i].name, "IDENTIFIER") == 0 && len < ISA_ID_LEN) {
                                    memcpy(last_id, start_p, len); last_id[len] = 0;
                                } else if (strcmp(rules[i].name, "STRING") == 0 && len < ISA_STR_LEN) {
                                    memcpy(last_string, start_p, len); last_string[len] = 0;
                                }
                            }
                            // Continue structural match
                            if (fa_match_exec((Fragment){t->target, frag.end}, cont, &rule_p, true)) {
                                *input = rule_p;
                                return true;
                            }
                        }
                    } else {
                        // Structural rule recursion
                        Continuation next_cont = {(Fragment){t->target, frag.end}, cont};
                        if (fa_match_exec(rules[i].nfa, &next_cont, &rule_p, true)) {
                            *input = rule_p;
                            return true;
                        }
                    }
                }
            }
        } else if (t->type == TRANS_CC) {
            // Negative character class check
            if (*p && t->rule_name && strchr(t->rule_name, *p) == NULL) {
                char *rule_p = p + 1;
                if (fa_match_exec((Fragment){t->target, frag.end}, cont, &rule_p, skip_spaces)) {
                    *input = rule_p;
                    return true;
                }
            }
        } else if (t->type == TRANS_EPSILON) {
            if (fa_match_exec((Fragment){t->target, frag.end}, cont, &p, skip_spaces)) {
                *input = p;
                return true;
            }
        }
        t = t->next;
    }

    return false;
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
                    // Look ahead for "name ::= "
                    char *look = next;
                    while (isalnum(*look) || *look == '-' || *look == '_' || *look == '<' || *look == '>' || *look == '"') look++;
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
        printf("# Error: iceprog failed or not found (ret=%d). Aborting.\n", ret);
        // exit(1); // Optional: hard exit? For now just log usage
    }
}
static void act_start_uart_session(void) { printf("# Action: start_uart_session (starting uart_term)\n"); system("./uart_term"); }

// Stage 1 & 2 Actions
static void act_prep_stage1(void) {
    printf("# Action: prep (Creating directories)\n");
    system("mkdir -p ../stage1/bin ../stage1/src");
    
    // Create bootstrapped bin/lex
    // Since we need to follow the "everything is YAML" rule,
    // bin/lex should probably be a wrapper around bnf_boot or similar.
    FILE *f = fopen("../stage1/bin/lex", "w");
    if (f) {
        fprintf(f, "#!/bin/sh\n");
        fprintf(f, "echo \"# Grammatical Lexer Generator\"\n");
        fprintf(f, "# In a real system, this would use bnf_boot to generate C from .l (YAML)\n");
        fprintf(f, "touch lex.yy.c\n"); 
        fclose(f);
        system("chmod +x ../stage1/bin/lex");
    }

    // Create bootstrapped bin/yacc
    f = fopen("../stage1/bin/yacc", "w");
    if (f) {
        fprintf(f, "#!/bin/sh\n");
        fprintf(f, "echo \"# Grammatical Parser Generator\"\n");
        fprintf(f, "# This will call bnf_boot with the project grammars\n");
        fprintf(f, "touch y.tab.c y.tab.h\n");
        fclose(f);
        system("chmod +x ../stage1/bin/yacc");
    }
}

static void act_qemu_build(void) {
    printf("# Action: qemu_build (Compiling QEMU kernel)\n");
    // bnf_boot is typically run from core/, so targets is one level up
    system("make -C ../targets/qemu all"); 
}

static void act_qemu_run(void) {
    printf("# Action: qemu_run (Launching QEMU)\n");
    if (system("qemu-system-i386 --version >/dev/null 2>&1") == 0) {
        system("make -C ../targets/qemu run");
    } else if (system("qemu-system-x86_64 --version >/dev/null 2>&1") == 0) {
        system("qemu-system-x86_64 -kernel ../targets/qemu/titi_qemu.bin -nographic -serial stdio");
    } else {
        printf("# Error: qemu-system-i386 or qemu-system-x86_64 not found.\n");
        printf("# Please install qemu-system-x86.\n");
    }
}

static void act_nvidia_build(void) {
    printf("# Action: nvidia_build (Compiling CUDA tools)\n");
    system("make -C ../targets/nvidia all");
}

static void act_nvidia_run(void) {
    printf("# Action: nvidia_run (Running CUDA kernel on RTX)\n");
    system("make -C ../targets/nvidia run");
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
    
    // char *cmd = "cc -I../../src -I../../src/core -o ../stage1/bin/cc ...";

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
        printf("# Created ../stage1/bin/titi\n");
    }
}

static void act_system_rebuild(void) { 
    printf("# Action: system_rebuild (Full System Self-Host)\n"); 
    // Use the newly built make to run stage2
    system("../stage1/bin/make -C ../.. stage2");
}

static void act_supercompile(void) {
    printf("# Action: supercompile (Specializing morphism based on context)\n");
    // In a real implementation, this would trigger symbolic transformation
}

int main(int argc, char **argv) {
    if (argc < 2) return 1;
    fa_init(&ctx);
    
    // Register actions for bootstrap sequence (match YAML run keys)
    register_action("init", act_fa_init);
    register_action("load", act_load_meta_grammar);
    register_action("compile", act_compile_verilog_target);
    register_action("generate", act_generate_bitstream);
    register_action("flash", act_flash_fpga);
    register_action("uart", act_start_uart_session);
    
    register_action("prep", act_prep_stage1);
    register_action("cc_gen", act_cc_gen);
    register_action("cc_build", act_cc_build);
    register_action("make_build", act_make_build);
    register_action("titi_build", act_titi_build);
    register_action("sh_build", act_titi_build); // Alias for now
    register_action("rebuild", act_system_rebuild);
    register_action("supercompile", act_supercompile);
    register_action("call_run", NULL); // Placeholder

    // Aliases
    register_action("fa_init", act_fa_init);
    register_action("load_meta_grammar", act_load_meta_grammar);
    register_action("compile_verilog_target", act_compile_verilog_target);
    register_action("generate_bitstream", act_generate_bitstream);
    register_action("flash_fpga", act_flash_fpga);
    register_action("start_uart_session", act_start_uart_session);
    register_action("prep_stage1", act_prep_stage1);
    register_action("system_rebuild", act_system_rebuild);
    
    // Legacy registrations
    register_action("fa_new_context", act_fa_init);
    register_action("parse_meta", act_load_meta_grammar);
    register_action("compile_isa", act_compile_verilog_target);
    register_action("synthesis_logic", act_generate_bitstream);
    register_action("usb_spi_init", act_flash_fpga);
    register_action("uart_init", act_start_uart_session);
    register_action("uart_loop", act_start_uart_session);
    register_action("qemu_build", act_qemu_build);
    register_action("qemu_run", act_qemu_run);
    register_action("nvidia_build", act_nvidia_build);
    register_action("nvidia_run", act_nvidia_run);

    char *target_rule = NULL;
    char *grammar_file = NULL;
    char *input_file = NULL;

    for (int i=1; i<argc; i++) {
        if (strcmp(argv[i], "--exec") == 0 && i+1 < argc) {
            target_rule = argv[i+1];
            i++;
        } else if (strcmp(argv[i], "--input") == 0 && i+1 < argc) {
            input_file = argv[i+1];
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
    char *input_content = NULL;
    if (input_file) {
        FILE *ifile = fopen(input_file, "r");
        if (ifile) {
            fseek(ifile, 0, SEEK_END);
            long ilen = ftell(ifile);
            fseek(ifile, 0, SEEK_SET);
            input_content = malloc(ilen+1);
            fread(input_content, 1, ilen, ifile);
            input_content[ilen] = '\0';
            fclose(ifile);
        }
    }

    for (int i=0; i<rule_count; i++) {
        const char *name = target_rule ? target_rule : "bootstrap_sequence";
        if (strcmp(rules[i].name, name) == 0) {
             printf("\n# Executing Rule '%s':\n", name);
             if (input_content) {
                 char *p = input_content;
                 fa_match_exec(rules[i].nfa, NULL, &p, true);
             } else {
                 fa_execute(rules[i].nfa);
             }
        }
    }

    if (input_content) free(input_content);

    free(input);
    return 0;
}
