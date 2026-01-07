#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "titi.h"
#define BUF_SIZE 65536
char buffer[BUF_SIZE];
Node *current_doc = NULL;
char *trim(char *str) {
    char *end; while(isspace((unsigned char)*str)) str++; if(*str == 0) return str;
    end = str + strlen(str) - 1; while(end > str && isspace((unsigned char)*end)) end--; *(end+1) = 0; return str;
}
char *unquote(char *str) {
    if ((str[0] == '"' && str[strlen(str)-1] == '"') || (str[0] == '\'' && str[strlen(str)-1] == '\'')) {
        str[strlen(str)-1] = 0; return str + 1;
    } return str;
}
Node *parse_flow_seq(char *val) {
    if (val[0] == '[') val++; if (val[strlen(val)-1] == ']') val[strlen(val)-1] = 0;
    Node *seq = nseq(NULL); char *token = strtok(val, ",");
    while(token) {
        char *item = trim(token);
        if(strlen(item) > 0) { Node *s = nscalar(strdup(item)); if (!seq->children) seq->children = s; else nappend(seq->children, s); }
        token = strtok(NULL, ",");
    } return seq;
}
Node *parse_flow_map(char *val) {
    if (val[0] == '{') val++; if (val[strlen(val)-1] == '}') val[strlen(val)-1] = 0;
    Node *map = nmap(NULL); char *token = strtok(val, ",");
    while(token) {
        char *item = trim(token); char *p = strchr(item, ':');
        if (p) {
            *p = 0; char *k = trim(item); char *v = trim(p+1);
            Node *key = nscalar(strdup(k)); Node *val = nscalar(strdup(v)); key->next = val;
            if (!map->children) map->children = key; else nappend(map->children, key);
        } token = strtok(NULL, ",");
    } return map;
}
int main(int argc, char **argv) {
    int boot = 0; if (argc > 1 && (strcmp(argv[1], "--boot") == 0 || strcmp(argv[1], "--idempotent") == 0)) boot = 1;
    FILE *in = stdin; if (boot) { in = fopen("prompt", "r"); if (!in) return 1; }
    size_t len = fread(buffer, 1, BUF_SIZE - 1, in); buffer[len] = 0; if (in != stdin) fclose(in);
    char *line = strtok(buffer, "\n"); int in_block = 0; char *block_key = NULL; char *block_val = NULL; int block_indent = -1;
    Node *stream = nnew(N_STREAM); current_doc = NULL;
    int saw_directive = 0;
    while (line) {
        int indent = 0; char *p = line; while (*p == ' ') { indent++; p++; }
        char *content = trim(line);
        if (in_block) {
            if (strlen(content) == 0) { } else {
                if (block_indent == -1) block_indent = indent;
                if (indent < block_indent) {
                    Node *k = nscalar(strdup(block_key)); Node *v = nscalar(strdup(block_val ? block_val : "")); k->next = v;
                    if (!current_doc->children) current_doc->children = k; else nappend(current_doc->children, k);
                    in_block = 0; block_key = NULL; block_val = NULL; block_indent = -1;
                } else {
                    char *text = line + block_indent; size_t new_len = (block_val ? strlen(block_val) : 0) + strlen(text) + 2;
                    char *new_val = malloc(new_len);
                    if (block_val) { sprintf(new_val, "%s\n%s", block_val, text); free(block_val); } else strcpy(new_val, text);
                    block_val = new_val; line = strtok(NULL, "\n"); continue;
                }
            }
        }
        if (strlen(content) == 0 || content[0] == '#') { line = strtok(NULL, "\n"); continue; }
        if (strncmp(content, "%YAML", 5) == 0) { saw_directive = 1; line = strtok(NULL, "\n"); continue; }
        if (strncmp(content, "---", 3) == 0) {
            if (current_doc) { if (!stream->children) stream->children = current_doc; else nappend(stream->children, current_doc); }
            char *tag = NULL; char *rest = trim(content + 3); if (rest[0] == '!') tag = strdup(rest + 1);
            current_doc = nnew(N_DOC); current_doc->header = strdup(content);
            Node *map = nmap(NULL); if (tag) map->tag = tag; current_doc->children = map;
            line = strtok(NULL, "\n"); continue;
        }
        if (!current_doc) { current_doc = nnew(N_DOC); current_doc->children = nmap(NULL); }
        if (content[0] == '{' && content[strlen(content)-1] == '}') { current_doc->children = parse_flow_map(content); line = strtok(NULL, "\n"); continue; }
        if (content[0] == '[' && content[strlen(content)-1] == ']') { current_doc->children = parse_flow_seq(content); line = strtok(NULL, "\n"); continue; }
        char *pp = strchr(content, ':');
        if (pp) {
            *pp = 0; char *key_str = trim(content); char *val_str = trim(pp+1); key_str = unquote(key_str);
            if (strcmp(val_str, "|") == 0) { in_block = 1; block_key = strdup(key_str); block_val = NULL; block_indent = -1; line = strtok(NULL, "\n"); continue; }
            Node *val_node = NULL;
            if (val_str[0] == '[' && val_str[strlen(val_str)-1] == ']') val_node = parse_flow_seq(val_str);
            else if (val_str[0] == '{' && val_str[strlen(val_str)-1] == '}') val_node = parse_flow_map(val_str);
            else { val_str = unquote(val_str); val_node = nscalar(strdup(val_str)); }
            Node *key_node = nscalar(strdup(key_str)); key_node->next = val_node;
            if (current_doc->children) { if (!current_doc->children->children) current_doc->children->children = key_node; else nappend(current_doc->children->children, key_node); }
        }
        line = strtok(NULL, "\n");
    }
    if (in_block && block_key) {
        Node *k = nscalar(strdup(block_key)); Node *v = nscalar(strdup(block_val ? block_val : "")); k->next = v;
        if (current_doc->children) { if (!current_doc->children->children) current_doc->children->children = k; else nappend(current_doc->children->children, k); }
    }
    if (current_doc) { if (!stream->children) stream->children = current_doc; else nappend(stream->children, current_doc); }
    if (saw_directive || boot) printf("%%YAML 1.2.2\n");
    nyaml(stream, 0, 0); return 0;
}
