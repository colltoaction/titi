#ifndef J_UTIL_H
#define J_UTIL_H

#include "util.h"
#include "j_parser.h"

extern J_STYPE j_lval;

// Actions
int j_token_char(int t);
int j_token_str(const char* text, int len);
int j_token_key(int t);
int j_token_num(const char* text);

// Grammar helpers
NodeList j_pair_create(char* key, Node* val);

#endif
