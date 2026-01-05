#ifndef TITI_H
#define TITI_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Node {
    enum { N_SCALAR, N_SEQ, N_MAP, N_ALIAS, N_STREAM, N_NULL, N_DOC } type;
    char *tag, *anchor, *value, *header;
    struct Node *children, *next;
} Node;
extern Node *root;
Node* nnew(int type);
Node* nscalar(char *v);
Node* nseq(Node *c);
Node* nmap(Node *c);
Node* nalias(char *v);
Node* nnull();
Node* ndoc(Node *n, char *h);
Node* napply(Node *n, Node *p);
Node* nappend(Node *l, Node *i);
void p_scalar(char *s);
void nyaml(Node *n, int d, int is_val);
void nast(Node *n, int d);
char* jscalar(char *s1, char *s2);
char* nlscalar(char *s1, char *s2);
char* load_prompt_file(const char *filename);
#endif
