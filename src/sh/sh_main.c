#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "node.h"
#include "sh_util.h"

extern int sh_parse();
extern void *sh__scan_string(const char *);
extern int sh_lex_destroy();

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

#include "sh_readline.h"

int main(int argc, char **argv) {
    char *user = getenv("USER");
    if (!user) user = "titi";
    char cwd[1024];

    // Debug logging
    FILE *log_file = fopen("/tmp/sh.log", "a");
    if (log_file) {
        fprintf(log_file, "Starting sh. Args:");
        for (int i = 0; i < argc; i++) {
            fprintf(log_file, " '%s'", argv[i]);
        }
        fprintf(log_file, "\n");
        fclose(log_file);
    }

    // Check for arguments
    int arg_idx = 1;
    while (arg_idx < argc) {
        if (strcmp(argv[arg_idx], "-c") == 0) {
            if (arg_idx + 1 < argc) {
                process_command(argv[arg_idx + 1]);
                return 0;
            } else {
                fprintf(stderr, "sh: -c requires an argument\n");
                return 1;
            }
        } else if (argv[arg_idx][0] == '-') {
            // Ignore other flags like -l, -i for now
            arg_idx++;
        } else {
            // Assume script file
            FILE *f = fopen(argv[arg_idx], "r");
            if (!f) {
                perror(argv[arg_idx]);
                return 1;
            }
            // Read file line by line
            char line[4096];
            while (fgets(line, sizeof(line), f)) {
                sh__scan_string(line);
                sh_parse();
                sh_lex_destroy();
            }
            fclose(f);
            return 0;
        }
    }

    // Interactive mode
    int interactive = isatty(0);
    char history_path[1024];
    if (interactive) {
        printf("Welcome to sh (Grammar-based)\n");
        char *home = getenv("HOME");
        if (home) {
            char sys_hist[1024];
            // Load system history first
            snprintf(sys_hist, sizeof(sys_hist), "%s/.bash_history", home);
            sh_history_load(sys_hist);
            snprintf(sys_hist, sizeof(sys_hist), "%s/.zsh_history", home);
            sh_history_load(sys_hist);
            
            // Mark session start after loading system history
            sh_history_mark_session_start();

            // Load titi history last (so recent titi commands are at the end)
            snprintf(history_path, sizeof(history_path), "%s/.titi_history", home);
            sh_history_load(history_path);
        }
    }


    while (1) {
        char *input_line = NULL;
        
        if (interactive) {
            char prompt[2048];
            if (getcwd(cwd, sizeof(cwd)) != NULL) {
                snprintf(prompt, sizeof(prompt), "\x1b[32m%s@titi\x1b[0m:\x1b[34m%s\x1b[0m$ ", user, cwd);
            } else {
                snprintf(prompt, sizeof(prompt), "\x1b[32m%s@titi\x1b[0m:\x1b[34m?\x1b[0m$ ", user);
            }
            
            input_line = sh_readline(prompt);
            if (!input_line) {
                printf("exit\n"); // Ctrl+D
                break;
            }
            
            // Add to history
            sh_history_add(input_line);
            
            // Append to history files
            if (getenv("HOME")) {
                char sys_hist[1024];
                snprintf(sys_hist, sizeof(sys_hist), "%s/.bash_history", getenv("HOME"));
                sh_history_append(sys_hist, input_line);
                sh_history_append(history_path, input_line);
            }
            
            // Append newline for grammar

            size_t len = strlen(input_line);
            char *grammar_input = malloc(len + 2);
            strcpy(grammar_input, input_line);
            grammar_input[len] = '\n';
            grammar_input[len+1] = '\0';
            
            sh__scan_string(grammar_input);
            sh_parse();
            sh_lex_destroy();
            
            free(grammar_input);
            free(input_line);
        } else {
            char line[4096];
            if (!fgets(line, sizeof(line), stdin)) break;
            sh__scan_string(line);
            sh_parse();
            sh_lex_destroy();
        }
    }

    return 0;
}
