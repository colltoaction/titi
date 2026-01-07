#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "node.h"
#include "node_ops.h"
#include "node_print.h"
#include "util.h"
#include "m_util.h"

extern int m_parse();
extern void *m__scan_string(const char *);
extern int m_lineno;
extern int m_lex_destroy();

void m_error(const char *s) { fprintf(stderr, "MAKE Error at line %d: %s\n", m_lineno, s); }

int main(int argc, char **argv) {
    char *filename = "Makefile";
    char *target = NULL; (void)target;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
            filename = argv[++i];
        } else if (argv[i][0] != '-') {
            target = argv[i];
        }
    }

    char *input = u_load_file(filename);
    if (!input) {
        fprintf(stderr, "make: *** No targets specified and no makefile found.  Stop.\n");
        return 1;
    }

    root = NULL;
    m__scan_string(input);
    if (m_parse() == 0 && root) {
        // For bootstrapping, we just print the AST or the "executed" commands
        // In a real make, we'd walk the graph.
        // For now, let's just confirm we parsed it.
        nyaml(root, 0, 0);
        free(input);
        m_lex_destroy();
        return 0;
    }

    fprintf(stderr, "make: *** [Makefile] Error 1\n");
    free(input);
    m_lex_destroy();
    return 1;
}
