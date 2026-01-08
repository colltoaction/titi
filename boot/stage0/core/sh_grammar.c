#ifdef BARE_METAL
#include "mini_libc.h"
#else
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// sh_grammar.c uses custom isspace/isalnum which might conflict with ctype.h
// Let's keep using the custom ones if we don't include ctype.h
// or rename them. For now, we just rely on standard implicit headers if needed or
// rely on the internal implementations provided below.
#endif
#include "automata.h"
#include "isa_config.h"



// Embed sh.bnf content to avoid file loading issues on bare metal initially
static const char *sh_grammar_source = 
"; Titi POSIX Shell Grammar (Bare Metal)\n"
"sh_program ::= compound_list\n"
"compound_list ::= term (separator term)* separator?\n"
"term ::= pipeline (separator_op term)?\n"
"pipeline ::= command ('|' command)*\n"
"command ::= simple_command | compound_command\n"
"simple_command ::= cmd_word (cmd_suffix)? { exec_cmd }\n"
"cmd_word ::= IDENTIFIER\n"
"cmd_suffix ::= (IDENTIFIER | redirect)+\n"
"redirect ::= '<' IDENTIFIER | '>' IDENTIFIER\n"
"separator_op ::= '&' | ';'\n"
"separator ::= newline | separator_op\n"
"IDENTIFIER ::= [a-zA-Z0-9./_\\-]+\n"
"newline ::= \"\\n\"\n"
;

// --- Copied & Adapted from bnf_boot.c ---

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
char captured_cmd[ISA_ID_LEN]; // Store command word
char captured_args[ISA_STR_LEN]; // Store arguments

// Helper to identify space
int isspace(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}
int isalnum(int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}
int isupper(int c) {
    return (c >= 'A' && c <= 'Z');
}
int isgraph(int c) {
    return c > 32 && c < 127;
}
long strtol(const char *nptr, char **endptr, int base) {
    // Stub
    return 0;
}

// Global input pointer for parsing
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

Fragment parse_expr(char **p);

Fragment parse_atom(char **p) {
    char *tok = get_token(p);
    if (!tok) return (Fragment){NULL, NULL};
    
    Fragment f = {NULL, NULL};
    if (tok[0] == '"' || tok[0] == '\'') {
        char *s = tok + 1;
        s[strlen(s)-1] = 0; 
        if (*s) {
            Fragment f_all = {NULL, NULL};
            int first = 1;
            while (*s) {
                char c = *s;
                if (c == '\\' && *(s+1) == 'x') {
                    // Skip hex parsing for now in bare metal stub
                    s += 3;
                }
                Fragment char_f = fa_from_char(&ctx, c);
                if (first) { f_all = char_f; first = 0; } 
                else { f_all = fa_concat(f_all, char_f); }
                s++;
            }
            f = f_all;
        } else {
            State *s = fa_new_state(&ctx);
            f = (Fragment){s, s}; 
        }
    } else if (tok[0] == '<') {
        f = fa_from_rule(&ctx, tok);
    } else if (tok[0] == '(') {
        f = parse_expr(p);
        char *close = get_token(p);
        if (close) free(close);
    } else if (tok[0] == '{') {
        char *name = tok + 1;
        if (name[strlen(name)-1] == '}') name[strlen(name)-1] = 0;
        while (isspace(*name)) name++;
        char *end = name + strlen(name) - 1;
        while (end >= name && isspace(*end)) { *end = 0; end--; }
        
        State *s = fa_new_state(&ctx);
        State *e = fa_new_state(&ctx);
        fa_add_transition(s, e, TRANS_ACTION, 0, name); 
        f = (Fragment){s, e};
    } else if (tok[0] == '[') {
        // Simple char class support
        State *s = fa_new_state(&ctx);
        State *e = fa_new_state(&ctx);
        char *p_tok = tok + 1;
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
        f = (Fragment){s, e};
    } else {
         f = fa_from_rule(&ctx, tok);
    }
    free(tok);
    return f;
}

Fragment parse_factor(char **p) {
    Fragment f = parse_atom(p);
    if (!f.start) return f;

    while (isspace(**p)) (*p)++;
    char c = **p;
    if (c == '*') { (*p)++; f = fa_star(&ctx, f); }
    else if (c == '+') { (*p)++; f = fa_plus(&ctx, f); }
    else if (c == '?') { (*p)++; f = fa_opt(&ctx, f); }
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
            } else break;
        }
        if (!*save || *save == '|' || *save == ')') break;
        
        if (*save == '"' || *save == '\'' || *save == '<' || *save == '(' || *save == '{' || *save == '[' || isalnum(*save)) {
             *p = save;
             Fragment next = parse_factor(p);
             if (!next.start) break;
             f = fa_concat(f, next);
        } else break;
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
            } else break;
        }
        if (*save == '|') {
            *p = save + 1;
            Fragment next = parse_term(p);
            if (next.start) f = fa_union(&ctx, f, next);
        } else break;
    }
    return f;
}

void parse_bnf(const char *input) {
    char *p = (char *)input;
    while (*p) {
        // Skip comments and space
        while (isspace(*p)) p++;
        if (*p == ';' || *p == '#') { while (*p && *p != '\n') p++; continue; }
        if (!*p) break;

        char *tok = get_token(&p); 
        if (!tok) break;
        
        char *name = tok;
        char *assign = get_token(&p);
        if (assign && strcmp(assign, "::=") == 0) {
            char *expr_start = p;
            while (*p) {
                if (*p == '\n') {
                    char *next = p + 1;
                    while (isspace(*next)) next++;
                    char *look = next;
                    while (isalnum(*look) || *look == '-' || *look == '_' || *look == '<' || *look == '>' || *look == '"') look++;
                    while (isspace(*look) && *look != '\n') look++;
                    if (*look == ':' && *(look+1) == ':' && *(look+2) == '=') break; 
                }
                p++;
            }
            int len = p - expr_start;
            char *expr_str = malloc(len + 1);
            memcpy(expr_str, expr_start, len);
            expr_str[len] = '\0';
            
            rules[rule_count].name = name;
            rules[rule_count].expression = expr_str;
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

// Shell Actions
void act_exec_cmd() {
    printf("Shell Exec: %s\n", captured_cmd);
    if (strcmp(captured_cmd, "cd") == 0) {
        printf("Changing directory (mock)\n");
    } else if (strcmp(captured_cmd, "exit") == 0) {
        printf("Exiting shell\n");
    } else if (strcmp(captured_cmd, "ls") == 0) {
        printf("listing files (mock)\n");
    } else {
        printf("Command not found: %s\n", captured_cmd);
    }
    // Clear captured
    captured_cmd[0] = 0;
}

void call_action(const char *name) {
    if (strcmp(name, "exec_cmd") == 0) {
        act_exec_cmd();
    }
}

// Execution Matcher
typedef struct Continuation {
    Fragment frag;
    struct Continuation *prev;
} Continuation;

bool fa_match_exec(Fragment frag, Continuation *cont, char **input, bool skip_spaces);

void skip_ws(char **p) {
    while (isspace(**p)) (*p)++;
}

bool fa_match_exec(Fragment frag, Continuation *cont, char **input, bool skip_spaces) {
    if (skip_spaces) skip_ws(input);
    char *orig_p = *input;
    State *s = frag.start;
    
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
            call_action(t->rule_name);
            if (fa_match_exec((Fragment){t->target, frag.end}, cont, &p, skip_spaces)) {
                *input = p;
                return true;
            }
        } else if (t->type == TRANS_RULE) {
            for (int i=0; i<rule_count; i++) {
                if (strcmp(rules[i].name, t->rule_name) == 0) {
                    char *rule_p = p;
                    bool is_token = isupper(rules[i].name[0]);
                    
                    if (is_token) {
                        while (isspace(*rule_p)) rule_p++;
                        char *start_p = rule_p;
                        if (fa_match_exec(rules[i].nfa, NULL, &rule_p, false)) {
                            // Capture IDENTIFIER or similar
                            int len = rule_p - start_p;
                            if (strcmp(rules[i].name, "IDENTIFIER") == 0) {
                                // If captured_cmd is empty, this is command.
                                // NOTE: In `simple_command ::= cmd_word ...`, cmd_word is first.
                                // cmd_word ::= IDENTIFIER
                                // So we need context. But for this simple shell:
                                if (captured_cmd[0] == 0) {
                                    if (len >= ISA_ID_LEN) len = ISA_ID_LEN - 1;
                                    memcpy(captured_cmd, start_p, len);
                                    captured_cmd[len] = 0;
                                }
                            }
                            if (fa_match_exec((Fragment){t->target, frag.end}, cont, &rule_p, true)) {
                                *input = rule_p;
                                return true;
                            }
                        }
                    } else {
                        Continuation next_cont = {(Fragment){t->target, frag.end}, cont};
                        if (fa_match_exec(rules[i].nfa, &next_cont, &rule_p, true)) {
                            *input = rule_p;
                            return true;
                        }
                    }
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

void sh_grammar_init() {
    fa_init(&ctx);
    parse_bnf(sh_grammar_source);
    // printf("Shell Grammar Loaded (%d rules)\n", rule_count);
}

void sh__scan_string(const char *s) {
    // Adapter for kernel.c
    // We don't store input global, we pass it.
}

int sh_parse() {
    // Not used, we use sh_run_command directly
    return 0;
}
int sh_lex_destroy() { return 0; }
void sh_run_root() {}

// Custom entry point
void sh_run_command(char *cmd) {
    char *p = cmd;
    captured_cmd[0] = 0;
    
    // Find start rule (sh_program)
    int rule_idx = -1;
    for(int i=0; i<rule_count; i++) {
        if (strcmp(rules[i].name, "sh_program") == 0) {
            rule_idx = i;
            break;
        }
    }
    
    if (rule_idx != -1) {
        if (fa_match_exec(rules[rule_idx].nfa, NULL, &p, true)) {
            // Success
        } else {
            printf("Syntax Error\n");
        }
    }
}
