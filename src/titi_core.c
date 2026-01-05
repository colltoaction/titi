#include "titi.h"
Node* nnew(int type) { Node *n = calloc(1, sizeof(Node)); n->type = type; return n; }
Node* nscalar(char *v) { Node *n = nnew(N_SCALAR); n->value = v; return n; }
Node* nseq(Node *c) { Node *n = nnew(N_SEQ); n->children = c; return n; }
Node* nmap(Node *c) { Node *n = nnew(N_MAP); n->children = c; return n; }
Node* nalias(char *v) { Node *n = nnew(N_ALIAS); n->value = v; return n; }
Node* nnull() { Node *n = nnew(N_NULL); n->value = strdup("null"); return n; }
Node* ndoc(Node *n, char *h) { Node *d = nnew(N_DOC); d->children = n; d->header = h; return d; }
Node* napply(Node *n, Node *p) { if (!n) n = nnull(); if (p) { n->anchor = p->anchor; n->tag = p->tag; free(p); } return n; }
Node* nappend(Node *l, Node *i) { if (!l) return i; Node *c = l; while (c->next) c = c->next; c->next = i; return l; }
void p_scalar(char *s) {
    if (!s) { printf("null"); return; }
    int quote = 0;
    if (strpbrk(s, ":#[]{}&*!|>-") || strchr(s, ' ')) quote = 1;
    if (quote) putchar('"');
    for (char *c = s; *c; c++) {
        if (*c == '"') printf("\\\""); else if (*c == '\\') printf("\\\\"); else putchar(*c);
    }
    if (quote) putchar('"');
}
void nyaml(Node *n, int d, int is_val) {
    if (!n) return;
    if (n->type == N_STREAM) { for (Node *c = n->children; c; c = c->next) nyaml(c, 0, 0); return; }
    if (n->type == N_DOC) {
        if (n->header) {
            char *h = strdup(n->header); char *p = strstr(h, "---");
            if (p && n->children && (n->children->tag || n->children->anchor)) {
                char *after = p + 3; *after = '\0'; printf("%s", h);
                if (n->children->tag) { printf(" !%s", n->children->tag); n->children->tag = NULL; }
                if (n->children->anchor) { printf(" &%s", n->children->anchor); n->children->anchor = NULL; }
                printf("%s", after); if (*after == '\0' && *(after-1) != '\n') putchar('\n');
            } else printf("%s", n->header);
            free(h);
        } else {
            printf("---");
            if (n->children && n->children->tag) { printf(" !%s", n->children->tag); n->children->tag = NULL; }
            if (n->children && n->children->anchor) { printf(" &%s", n->children->anchor); n->children->anchor = NULL; }
            printf("\n");
        }
        nyaml(n->children, 0, 0); return;
    }
    if (n->type == N_SEQ || n->type == N_MAP) {
        if (is_val) printf("\n");
        if (n->anchor) { for (int i=0; i<d*2; i++) putchar(' '); printf("&%s\n", n->anchor); }
        if (n->tag) { for (int i=0; i<d*2; i++) putchar(' '); printf("!%s\n", n->tag); }
        for (Node *c = n->children; c; ) {
            if (n->type == N_SEQ) { for (int i=0; i<d*2; i++) putchar(' '); printf("- "); nyaml(c, d+1, 1); c = c->next; }
            else {
                Node *key = c; Node *val = c->next; if (!val) break;
                for (int i=0; i<d*2; i++) putchar(' ');
                if (key->anchor) printf("&%s ", key->anchor); if (key->tag) printf("!%s ", key->tag);
                p_scalar(key->value); printf(": "); nyaml(val, d+1, 1); c = val->next;
            }
        }
    } else {
        if (n->anchor) printf("&%s ", n->anchor); if (n->tag) printf("!%s ", n->tag);
        if (n->type == N_SCALAR) { p_scalar(n->value); putchar('\n'); }
        else if (n->type == N_NULL) printf("null\n");
        else if (n->type == N_ALIAS) printf("*%s\n", n->value);
    }
}
void nast(Node *n, int d) {
    if (!n) return;
    for (int i=0; i<d*2; i++) putchar(' ');
    switch(n->type) {
        case N_SCALAR: printf("SCALAR: %s\n", n->value ? n->value : "null"); break;
        case N_SEQ: printf("SEQUENCE\n"); break;
        case N_MAP: printf("MAPPING\n"); break;
        case N_ALIAS: printf("ALIAS: %s\n", n->value); break;
        case N_STREAM: printf("STREAM\n"); break;
        case N_NULL: printf("SCALAR: null\n"); break;
        case N_DOC: printf("DOCUMENT\n"); break;
    }
    if (n->tag || n->anchor) {
        for (int i=0; i<(d+1)*2; i++) putchar(' ');
        if (n->tag) printf("TAG: %s\n", n->tag);
        if (n->anchor) printf("ANCHOR: %s\n", n->anchor);
    }
    if (n->children) {
        for (Node *c = n->children; c; c = c->next) {
            nast(c, d+1);
        }
    }
}
char* jscalar(char *s1, char *s2) { char *r = malloc(strlen(s1)+strlen(s2)+2); sprintf(r, "%s %s", s1, s2); free(s1); free(s2); return r; }
char* nlscalar(char *s1, char *s2) { char *r = malloc(strlen(s1)+strlen(s2)+2); sprintf(r, "%s\n%s", s1, s2); free(s1); free(s2); return r; }
char* load_prompt_file(const char *filename) { FILE *f = fopen(filename, "r"); if (!f) return NULL; fseek(f, 0, SEEK_END); long size = ftell(f); fseek(f, 0, SEEK_SET); char *c = malloc(size + 1); if (!c) { fclose(f); return NULL; } fread(c, 1, size, f); c[size] = '\0'; fclose(f); return c; }

#include <unistd.h>
extern FILE *yyin;
int main(int argc, char **argv) {
    int ast_mode = 0;
    char *filename = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--boot") == 0) {
            char *prompt = load_prompt_file("prompt");
            if (!prompt) {
                fprintf(stderr, "Error: Cannot load prompt file\n");
                return 1;
            }
            extern int yyparse();
            extern int run_test(const char *);
            int result = run_test(prompt);
            free(prompt);
            return result;
        }
        if (strcmp(argv[i], "--idempotent") == 0) {
            char *prompt = load_prompt_file("prompt");
            if (!prompt) {
                fprintf(stderr, "Error: Cannot load prompt file\n");
                return 1;
            }
            extern int run_test(const char *);
            int result = run_test(prompt);
            free(prompt);
            return result;
        }
        if (strcmp(argv[i], "--ast") == 0) {
            ast_mode = 1;
        } else if (argv[i][0] != '-') {
            filename = argv[i];
        }
    }

    if (filename) {
        yyin = fopen(filename, "r");
        if (!yyin) {
            fprintf(stderr, "Error: Cannot open file %s\n", filename);
            return 1;
        }
    }

    extern int yyparse();
    if (isatty(0) && !filename && !ast_mode) {
        printf("--- # " PROJECT_NAME " REPL 1.5.2026\n");
        printf("# Categorical YAML Programming Environment\n");
        printf("# Press Ctrl+D to exit, or use Python REPL (./repl.py) for enhanced features\n");
        printf("#\n");
        
        int line_count = 0;
        while (!feof(stdin)) {
            if (line_count == 0) printf(">>> "); else printf("... ");
            fflush(stdout);
            
            if (yyparse() == 0 && root) {
                nyaml(root, 0, 0);
                root = NULL;
                line_count = 0;
            } else {
                if (feof(stdin)) break;
                int c; while ((c = getchar()) != '\n' && c != EOF);
                if (c == EOF) break;
                line_count++;
            }
        }
        printf("\n# Goodbye!\n");
        return 0;
    }
    if (yyparse() == 0 && root) { 
        if (ast_mode || !isatty(0)) nast(root, 0);
        else nyaml(root, 0, 0); 
        return 0; 
    } 
    return 1; 
}
