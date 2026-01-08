#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "sh_util.h"
#include "parser_sh.h"
#include "util.h"
#include "node.h"
#include "node_ops.h"

int sh_last_status = 0;
int sh_skip = 0;

void sh_reset_skip() {
    sh_skip = 0;
}

void sh_check_and() {
    if (sh_last_status != 0) sh_skip = 1;
    else sh_skip = 0;
}

void sh_check_or() {
    if (sh_last_status == 0) sh_skip = 1;
    else sh_skip = 0;
}

// Wrappers for grammar
void* sh_list_semi(void *list, void *term) {
    (void)list; (void)term;
    sh_skip = 0;
    return NULL;
}

void* sh_list_and(void *list, void *term) {
    (void)list; (void)term;
    // The grammar calls this BEFORE term is executed?
    // Wait, the grammar rule is: `list SH_AND { sh_check_and(); } term`
    // So the action is embedded.
    // If I move C to .c, I should use a function that is called in the action.
    // But bison embedded actions `{ ... }` are executed mid-rule.
    // If I use `list : list SH_AND term` and handle logic in `term` or `list`, it's harder.
    // So I will keep the mid-rule action but call a C function.
    // `list : list SH_AND { sh_do_check_and(); } term`
    sh_check_and();
    return NULL;
}

void* sh_list_or(void *list, void *term) {
    (void)list; (void)term;
    sh_check_or();
    return NULL;
}

void* sh_line_done(void *list) {
    (void)list;
    sh_reset_skip();
    return NULL;
}

int sh_token_word(const char* text) {
    sh_lval.str = strdup(text);
    return SH_WORD;
}

void* sh_cmd_cd(char* dir) {
    if (sh_skip) return NULL;
    char *path = dir;
    if (!path) path = getenv("HOME");
    if (path && chdir(path) != 0) {
        fprintf(stderr, "cd: %s: %s\n", path, strerror(errno));
        sh_last_status = 1;
    } else {
        sh_last_status = 0;
    }
    if (dir) free(dir);
    return NULL;
}

void* sh_cmd_chroot(char* dir) {
    if (sh_skip) return NULL;
    if (dir && chroot(dir) != 0) {
        perror("chroot");
        sh_last_status = 1;
    } else {
        sh_last_status = 0;
    }
    if (dir) free(dir);
    return NULL;
}

void* sh_cmd_exit() {
    if (sh_skip) return NULL;
    exit(0);
    return NULL;
}

void* sh_cmd_exec(Node** args, ShRedir *redirects) {
    if (sh_skip) {
        // Free redirects if skipped
        while (redirects) {
            ShRedir *next = redirects->next;
            free(redirects);
            redirects = next;
        }
        return NULL;
    }
    if (!args) {
        // Free redirects if no args
        while (redirects) {
            ShRedir *next = redirects->next;
            free(redirects);
            redirects = next;
        }
        return NULL;
    }

    int count = 0;
    for (int i = 0; args[i]; i++) count++;

    char **argv = malloc(sizeof(char*) * (count + 1));
    for (int i = 0; i < count; i++) {
        argv[i] = args[i]->scalar;
    }
    argv[count] = NULL;

    fflush(stdout);

    pid_t pid = fork();
    if (pid == 0) {
        // Child
        while (redirects) {
            int fd;
            if (redirects->type == SH_REDIR_APPEND) {
                fd = open(redirects->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
            } else {
                fd = open(redirects->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            }
            if (fd < 0) {
                perror(redirects->filename);
                exit(1);
            }
            if (dup2(fd, STDOUT_FILENO) < 0) {
                perror("dup2");
                exit(1);
            }
            close(fd);
            redirects = redirects->next;
        }

        execvp(argv[0], argv);
        fprintf(stderr, "%s: %s\n", argv[0], strerror(errno));
        exit(127);
    } else if (pid < 0) {
        perror("fork");
        sh_last_status = 1;
    } else {
        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            sh_last_status = WEXITSTATUS(status);
        } else {
            sh_last_status = 128 + WTERMSIG(status);
        }
    }

    free(argv);
    // Free redirects
    while (redirects) {
        ShRedir *next = redirects->next;
        free(redirects);
        redirects = next;
    }
    return NULL;
}

void* sh_redir_new(int type, char *filename) {
    ShRedir *r = malloc(sizeof(ShRedir));
    r->type = type; // 0 for out, 1 for append
    r->filename = filename;
    r->next = NULL;
    return r;
}

void* sh_redir_append(void *head, void *item) {
    ShRedir *h = (ShRedir*)head;
    ShRedir *i = (ShRedir*)item;
    if (!h) return i;
    ShRedir *last = h;
    while (last->next) last = last->next;
    last->next = i;
    return h;
}

Node* sh_cmd_create(char* cmd, NodeList args) {
    Node *n = nnew(N_MAP);
    n->children = nappend(n->children, nscalar("cmd", ':'));
    n->children = nappend(n->children, nscalar(cmd, '"'));
    
    n->children = nappend(n->children, nscalar("args", ':'));
    n->children = nappend(n->children, nseq(args, 0));
    
    return n;
}
