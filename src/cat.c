#include "cat.h"
#include "core/node_ops.h"

Morphism cat_id(Object A) {
    Node *m = nnew(N_MAP);
    m->tag = strdup("id");
    Node **children = NULL;
    children = nappend(children, nscalar("dom", 0));
    children = nappend(children, A);
    children = nappend(children, nscalar("cod", 0));
    children = nappend(children, A);
    m->children = children;
    return m;
}

Morphism cat_compose(Morphism f, Morphism g) {
    Node *m = nnew(N_MAP);
    m->tag = strdup("compose");
    Node **children = NULL;
    children = nappend(children, nscalar("first", 0));
    children = nappend(children, f);
    children = nappend(children, nscalar("second", 0));
    children = nappend(children, g);
    m->children = children;
    return m;
}
