#include <stdlib.h>
#include <string.h>
#include "bnf_util.h"
#include "parser_b.h"
#include "node_ops.h"

int b_token_str(const char* text, int len) {
    b_lval.str = u_unquote(text, len);
    return B_STRING;
}

Node* b_rule_create(char* name, Node* expression) {
    Node* n = nnew(N_MAP);
    n->children = nappend(n->children, nscalar(name, '<'));
    n->children = nappend(n->children, expression);
    return n;
}
