#ifndef Y_UTIL_H
#define Y_UTIL_H

#include "util.h"
#include "node_ops.h"
#include "node_print.h"
#include "parser_y.h"

extern Y_STYPE y_lval;


extern int y_indent_stack[100], y_indent_level, y_flow_level;
extern int y_token_queue[1024], y_q_head, y_q_tail;
extern int y_cur_col;
extern int next_tok;

void y_enqueue(int t);
int y_dequeue();
int y_process_indent(int indent);
int y_calc_indent(const char *text, int len);
int y_handle_eof();

// Actions
int y_directive(const char* text);
int y_doc_start();
int y_doc_end();
int y_seq_entry(int len);
int y_map_key(int len);
int y_flow_start(int tok);
int y_flow_end(int tok);

static inline int y_anchor(const char* text) { y_lval.str = u_trim(text, strlen(text), 1, 0); return Y_ANCHOR; }
static inline int y_alias(const char* text) { y_lval.str = u_trim(text, strlen(text), 1, 0); return Y_ALIAS; }
static inline int y_tag(const char* text) { y_lval.str = u_trim(text, strlen(text), 1, 0); return Y_TAG; }

static inline int y_dquote(const char* text, int len) { y_lval.str = u_unquote(text, len); return Y_DQUOTE_STRING; }
static inline int y_squote(const char* text, int len) { y_lval.str = u_unquote(text, len); return Y_SQUOTE_STRING; }

int y_plain(const char* text);
static inline int y_literal(const char* text) { y_lval.str = u_dup(text); return Y_LITERAL; }
static inline int y_folded(const char* text) { y_lval.str = u_dup(text); return Y_FOLDED; }


int y_bol_comment(const char* text, int len);
int y_bol_indent(const char* text, int len);
int y_bol_node();
void y_reset_col();

// Lexer wrapper logic
#define YY_DECL int real_y_lex(void)
#define YY_USER_ACTION y_cur_col += y_leng;
#define YY_USER_INIT { BEGIN(BOL); }

int y_lex();
int real_y_lex();

// Parser helpers
char* y_directive_create(char* s);
char* y_directive_append(char* s1, char* s2);
char* y_anchor_str(char* s);
char* y_alias_str(char* s);
char* y_tag_str(char* s);
static inline char* y_special_str(const char* s) { return u_dup(s); }

Node* y_prop_create_anchor(char* s);
Node* y_prop_create_tag(char* s);
Node* y_prop_merge(Node* n1, Node* n2);

#endif
