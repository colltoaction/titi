#ifndef M_UTIL_H
#define M_UTIL_H

#define _POSIX_C_SOURCE 200809L

#include <string.h>
#include "node.h"
#include "parser_m.h"

// Actions
int m_token_char(int t);
int m_token_target(const char* text, int len);
int m_token_cmd(const char* text);
int m_token_newline();

Node* m_rule_create(char* target, Node** lines);

#endif
