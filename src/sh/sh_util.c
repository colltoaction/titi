#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>
#include "sh_util.h"
#include "parser_sh.h"
#include "util.h"
#include "node.h"
#include "node_ops.h"

int sh_exit_status = 0;

int sh_token_word(const char* text) {
    sh_lval.str = strdup(text);
    return SH_WORD;
}

void sh_cmd_cd(char* dir) {
    char *path = dir;
    if (!path) path = getenv("HOME");
    if (path && chdir(path) != 0) {
        fprintf(stderr, "cd: %s: %s\n", path, strerror(errno));
        sh_exit_status = 1;
    } else {
        sh_exit_status = 0;
    }
    if (dir) free(dir);
}

int sh_cmd_exec(Node** args) {
    if (!args) return 0;

    // Count arguments
    int count = 0;
    for (int i = 0; args[i]; i++) count++;

    // Create argv
    char **argv = malloc(sizeof(char*) * (count + 1));
    for (int i = 0; i < count; i++) {
        argv[i] = args[i]->scalar;
    }
    argv[count] = NULL;

    pid_t pid = fork();
    if (pid == 0) {
        // Child
        execvp(argv[0], argv);
        fprintf(stderr, "%s: %s\n", argv[0], strerror(errno));
        exit(127);
    } else if (pid < 0) {
        perror("fork");
        free(argv);
        return 1;
    } else {
        // Parent
        int status;
        waitpid(pid, &status, 0);
        free(argv);
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        } else {
            return 128 + WTERMSIG(status);
        }
    }
}
