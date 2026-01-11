#ifndef SH_UTIL_H
#define SH_UTIL_H

#include "node.h"

// Redirection structure
typedef struct ShRedir {
    enum { SH_REDIR_OUT, SH_REDIR_APPEND } type;
    char *filename;
    struct ShRedir *next;
} ShRedir;

// Global state for execution control
extern int sh_last_status;
extern int sh_skip;
extern int sh_errexit;
extern int sh_nounset;

// AST Node Types
typedef enum { SH_ATOM_CMD, SH_ATOM_PIPE, SH_ATOM_BUILTIN } ShAtomType;

typedef struct ShAtom {
    ShAtomType type;
} ShAtom;

typedef struct ShCmd {
    ShAtom base;
    Node **args;
    ShRedir *redirects;
} ShCmd;

typedef struct ShPipe {
    ShAtom base;
    ShAtom *left;
    ShAtom *right;
} ShPipe;

typedef enum { SH_BUILTIN_CD, SH_BUILTIN_CHROOT, SH_BUILTIN_EXIT, SH_BUILTIN_SET, SH_BUILTIN_YAML, SH_BUILTIN_HISTORY } ShBuiltinType;


typedef struct ShBuiltin {
    ShAtom base;
    ShBuiltinType type;
    char *arg; // Directory for cd/chroot
} ShBuiltin;

// Functions for grammar actions (building AST)
int sh_token_word(const char* text);
void* sh_new_cmd(Node** args, ShRedir *redirects);
void* sh_new_pipe(void *left, void *right);
void* sh_new_builtin(int type, char *arg);

// Execution
void sh_run(void *atom);

void* sh_redir_new(int type, char *filename);
void* sh_redir_append(void *head, void *item);

void sh_reset_skip();
void sh_check_and();
void sh_check_or();

// List handling
void* sh_list_semi(void *list, void *term);
void* sh_list_and(void *list, void *term);
void* sh_list_or(void *list, void *term);
void* sh_line_done(void *list);

#endif
