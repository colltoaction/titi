#ifndef M_UTIL_H
#define M_UTIL_H

#include "util.h"
#include "m_parser.h"

extern M_STYPE m_lval;

// Actions
static inline int m_token_char(int t) { return u_token_char(t); }
static inline int m_token_target(const char* text, int len) {
    m_lval.str = u_ndup(text, len - 1);
    return M_TARGET;
}
static inline int m_token_cmd(const char* text) {
    m_lval.str = u_dup(text + 1);
    return M_CMD;
}
static inline int m_token_newline() { return M_NEWLINE; }

Node* m_rule_create(char* target, Node** lines);

#endif

