#include "mon.h"

Object mon_tensor_obj(Object A, Object B) {
    Node *n = nnew(N_SEQ);
    n->tag = strdup("tensor");
    Node **children = NULL;
    children = nappend(children, A);
    children = nappend(children, B);
    n->children = children;
    return n;
}

Morphism mon_tensor_mor(Morphism f, Morphism g) {
    Node *m = nnew(N_MAP);
    m->tag = strdup("tensor");
    Node **children = NULL;
    children = nappend(children, nscalar("left", 0));
    children = nappend(children, f);
    children = nappend(children, nscalar("right", 0));
    children = nappend(children, g);
    m->children = children;
    return m;
}

Object mon_unit() {
    Node *n = nnew(N_SCALAR);
    n->scalar = strdup("I");
    n->tag = strdup("unit");
    n->style = 0;
    return n;
}

Morphism mon_swap(Object A, Object B) {
    Node *m = nnew(N_MAP);
    m->tag = strdup("swap");
    Node **children = NULL;
    children = nappend(children, nscalar("left", 0));
    children = nappend(children, A);
    children = nappend(children, nscalar("right", 0));
    children = nappend(children, B);
    m->children = children;
    return m;
}

Morphism mon_copy(Object A) {
    Node *m = nnew(N_MAP);
    m->tag = strdup("copy");
    Node **children = NULL;
    children = nappend(children, nscalar("obj", 0));
    children = nappend(children, A);
    m->children = children;
    return m;
}

Morphism mon_merge(Object A) {
    Node *m = nnew(N_MAP);
    m->tag = strdup("merge");
    Node **children = NULL;
    children = nappend(children, nscalar("obj", 0));
    children = nappend(children, A);
    m->children = children;
    return m;
}
