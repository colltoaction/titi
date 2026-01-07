#ifndef J_UTIL_H
#define J_UTIL_H

#define _POSIX_C_SOURCE 200809L

#include "node.h"
#include "parser_j.h"

// Actions
int j_token_char(int t);
int j_token_str(const char* text, int len);
int j_token_key(int t);
int j_token_num(const char* text);

#endif
