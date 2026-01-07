#ifndef M_UTIL_H
#define M_UTIL_H

#include "util.h"

// Actions
int m_token_char(int t);
int m_token_var(const char* text, int len);
int m_token_target(const char* text, int len);
int m_token_cmd(const char* text);
int m_token_word(const char* text);
int m_token_newline();

Node* m_rule_create(char* target, NodeList deps, NodeList lines);
NodeList m_var_append(NodeList list, char* word);
Node* m_var_create(char* name, NodeList words);
Node* m_include_create(NodeList words);

#endif
