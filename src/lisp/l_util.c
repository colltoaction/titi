#include "l_util.h"

extern L_STYPE l_lval;

int l_token_char(int t) { return t; }
int l_token_nil() { return L_NIL; }
int l_token_str(const char* text, int len) {
    l_lval.str = strndup(text+1, len-2);
    return L_STRING;
}
int l_token_atom(const char* text) {
    l_lval.str = strdup(text);
    return L_STRING;
}
