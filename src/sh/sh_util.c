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

int sh_token_word(const char* text) {
    sh_lval.str = strdup(text);
    return SH_WORD;
}

void sh_cmd_cd(char* dir) {
    char *path = dir;
    if (!path) path = getenv("HOME");
    if (path && chdir(path) != 0) {
        fprintf(stderr, "cd: %s: %s\n", path, strerror(errno));
    }
    if (dir) free(dir);
}

void sh_cmd_exec(Node** args) {
    if (!args) return;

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
    } else {
        // Parent
        int status;
        waitpid(pid, &status, 0);
    }

    free(argv);
    // Note: Nodes are freed by the parser or leaked (current implementation leaks AST nodes usually)
    // But since this is a shell command execution, we might want to free args here if we own them?
    // The parser creates them.
}

Node* sh_cmd_create(char* cmd, NodeList args) {
    Node *n = nnew(N_MAP);
    n->children = nappend(n->children, nscalar("cmd", ':'));
    n->children = nappend(n->children, nscalar(cmd, '"'));
    
    n->children = nappend(n->children, nscalar("args", ':'));
    n->children = nappend(n->children, nseq(args, 0));
    
    return n;
}
