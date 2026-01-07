#include "y_util.h"

int y_indent_stack[100] = {0}, y_indent_level = 0, y_flow_level = 0;
int y_token_queue[1024], y_q_head = 0, y_q_tail = 0;
int y_cur_col = 0;
int next_tok = -1;

void y_enqueue(int t) { if (y_q_tail < 1024) y_token_queue[y_q_tail++] = t; }
int y_dequeue() { return (y_q_head < y_q_tail) ? y_token_queue[y_q_head++] : 0; }

int y_process_indent(int indent) {
    if (y_flow_level > 0) return 0;
    if (indent > y_indent_stack[y_indent_level]) {
        y_indent_stack[++y_indent_level] = indent;
        return Y_INDENT;
    }
    int d = 0;
    while (indent < y_indent_stack[y_indent_level] && y_indent_level > 0) {
        y_indent_level--; y_enqueue(Y_DEDENT); d = 1;
    }
    return d ? y_dequeue() : 0;
}

int y_calc_indent(const char *text, int len) {
    int indent = 0;
    for (int i = 0; i < len; i++) indent += (text[i] == '\t') ? 8 - (indent % 8) : 1;
    return indent;
}

int y_handle_eof() {
    while (y_indent_level > 0) {
        y_indent_level--;
        y_enqueue(Y_DEDENT);
    }
    return y_dequeue();
}



extern Y_STYPE y_lval;

int y_directive(const char* text) {
    y_lval.str = strdup(text);
    return Y_DIRECTIVE;
}

int y_doc_start() {
    while(y_indent_level > 0) { y_indent_level--; y_enqueue(Y_DEDENT); }
    return Y_DOC_START;
}

int y_doc_end() {
    while(y_indent_level > 0) { y_indent_level--; y_enqueue(Y_DEDENT); }
    return Y_DOC_END;
}

int y_seq_entry(int len) {
    int t = y_process_indent(y_cur_col - len);
    fprintf(stderr, "LEX: SEQ %d\n", t ? t : Y_SEQ_ENTRY);
    if (t) { next_tok = Y_SEQ_ENTRY; return t; }
    return Y_SEQ_ENTRY;
}

int y_map_key(int len) {
    int t = y_process_indent(y_cur_col - len);
    if (t) { next_tok = Y_MAP_KEY; return t; }
    return Y_MAP_KEY;
}

int y_flow_start(int tok) {
    y_flow_level++;
    return tok;
}

int y_flow_end(int tok) {
    if (y_flow_level > 0) y_flow_level--;
    return tok;
}

int y_anchor(const char* text) { y_lval.str = strdup(text+1); return Y_ANCHOR; }
int y_alias(const char* text) { y_lval.str = strdup(text+1); return Y_ALIAS; }
int y_tag(const char* text) { y_lval.str = strdup(text+1); return Y_TAG; }

int y_dquote(const char* text, int len) { y_lval.str = strndup(text+1, len-2); return Y_DQUOTE_STRING; }
int y_squote(const char* text, int len) { y_lval.str = strndup(text+1, len-2); return Y_SQUOTE_STRING; }

int y_plain(const char* text) {
    fprintf(stderr, "LEX: PLAIN %s\n", text);
    y_lval.str = strdup(text); 
    return Y_PLAIN_SCALAR;
}

int y_literal(const char* text) { y_lval.str = strdup(text); return Y_LITERAL; }
int y_folded(const char* text) { y_lval.str = strdup(text); return Y_FOLDED; }

int y_lex() {
    int ret;
    if (next_tok != -1) { ret = next_tok; next_tok = -1; }
    else { ret = y_dequeue(); if (ret == 0) ret = real_y_lex(); }
    return ret;
}

int y_bol_indent(const char* text, int len) {
    return y_process_indent(y_calc_indent(text, len));
}

int y_bol_node() {
    return y_process_indent(0);
}

void y_reset_col() {
    y_cur_col = 0;
}

// Parser helpers
char* y_directive_create(char* s) {
    char *res = malloc(strlen(s)+6);
    sprintf(res, "%s\n---\n", s);
    free(s);
    return res;
}

char* y_directive_append(char* s1, char* s2) {
    char *res = malloc(strlen(s1)+strlen(s2)+2);
    sprintf(res, "%s%s\n", s1, s2);
    free(s1); free(s2);
    return res;
}

char* y_anchor_str(char* s) {
    char *res = malloc(strlen(s)+2);
    sprintf(res, "&%s", s);
    free(s);
    return res;
}

char* y_alias_str(char* s) {
    char *res = malloc(strlen(s)+2);
    sprintf(res, "*%s", s);
    free(s);
    return res;
}

char* y_tag_str(char* s) {
    char *res = malloc(strlen(s)+2);
    sprintf(res, "!%s", s);
    free(s);
    return res;
}

char* y_special_str(const char* s) {
    return strdup(s);
}

Node* y_prop_create_anchor(char* s) {
    Node* n = nnew(0);
    n->anchor = s;
    return n;
}

Node* y_prop_create_tag(char* s) {
    Node* n = nnew(0);
    n->tag = s;
    return n;
}

Node* y_prop_merge(Node* n1, Node* n2) {
    if(n2->anchor) n1->anchor = n2->anchor;
    if(n2->tag) n1->tag = n2->tag;
    free(n2);
    return n1;
}
