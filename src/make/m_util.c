#include <ctype.h>
#include "m_util.h"
#include "m_parser.h"
#include "node_ops.h"
#include "node_print.h"

int m_token_char(int t) { return u_token_char(t); }

int m_token_var(const char* text, int len) {
    while (len > 0 && isspace(text[len-1])) len--;
    m_lval.str = u_ndup(text, len);
    return M_VAR;
}

int m_token_target(const char* text, int len) {
    while (len > 0 && isspace(text[len-1])) len--;
    m_lval.str = u_ndup(text, len);
    return M_TARGET;
}

int m_token_cmd(const char* text) {
    m_lval.str = u_dup(text + 1);
    return M_CMD;
}

int m_token_word(const char* text) {
    m_lval.str = u_dup(text);
    return M_WORD;
}

int m_token_newline() { return M_NEWLINE; }

Node* m_rule_create(char* target, NodeList deps) {
    NodeList lines = NULL;
    Node *n = nnew(N_MAP);
    n->children = nappend(n->children, nscalar(target, ':'));
    
    Node *r = nnew(N_MAP);
    r->children = nappend(r->children, nscalar("deps", ':'));
    r->children = nappend(r->children, nseq(deps, 0));
    r->children = nappend(r->children, nscalar("cmds", ':'));
    r->children = nappend(r->children, nseq(lines, 0));
    
    n->children = nappend(n->children, r);
    return n;
}

NodeList m_var_append(NodeList list, char* word) {
    return nappend(list, nscalar(word, 0));
}

Node* m_var_create(char* name, NodeList words) {
    Node *n = nnew(N_MAP);
    n->children = nappend(n->children, nscalar(name, ':'));
    n->children = nappend(n->children, nseq(words, 0));
    return n;
}

Node* m_include_create(NodeList words) {
    Node *n = nnew(N_MAP);
    n->children = nappend(n->children, nscalar("include", ':'));
    n->children = nappend(n->children, nseq(words, 0));
    return n;
}
