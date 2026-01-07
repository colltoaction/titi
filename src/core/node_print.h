#ifndef NODE_PRINT_H
#define NODE_PRINT_H

#include "node.h"

void p_scalar(char *s);
void nyaml(Node *n, int indent, int is_seq);
void nast(Node *n, int d);
void nevents(Node *n);

void yyerror(const char *s);
extern int yylineno;
extern char *yytext;

#endif
