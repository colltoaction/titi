#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "node.h"
#include "node_ops.h"
#include "node_print.h"
#include "util.h"


// Parser declarations
extern int y_parse();
extern int y_debug;
extern void *y__scan_string(const char *);
extern int y_lex_destroy();

extern int j_parse();
extern void *j__scan_string(const char *);
extern int j_lex_destroy();

extern int l_parse();
extern void *l__scan_string(const char *);
extern int l_lex_destroy();

extern int m_parse();
extern void *m__scan_string(const char *);
extern int m_lex_destroy();

extern int sh_parse();
extern void *sh__scan_string(const char *);
extern int sh_lex_destroy();

extern int b_parse();
extern void *b__scan_string(const char *);
extern int b_lex_destroy();

extern int r_parse();
extern void *r__scan_string(const char *);
extern int r_lex_destroy();

// Error handlers are now in their respective directories
extern void y_error(const char *s);
extern void j_error(const char *s);
extern void l_error(const char *s);
extern void m_error(const char *s);
extern void b_error(const char *s);
extern void sh_error(const char *s);
extern void r_error(const char *s);

int run_parsers(const char *input) {
    root = NULL;
    r__scan_string(input);
    if (r_parse() == 0) { r_lex_destroy(); return 0; }
    r_lex_destroy();

    root = NULL;
    y__scan_string(input);
    if (y_parse() == 0 && root) { y_lex_destroy(); return 0; }
    y_lex_destroy();

    root = NULL;
    j__scan_string(input);
    if (j_parse() == 0 && root) { j_lex_destroy(); return 0; }
    j_lex_destroy();

    root = NULL;
    l__scan_string(input);
    if (l_parse() == 0 && root) { l_lex_destroy(); return 0; }
    l_lex_destroy();

    root = NULL;
    m__scan_string(input);
    if (m_parse() == 0 && root) { m_lex_destroy(); return 0; }
    m_lex_destroy();

    root = NULL;
    b__scan_string(input);
    if (b_parse() == 0 && root) { b_lex_destroy(); return 0; }
    b_lex_destroy();

    root = NULL;
    sh__scan_string(input);
    if (sh_parse() == 0 && root) { sh_lex_destroy(); return 0; }
    sh_lex_destroy();

    return 1;
}



int main(int argc, char **argv) {
    y_debug = getenv("TITI_DEBUG") ? 1 : 0;
    int ast_mode = 0;
    int event_mode = 0;
    char *filename = NULL;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--ast") == 0) ast_mode = 1;
        else if (strcmp(argv[i], "--events") == 0) event_mode = 1;
        else if (argv[i][0] != '-') filename = argv[i];
    }

    if (isatty(0) && !filename && !ast_mode && !event_mode) {
        printf("--- # Titi REPL\n");
        char line[4096];
        while (printf(">>> "), fflush(stdout), fgets(line, sizeof(line), stdin)) {
            if (run_parsers(line) == 0) {
                nyaml(root, 0, 0);
                root = NULL;
            }
        }
        return 0;
    }

    char *input = NULL;
    if (filename) input = u_load_file(filename);
    else if (!isatty(0)) {
        // Read from stdin
        char buffer[4096];
        size_t size = 0;
        size_t capacity = 4096;
        input = malloc(capacity);
        size_t n;
        while ((n = fread(buffer, 1, sizeof(buffer), stdin)) > 0) {
            if (size + n >= capacity) {
                capacity *= 2;
                input = realloc(input, capacity);
            }
            memcpy(input + size, buffer, n);
            size += n;
        }
        input[size] = '\0';
    }

    if (input) {
        if (run_parsers(input) == 0) {
            if (event_mode) nevents(root);
            else if (ast_mode) nast(root, 0);
            else nyaml(root, 0, 0);
            free(input);
            return 0;
        }
        free(input);
    }

    return 1;
}
