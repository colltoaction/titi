#ifndef SH_UTIL_H
#define SH_UTIL_H

#include "node.h"

int sh_token_word(const char* text);
void sh_cmd_cd(char* dir);
void sh_cmd_exec(Node** args);
Node* sh_cmd_create(char* cmd, NodeList args);

#endif
