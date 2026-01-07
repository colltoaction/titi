#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Minimal BNF parser to bootstrap at early stage
// Identifies rules and terms.

typedef struct {
    char *name;
    char *expression;
} Rule;

Rule rules[256];
int rule_count = 0;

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
        (*p)++;
    }
    int len = *p - start;
    char *res = malloc(len + 1);
    memcpy(res, start, len);
    res[len] = '\0';
    return res;
}

void parse_bnf(const char *input) {
    char *p = (char *)input;
    while (*p) {
        char *tok = get_token(&p);
        if (!tok) break;
        if (tok[0] == '<') {
            char *name = strdup(tok);
            char *assign = get_token(&p);
            if (assign && strcmp(assign, "::=") == 0) {
                // Collect expression - everything until the next line that starts with a <rule>
                char *expr_start = p;
                while (*p) {
                    if (*p == '\n') {
                        char *next = p + 1;
                        while (isspace(*next)) next++;
                        if (*next == '<') break; // Next rule starts
                    }
                    p++;
                }
                int len = p - expr_start;
                char *expr = malloc(len + 1);
                memcpy(expr, expr_start, len);
                expr[len] = '\0';
                rules[rule_count].name = name;
                rules[rule_count++].expression = expr;
            }
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) return 1;
    FILE *f = fopen(argv[1], "r");
    if (!f) return 1;
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *input = malloc(len + 1);
    fread(input, 1, len, f);
    input[len] = '\0';
    fclose(f);

    parse_bnf(input);

    printf("Found %d rules\n", rule_count);
    for (int i = 0; i < rule_count; i++) {
        printf("Rule: %-20s ::= %s\n", rules[i].name, rules[i].expression);
    }

    return 0;
}
