#ifndef L_UTIL_H
#define L_UTIL_H

#include "util.h"
#include "l_parser.h"

extern L_STYPE l_lval;

// Actions
static inline int l_token_char(int t) { return u_token_char(t); }
static inline int l_token_nil() { return L_NIL; }
static inline int l_token_str(const char* text, int len) {
    l_lval.str = u_unquote(text, len);
    return L_STRING;
}
static inline int l_token_atom(const char* text) {
    l_lval.str = u_dup(text);
    return L_STRING;
}

#endif


