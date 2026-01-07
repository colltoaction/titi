#ifndef SH_UTIL_H
#define SH_UTIL_H

#include "node.h"

extern int sh_exit_status;

int sh_token_word(const char* text);
void sh_cmd_cd(char* dir);
int sh_cmd_exec(Node** args);

#endif
