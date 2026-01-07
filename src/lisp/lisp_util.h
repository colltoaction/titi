#ifndef L_UTIL_H
#define L_UTIL_H

#include "util.h"
#include "l_parser.h"

extern L_STYPE l_lval;

// Actions
int l_token_char(int t);
int l_token_nil();
int l_token_str(const char* text, int len);
int l_token_atom(const char* text);

#endif
