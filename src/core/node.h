#ifndef NODE_H
#define NODE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    enum { N_SCALAR, N_SEQ, N_MAP, N_NULL, N_ALIAS, N_STREAM, N_DOC } type;
    char *scalar;
    char *anchor;
    char *tag;
    char *header;
    char *footer;
    int style; // ':', '"', '\'', '|', '>', '{', '[', 0 (block)
    struct Node **children;
} Node;

typedef Node** NodeList;

typedef union NodeUnion {
    char *str;
    struct Node *node;
    struct Node **list;
    void *ptr; // Generic pointer for extensions
    int num;   // Generic integer
} NodeUnion;

#define Y_STYPE NodeUnion
#define J_STYPE NodeUnion
#define L_STYPE NodeUnion
#define M_STYPE NodeUnion
#define SH_STYPE NodeUnion

extern Node *root;

#endif
