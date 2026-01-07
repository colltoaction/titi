#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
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
    while (isspace(**p)) (*p)++;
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
            f = fa_from_char(&ctx, *s);
            s++;
            while (*s) {
                f = fa_concat(&ctx, f, fa_from_char(&ctx, *s));
                s++;
            }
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
        while (isspace(*save)) save++;
        if (!*save || *save == '|' || *save == ')') break;
        
        // Peek to see if next token is valid for a factor
        if (*save == '"' || *save == '\'' || *save == '<' || *save == '(' || isalnum(*save)) {
             Fragment next = parse_factor(p);
             if (!next.start) break;
             f = fa_concat(&ctx, f, next);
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
        while (isspace(*save)) save++;
        if (*save == '|') {
            (*p) = save + 1; // consume |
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


void parse_bnf_and_compile(const char *input) {
    char *p = (char *)input;
    while (*p) {
        // Skip comments and space
        while (isspace(*p)) p++;
        if (*p == ';') { while (*p && *p != '\n') p++; continue; }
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
                    // Heuristic: next line starts with ID ::= or <ID> ::=
                    if (isalnum(*next) || *next == '<') {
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

int main(int argc, char **argv) {
    if (argc < 2) return 1;
    fa_init(&ctx);

    FILE *f = fopen(argv[1], "r");
    if (!f) return 1;
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *input = malloc(len + 1);
    fread(input, 1, len, f);
    input[len] = '\0';
    fclose(f);

    parse_bnf_and_compile(input);

    printf("Parsed and Compiled %d rules into NFAs.\n", rule_count);
    for (int i = 0; i < rule_count; i++) {
        printf("Rule: %-20s (NFA Start: %d, End: %d)\n", rules[i].name, rules[i].nfa.start->id, rules[i].nfa.end->id);
    }

    return 0;
}
