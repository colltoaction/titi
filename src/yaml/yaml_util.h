#ifndef Y_UTIL_H
#define Y_UTIL_H

#include "util.h"
#include "node_ops.h"
#include "node_print.h"
#include "node_print.h"
#include "parser_y.h"

#define Y_IGNORE -1

extern Y_STYPE y_lval;


extern int y_indent_stack[100], y_indent_level, y_flow_level;
extern int y_token_queue[1024], y_q_head, y_q_tail;
extern int y_cur_col;
extern int next_tok;
extern int y_expect_indent;
extern int y_last_was_complex;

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

int y_anchor(const char* text);
int y_alias(const char* text);
int y_tag(const char* text);
int y_squote(const char* text, int len);
int y_plain(const char* text);

int y_literal(const char* text);
int y_folded(const char* text);
int y_dquote(const char* text, int len);
int y_token_error(const char* msg);


int y_bol_indent(const char* text, int len);
int y_bol_node();
int y_reset_col();

// Lexer wrapper logic
#define YY_DECL int real_y_lex(void)
#define YY_USER_ACTION y_cur_col += y_leng;
#define YY_USER_INIT { BEGIN(BOL); }

int y_lex();
int real_y_lex();

Node* y_stream_init();
Node* y_stream_append(Node* stream, Node* doc);
void y_stream_mark_explicit_end(Node* stream);
Node* y_stream_handle_end(Node* stream);
Node* y_stream_handle_end_append(Node* stream, Node* doc);
Node* y_doc_create(Node* n, const char* meta);
Node* y_doc_create_empty(const char* meta);
Node* y_marked_doc_create(Node* n, const char* meta);
Node* y_marked_doc_empty(const char* meta);
Node* y_node_apply(Node* n, Node* props);
Node* y_node_apply_empty(Node* props);
Node* y_map_create(NodeList items, char flow);
Node* y_seq_create(NodeList items, char flow);
Node* y_scalar_create(char* val, char type);
Node* y_scalar_create_chomped(char* val, char* mod, char type);
Node* y_alias_create(char* val);
NodeList y_item_append(NodeList list, Node* item);
NodeList y_map_entry(Node* key, Node* val);
NodeList y_map_entry_empty(Node* key);
NodeList y_seq_entry_create(Node* item);
NodeList y_list_concat(NodeList l1, NodeList l2);

Node* y_stream_start_with(Node* doc);
Node* y_doc_from_map(NodeList list);
Node* y_doc_from_seq(NodeList list);
Node* y_marked_doc_from_map(NodeList list, char* meta);
Node* y_marked_doc_from_seq(NodeList list, char* meta);
NodeList y_list_concat(NodeList l1, NodeList l2);
char* y_scalar_join(char* s1, char* s2);
char* y_nl_scalar(char* s1, char* s2);

char* y_directive_create(char* s);
char* y_directive_append(char* s1, char* s2);
char* y_anchor_str(char* s);
char* y_alias_str(char* s);
char* y_tag_str(char* s);
static inline char* y_special_str(const char* s) { return u_dup(s); }

Node* y_prop_create_anchor(char* s);
Node* y_prop_create_tag(char* s);
Node* y_prop_merge(Node* n1, Node* n2);

// Validation functions
int y_validate_block_scalar_modifier(const char* text);
int y_validate_escape_sequence(const char* text);
int y_is_doc_marker(const char* text);

#endif
