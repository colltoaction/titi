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

// Helper to process a command string
void process_command(const char *cmd) {
    // Append newline because the grammar expects it
    char *input = malloc(strlen(cmd) + 2);
    strcpy(input, cmd);
    strcat(input, "\n");

    sh__scan_string(input);
    sh_parse();
    sh_lex_destroy();
    free(input);
}

int main(int argc, char **argv) {
    char *user = getenv("USER");
    if (!user) user = "titi";
    char cwd[1024];

    // Check for arguments
    if (argc > 1) {
        if (strcmp(argv[1], "-c") == 0) {
            if (argc > 2) {
                process_command(argv[2]);
                return sh_exit_status;
            } else {
                fprintf(stderr, "sh: -c requires an argument\n");
                return 1;
            }
        } else {
            // Assume script file
            FILE *f = fopen(argv[1], "r");
            if (!f) {
                perror(argv[1]);
                return 1;
            }
            // Read file line by line
            char line[4096];
            while (fgets(line, sizeof(line), f)) {
                sh__scan_string(line);
                sh_parse();
                sh_lex_destroy();
                // In a script, if a command fails, should we exit?
                // Standard shell behavior depends on -e.
                // For now, let's keep going but return last status at end.
            }
            fclose(f);
            return sh_exit_status;
        }
    }

    // Interactive mode
    printf("Welcome to titi-sh (Grammar-based)\n");

    while (1) {
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s@titi:%s$ ", user, cwd);
        } else {
            printf("%s@titi:?$ ", user);
        }
        fflush(stdout);

        char line[4096];
        if (!fgets(line, sizeof(line), stdin)) break;

        sh__scan_string(line);
        sh_parse();
        sh_lex_destroy();
    }
    return sh_exit_status;
}
