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

// Functions for grammar actions
int sh_token_word(const char* text);
void* sh_cmd_cd(char* dir);
void* sh_cmd_chroot(char* dir);
void* sh_cmd_exit();
void* sh_cmd_exec(Node** args, ShRedir *redirects);

void* sh_redir_new(int type, char *filename);
void* sh_redir_append(void *head, void *item);

void sh_reset_skip();
void sh_check_and();
void sh_check_or();
void* sh_list_semi(void *list, void *term);
void* sh_list_and(void *list, void *term);
void* sh_list_or(void *list, void *term);
void* sh_line_done(void *list);

#endif
