#include "m_util.h"
#include "node_ops.h"
#include "node_print.h"



Node* m_rule_create(char* target, Node** lines) {
    Node *n = nnew(N_MAP);
    n->children = nappend(n->children, nscalar(target, ':'));
    n->children = nappend(n->children, nseq(lines, 0));
    return n;
}
