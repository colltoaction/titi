#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "node.h"
#include "sh_util.h"

extern int sh_parse();
extern void *sh__scan_string(const char *);
extern int sh_lex_destroy();

void sh_error(const char *s) {
    fprintf(stderr, "sh: %s\n", s);
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    char line[4096];
    char *user = getenv("USER");
    if (!user) user = "titi";
    char cwd[1024];

    printf("Welcome to titi-sh (Grammar-based)\n");

    while (1) {
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s@titi:%s$ ", user, cwd);
        } else {
            printf("%s@titi:?$ ", user);
        }
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) break;

        sh__scan_string(line);
        sh_parse();
        sh_lex_destroy();
    }
    return 0;
}
