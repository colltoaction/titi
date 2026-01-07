#include "j_util.h"
#include "node_ops.h"

// Actions
int j_token_char(int t) { return u_token_char(t); }

int j_token_str(const char* text, int len) {
    j_lval.str = u_unquote(text, len);
    return J_STRING;
}

int j_token_key(int t) { return u_token_char(t); }

int j_token_num(const char* text) {
    j_lval.str = u_dup(text);
    return J_STRING;
}

NodeList j_pair_create(char* key, Node* val) {
    return nappend(nappend(NULL, nscalar(key, '"')), val);
}
