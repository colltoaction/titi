#ifndef BNF_UTIL_H
#define BNF_UTIL_H

#include "node.h"
#include "util.h"

extern int b_lex(void);
extern int b_token_str(const char* text, int len);
extern Node* b_rule_create(char* name, Node* expression);

#endif
