#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "node.h"
#include "node_print.h"

#ifndef PROJECT_NAME
#define PROJECT_NAME "titi"
#endif

extern int yydebug;
extern int y_parse();
void y_error(const char *s) { fprintf(stderr, "YAML Error: %s\n", s); }

// Bootstrap logic: returns 0 if handled, 1 if not handled
int bootstrap_main(int argc, char **argv) {
    if (argc > 1) {
        if (strcmp(argv[1], "--boot") == 0) {
            printf("--- # " PROJECT_NAME " boot\n");
            return 0;
        }
    }
    return 1;
}

// POSIX kernel logic
int posix_main(int argc, char **argv) {
    // Enable debug mode if TITI_DEBUG is set
    if (getenv("TITI_DEBUG")) {
        yydebug = 1;
    }
    
    int opt;
    while ((opt = getopt(argc, argv, "")) != -1) {
        switch (opt) {
        default:
            fprintf(stderr, "Usage: %s [--boot]\n", argv[0]);
            exit(EXIT_FAILURE);
        }
    }
    
    if (isatty(0)) {
        printf("--- # " PROJECT_NAME " repl\n");
        while (!feof(stdin)) {
            printf("# ? "); fflush(stdout);
            if (y_parse() == 0 && root) {
                nyaml(root, 0, 0); printf("\n"); root = NULL;
            } else {
                if (feof(stdin)) break;
                // clear line?
                int c; while ((c = getchar()) != '\n' && c != EOF);
            }
        }
        return 0;
    }
    if (!y_parse() && root) { 
        nyaml(root, 0, 0); printf("\n"); return 0; 
    } 
    return 1;
}

int main(int argc, char **argv) {
    if (bootstrap_main(argc, argv) == 0) {
        return 0;
    }
    return posix_main(argc, argv);
}

