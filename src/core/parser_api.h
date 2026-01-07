#ifndef PARSER_API_H
#define PARSER_API_H

#include "node.h"

// YAML Parser
extern int y_lex();
extern void y_error(const char *s);

// JSON Parser
extern int j_lex();
extern void j_error(const char *s);

// LISP Parser
extern int l_lex();
extern void l_error(const char *s);

// Makefile Parser
extern int m_lex();
extern void m_error(const char *s);

#endif
