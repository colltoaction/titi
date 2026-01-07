#ifndef L_UTIL_H
#define L_UTIL_H

#define _POSIX_C_SOURCE 200809L

#include "node.h"
#include "parser_l.h"

// Actions
int l_token_char(int t);
int l_token_str(const char* text, int len);
int l_token_nil();
int l_token_atom(const char* text);

#endif
