#ifndef SH_UTIL_H
#define SH_UTIL_H

#include "node.h"

int sh_token_word(const char* text);
void sh_cmd_cd(char* dir);
void sh_cmd_chroot(char* dir);
void sh_cmd_exec(char* cmd);
char* sh_append_arg(char* s1, char* s2);

#endif
