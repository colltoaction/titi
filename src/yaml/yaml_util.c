#include "yaml_util.h"

int y_indent_stack[100] = {0}, y_indent_level = 0, y_flow_level = 0;
int y_token_queue[1024], y_q_head = 0, y_q_tail = 0;
int y_cur_col = 0;
int next_tok = -1;
int y_expect_indent = 0;
int y_last_was_complex = 0;

void y_enqueue(int t) { if (y_q_tail < 1024) y_token_queue[y_q_tail++] = t; }
int y_dequeue() { return (y_q_head < y_q_tail) ? y_token_queue[y_q_head++] : 0; }

int y_process_indent(int indent) {
    if (y_flow_level > 0) return Y_IGNORE;
    if (indent > y_indent_stack[y_indent_level]) {
        y_indent_stack[++y_indent_level] = indent;
        return Y_INDENT;
    }
    int d = 0;
    while (indent < y_indent_stack[y_indent_level] && y_indent_level > 0) {
        y_indent_level--; y_enqueue(Y_DEDENT); d = 1;
    }
    return d ? y_dequeue() : Y_IGNORE;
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
    y_lval.str = u_dup(text);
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

int y_plain(const char* text) {
    y_lval.str = u_dup(text); 
    return Y_PLAIN_SCALAR;
}


int y_lex() {
    int ret;
    while (1) {
        if (next_tok != -1) { ret = next_tok; next_tok = -1; return ret; }
        ret = y_dequeue();
        if (ret != 0) return ret;
        ret = real_y_lex(); // This might return Y_IGNORE
        if (ret != Y_IGNORE) return ret;
    }
}



int y_reset_col() {
    y_cur_col = 0;
    return Y_IGNORE;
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

Node* y_stream_init() {
    root = nnew(N_STREAM);
    return root;
}

Node* y_stream_append(Node* stream, Node* doc) {
    if (doc) stream->children = nappend(stream->children, doc);
    return stream;
}

void y_stream_mark_explicit_end(Node* stream) {
    if (!stream || !stream->children) return;
    int i = 0;
    while(stream->children[i]) i++;
    if (i > 0 && stream->children[i-1]->type == N_DOC) {
        stream->children[i-1]->footer = strdup("...");
    }
}

Node* y_stream_handle_end(Node* stream) {
    y_stream_mark_explicit_end(stream);
    return stream;
}

Node* y_stream_handle_end_append(Node* stream, Node* doc) {
    y_stream_mark_explicit_end(stream);
    return y_stream_append(stream, doc);
}

Node* y_doc_create(Node* n, const char* meta) {
    return ndoc(n, meta ? u_dup(meta) : NULL);
}

Node* y_doc_create_empty(const char* meta) {
    return ndoc(nnull(), meta ? u_dup(meta) : NULL);
}

Node* y_marked_doc_create(Node* n, const char* meta) {
    return ndoc(n, meta ? u_dup(meta) : u_dup("---\n"));
}

Node* y_marked_doc_empty(const char* meta) {
    return ndoc(nnull(), meta ? u_dup(meta) : u_dup("---\n"));
}



Node* y_node_apply(Node* n, Node* props) {
    return napply(n, props);
}

Node* y_node_apply_empty(Node* props) {
    return napply(NULL, props);
}

Node* y_map_create(NodeList items, char flow) {
    return nmap(items, flow);
}

Node* y_seq_create(NodeList items, char flow) {
    return nseq(items, flow);
}

Node* y_scalar_create(char* val, char type) {
    return nscalar(val, type);
}

// Chomping: - (strip), + (keep), default (clip)
char* y_chomp(char* s, char* mod) {
    if (!s) return NULL;
    int len = strlen(s);
    if (len == 0) return s;
    
    char mode = 'c'; // clip
    if (strstr(mod, "-")) mode = 's'; // strip
    else if (strstr(mod, "+")) mode = 'k'; // keep
    
    if (mode == 'k') return s;
    
    if (mode == 's') {
        while (len > 0 && s[len-1] == '\n') {
            s[--len] = '\0';
        }
        return s;
    }
    
    // clip: keep at most one trailing newline
    if (len > 0 && s[len-1] == '\n') {
        while (len > 1 && s[len-2] == '\n') {
             s[--len] = '\0';
        }
    }
    return s;
}

Node* y_scalar_create_chomped(char* val, char* mod, char type) {
    return nscalar(y_chomp(val, mod), type);
}

Node* y_alias_create(char* val) {
    return nalias(val);
}

NodeList y_item_append(NodeList list, Node* item) {
    return nappend(list, item);
}

NodeList y_map_entry(Node* key, Node* val) {
    return nappend(nappend(NULL, key), val);
}

NodeList y_map_entry_empty(Node* key) {
    return nappend(nappend(NULL, key), nnull());
}

NodeList y_seq_entry_create(Node* item) {
    return nappend(NULL, item);
}

NodeList y_list_concat(NodeList l1, NodeList l2) {
    return nconcat(l1, l2);
}

char* y_scalar_join(char* s1, char* s2) {
    return jscalar(s1, s2);
}

char* y_nl_scalar(char* s1, char* s2) {
    return nlscalar(s1, s2);
}

// Added Helpers
Node* y_stream_start_with(Node* doc) {
    Node* stream = y_stream_init();
    return y_stream_append(stream, doc);
}

Node* y_doc_from_map(NodeList list) {
    return y_doc_create(y_map_create(list, 0), NULL);
}

Node* y_doc_from_seq(NodeList list) {
    return y_doc_create(y_seq_create(list, 0), NULL);
}

Node* y_marked_doc_from_map(NodeList list, char* meta) {
    return y_marked_doc_create(y_map_create(list, 0), meta);
}

Node* y_marked_doc_from_seq(NodeList list, char* meta) {
    return y_marked_doc_create(y_seq_create(list, 0), meta);
}

// Validation: block scalar modifiers
// Valid: | |+ |- |1 |2 |1+ |2- etc
// Invalid: |0 (explicit 0 indent)
int y_validate_block_scalar_modifier(const char* text) {
    const char* p = text + 1;
    while (*p && (*p == ' ' || *p == '\t')) p++; // Internal spaces aren't allowed but regex finds trailing
    
    // The spec 1.2 says:
    // b-scalar-indicator ::= “|” | “>”
    // c-b-block-header(n) ::= ( ( c-indentation-indicator(n) c-chomping-indicator )
    //                         | ( c-chomping-indicator c-indentation-indicator(n) ) )
    //                         s-b-comment
    // c-indentation-indicator(n) ::= ns-dec-digit
    // ns-dec-digit ::= [#x31-#x39] (1-9)
    
    // Search for any digit in the modifier
    while (*p) {
        if (*p >= '0' && *p <= '9') {
            if (*p == '0') return 0; // Explicit 0 is always invalid
            return 1;
        }
        if (*p == '#') return 0; // Comment must have space before it (spec violation test X4QW)
        p++;
    }
    return 1;
}

int y_token_error(const char* msg) {
    fprintf(stderr, "YAML Lexer Error: %s\n", msg);
    return Y_TOKEN_ERROR;
}

int y_literal(const char* text) {
    if (!y_validate_block_scalar_modifier(text)) {
        return y_token_error("Invalid block scalar modifier");
    }
    y_lval.str = u_dup(text);
    return Y_LITERAL;
}

int y_folded(const char* text) {
    if (!y_validate_block_scalar_modifier(text)) {
        return y_token_error("Invalid block scalar modifier");
    }
    y_lval.str = u_dup(text);
    return Y_FOLDED;
}

int y_dquote(const char* text, int len) {
    char *content = u_unquote(text, len);
    if (!y_validate_escape_sequence(content)) {
        free(content);
        return y_token_error("Invalid escape sequence in double-quoted string");
    }
    y_lval.str = content;
    return Y_DQUOTE_STRING;
}

int y_squote(const char* text, int len) {
    y_lval.str = u_unquote(text, len);
    return Y_SQUOTE_STRING;
}

int y_anchor(const char* text) {
    y_lval.str = u_trim(text, strlen(text), 1, 0);
    return Y_ANCHOR;
}

int y_alias(const char* text) {
    y_lval.str = u_trim(text, strlen(text), 1, 0);
    return Y_ALIAS;
}

int y_tag(const char* text) {
    y_lval.str = u_trim(text, strlen(text), 1, 0);
    return Y_TAG;
}

int y_bol_indent(const char* text, int len) {
    return y_process_indent(y_calc_indent(text, len));
}

int y_bol_node() {
    return y_process_indent(0);
}

int y_validate_escape_sequence(const char* text) {
    // text is the content inside double quotes (without the quotes)
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] == '\\' && text[i+1] != '\0') {
            char next = text[i+1];
            // Valid single-char escapes
            if (next == '\\' || next == '/' || next == 'b' || next == 'f' ||
                next == 'n' || next == 'r' || next == 't' || next == '"' ||
                next == ' ' || next == '\n' || next == '\r') {
                i += 2;
                continue;
            }
            // Valid hex/unicode escapes
            if (next == 'x' || next == 'u' || next == 'U') {
                i += 2;
                continue; // simplified - could validate hex digits
            }
            // Invalid escape
            return 0;
        }
        i++;
    }
    return 1;
}
int y_is_doc_marker(const char* text) {
    if (strncmp(text, "---", 3) == 0 && (text[3] == '\0' || strchr(" \t\n\r,[]{}", text[3]))) return 1;
    if (strncmp(text, "...", 3) == 0 && (text[3] == '\0' || strchr(" \t\n\r,[]{}", text[3]))) return 1;
    return 0;
}
