#ifndef NODE_OPS_H
#define NODE_OPS_H

#include "node.h"

Node *nnew(int type);
Node *nscalar(char *s, int style);
Node *nnull();
Node *nalias(char *s);
Node *ndoc(Node *n, char *h);
Node **nappend(Node **list, Node *n);
Node **nconcat(Node **l1, Node **l2);
Node *nseq(Node **list, int style);
Node *nmap(Node **list, int style);
Node *napply(Node *n, Node *props);

char *jscalar(char *s1, char *s2);
char *nlscalar(char *s1, char *s2);

// LISP-inspired core
Node *ncons(Node *car, Node *cdr);
Node *ncar(Node *n);
Node *ncdr(Node *n);

#endif
