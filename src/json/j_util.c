#include "j_util.h"

extern J_STYPE j_lval;

int j_token_char(int t) { return t; }
int j_token_key(int t) { return t; }

int j_token_str(const char* text, int len) {
    j_lval.str = strndup(text+1, len-2);
    return J_STRING;
}

int j_token_num(const char* text) {
    j_lval.str = strdup(text);
    return J_STRING;
}
