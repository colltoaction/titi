#ifndef J_UTIL_H
#define J_UTIL_H

#include "util.h"
#include "j_parser.h"

extern J_STYPE j_lval;

// Actions
static inline int j_token_char(int t) { return u_token_char(t); }
static inline int j_token_str(const char* text, int len) {
    j_lval.str = u_unquote(text, len);
    return J_STRING;
}
static inline int j_token_key(int t) { return u_token_char(t); }
static inline int j_token_num(const char* text) {
    j_lval.str = u_dup(text);
    return J_STRING;
}

#endif


