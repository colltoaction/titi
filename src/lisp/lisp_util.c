#include "lisp_util.h"

// Actions
int l_token_char(int t) { return u_token_char(t); }

int l_token_nil() { return L_NIL; }

int l_token_str(const char* text, int len) {
    l_lval.str = u_unquote(text, len);
    return L_STRING;
}

int l_token_atom(const char* text) {
    l_lval.str = u_dup(text);
    return L_STRING;
}
