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

// Helper to free AST
void sh_free_atom(ShAtom *atom) {
    if (!atom) return;
    if (atom->type == SH_ATOM_CMD) {
        ShCmd *cmd = (ShCmd*)atom;
        // Nodes are managed by node allocator usually, avoiding detailed free for now
        // But redirects should be freed
        ShRedir *r = cmd->redirects;
        while (r) {
            ShRedir *next = r->next;
            free(r);
            r = next;
        }
        free(cmd);
    } else if (atom->type == SH_ATOM_PIPE) {
        ShPipe *p = (ShPipe*)atom;
        sh_free_atom(p->left);
        sh_free_atom(p->right);
        free(p);
    } else if (atom->type == SH_ATOM_BUILTIN) {
        ShBuiltin *b = (ShBuiltin*)atom;
        if (b->arg) free(b->arg);
        free(b);
    }
}

// AST Builders
void* sh_new_cmd(Node** args, ShRedir *redirects) {
    if (!args) {
        // Syntax error or empty command
        return NULL;
    }
    ShCmd *cmd = malloc(sizeof(ShCmd));
    cmd->base.type = SH_ATOM_CMD;
    cmd->args = args;
    cmd->redirects = redirects;
    return cmd;
}

void* sh_new_pipe(void *left, void *right) {
    if (!left || !right) return NULL;
    ShPipe *p = malloc(sizeof(ShPipe));
    p->base.type = SH_ATOM_PIPE;
    p->left = (ShAtom*)left;
    p->right = (ShAtom*)right;
    return p;
}

void* sh_new_builtin(int type, char *arg) {
    ShBuiltin *b = malloc(sizeof(ShBuiltin));
    b->base.type = SH_ATOM_BUILTIN;
    b->type = (ShBuiltinType)type;
    b->arg = arg;
    return b;
}

// Execution Logic

void sh_run_builtin(ShBuiltin *b) {
    switch (b->type) {
        case SH_BUILTIN_CD: {
            char *path = b->arg;
            if (!path) path = getenv("HOME");
            if (path && chdir(path) != 0) {
                fprintf(stderr, "cd: %s: %s\n", path, strerror(errno));
                sh_last_status = 1;
            } else {
                sh_last_status = 0;
            }
            break;
        }
        case SH_BUILTIN_CHROOT: {
            if (b->arg && chroot(b->arg) != 0) {
                perror("chroot");
                sh_last_status = 1;
            } else {
                sh_last_status = 0;
            }
            break;
        }
        case SH_BUILTIN_EXIT:
            exit(0);
            break;
    }
}

void sh_run_cmd(ShCmd *cmd) {
    int count = 0;
    Node **args = cmd->args;
    for (int i = 0; args[i]; i++) count++;

    char **argv = malloc(sizeof(char*) * (count + 1));
    for (int i = 0; i < count; i++) {
        argv[i] = args[i]->scalar;
    }
    argv[count] = NULL;
    
    // Check if empty
    if (count == 0) {
        free(argv);
        return;
    }

    fflush(stdout);

    pid_t pid = fork();
    if (pid == 0) {
        // Child
        ShRedir *redirects = cmd->redirects;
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
}

void sh_run_pipe(ShPipe *p) {
    int fd[2];
    if (pipe(fd) < 0) {
        perror("pipe");
        sh_last_status = 1;
        return;
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        // Left child (writer)
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        sh_run(p->left);
        exit(sh_last_status);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        // Right child (reader)
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        sh_run(p->right);
        exit(sh_last_status);
    }

    // Parent
    close(fd[0]);
    close(fd[1]);
    
    int status1, status2;
    waitpid(pid1, &status1, 0);
    waitpid(pid2, &status2, 0);
    
    // Status is determined by the last command in the pipeline
    if (WIFEXITED(status2)) {
        sh_last_status = WEXITSTATUS(status2);
    } else {
        sh_last_status = 128 + WTERMSIG(status2);
    }
}

void sh_run(void *atom) {
    if (!atom || sh_skip) return;
    
    ShAtom *a = (ShAtom*)atom;
    if (a->type == SH_ATOM_CMD) {
        sh_run_cmd((ShCmd*)a);
    } else if (a->type == SH_ATOM_PIPE) {
        sh_run_pipe((ShPipe*)a);
    } else if (a->type == SH_ATOM_BUILTIN) {
        sh_run_builtin((ShBuiltin*)a);
    }
}

// Wrappers for grammar
void* sh_list_semi(void *list, void *term) {
    (void)list;
    sh_run(term);
    sh_free_atom((ShAtom*)term);
    sh_skip = 0;
    return NULL;
}

void* sh_list_and(void *list, void *term) {
    (void)list;
    sh_run(term);
    sh_free_atom((ShAtom*)term);
    if (sh_last_status == 0) sh_skip = 0; // If success, don't skip check logic? 
    // Wait, the logic is: SH_AND sets sh_skip BEFORE term.
    // list SH_AND { sh_check_and(); } term
    // sh_check_and checks previous status.
    // If we just ran term, next check will see its status.
    return NULL;
}

void* sh_list_or(void *list, void *term) {
    (void)list;
    sh_run(term);
    sh_free_atom((ShAtom*)term);
    return NULL;
}

void* sh_line_done(void *term) {
    // If standalone term on a line
    sh_run(term);
    sh_free_atom((ShAtom*)term);
    sh_reset_skip();
    return NULL;
}

int sh_token_word(const char* text) {
    sh_lval.str = strdup(text);
    return SH_WORD;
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
