#include "m_util.h"
#include "node_ops.h"
#include "node_print.h"

extern M_STYPE m_lval;

int m_token_char(int t) { return t; }
int m_token_target(const char* text, int len) {
    m_lval.str = strndup(text, len-1);
    return M_TARGET;
}
int m_token_cmd(const char* text) {
    m_lval.str = strdup(text+1);
    return M_CMD;
}
int m_token_newline() { return M_NEWLINE; }

Node* m_rule_create(char* target, Node** lines) {
    Node *n = nnew(N_MAP);
    n->children = nappend(n->children, nscalar(target, ':'));
    n->children = nappend(n->children, nseq(lines, 0));
    return n;
}
