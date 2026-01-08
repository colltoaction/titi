#include "node.h"
#include "node_ops.h"
#include "mini_libc.h"

// Lexer helpers needed by generated code
typedef union NodeUnion {
    char *str;
    struct Node *node;
    struct Node **list;
} YYSTYPE;

#include "sh.tab.h"

extern YYSTYPE sh_lval;

int sh_token_word(const char* text) {
    sh_lval.str = strdup(text);
    return SH_WORD;
}

Node* sh_cmd_create(char* cmd, NodeList args) {
    Node *n = nnew(N_MAP);
    n->children = nappend(NULL, nscalar("cmd", ':'));
    n->children = nappend(n->children, nscalar(cmd, '"'));
    
    if (args) {
        n->children = nappend(n->children, nscalar("args", ':'));
        n->children = nappend(n->children, nseq(args, 0));
    }
    return n;
}

// Execution
void sh_run_node(Node *n) {
    if (!n) return;
    if (n->type == N_SEQ) {
        if (n->children) {
            for (int i = 0; n->children[i]; i++) {
                sh_run_node(n->children[i]);
            }
        }
    } else if (n->type == N_MAP) {
        // Extract command name
        char *cmd = NULL;
        Node *args = NULL;
        if (n->children) {
            for (int i = 0; n->children[i]; i += 2) {
                if (strcmp(n->children[i]->scalar, "cmd") == 0) {
                    cmd = n->children[i+1]->scalar;
                } else if (strcmp(n->children[i]->scalar, "args") == 0) {
                    args = n->children[i+1];
                }
            }
        }

        if (cmd) {
            if (strcmp(cmd, "cd") == 0) {
                if (args && args->children && args->children[0]) {
                    printf("cd %s (simulated)\n", args->children[0]->scalar);
                } else {
                    printf("cd home\n");
                }
            } else if (strcmp(cmd, "exit") == 0) {
                printf("exit\n");
            } else if (strcmp(cmd, "echo") == 0) {
                 if (args && args->children) {
                    for (int i=0; args->children[i]; i++) {
                        printf("%s ", args->children[i]->scalar);
                    }
                    printf("\n");
                 }
            } else if (strcmp(cmd, "help") == 0) {
                printf("Available commands: cd, exit, echo, help\n");
            } else {
                printf("Unknown command: %s\n", cmd);
            }
        }
    }
}

void sh_run_root() {
    if (root) {
        sh_run_node(root);
        // Clean up root? nfree(root);
        root = NULL;
    }
}
