#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include "titi.h"
#define BUF_SIZE 65536
char buffer[BUF_SIZE];

typedef struct {
    int in_block;
    char *block_key;
    char *block_val;
    int block_indent;
    Node *stream;
    Node *current_doc;
    int saw_directive;
} ParserState;

void init_state(ParserState *s) {
    memset(s, 0, sizeof(ParserState));
    s->block_indent = -1;
    s->stream = nnew(N_STREAM);
}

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

void process_line(char *line, ParserState *s) {
    int indent = 0; char *p = line; while (*p == ' ') { indent++; p++; }
    char *content = trim(line);
    if (s->in_block) {
        if (strlen(content) == 0) { } else {
            if (s->block_indent == -1) s->block_indent = indent;
            if (indent < s->block_indent) {
                Node *k = nscalar(strdup(s->block_key)); Node *v = nscalar(strdup(s->block_val ? s->block_val : "")); k->next = v;
                if (!s->current_doc->children) s->current_doc->children = k; else nappend(s->current_doc->children, k);
                s->in_block = 0; s->block_key = NULL; s->block_val = NULL; s->block_indent = -1;
            } else {
                char *text = line + s->block_indent; size_t new_len = (s->block_val ? strlen(s->block_val) : 0) + strlen(text) + 2;
                char *new_val = malloc(new_len);
                if (s->block_val) { sprintf(new_val, "%s\n%s", s->block_val, text); free(s->block_val); } else strcpy(new_val, text);
                s->block_val = new_val; return;
            }
        }
    }
    if (strlen(content) == 0 || content[0] == '#') return;
    if (content[0] == '!') { int r = system(content + 1); (void)r; return; }
    if (strncmp(content, "%YAML", 5) == 0) { s->saw_directive = 1; return; }
    if (strncmp(content, "---", 3) == 0) {
        if (s->current_doc) { if (!s->stream->children) s->stream->children = s->current_doc; else nappend(s->stream->children, s->current_doc); }
        char *tag = NULL; char *rest = trim(content + 3); if (rest[0] == '!') tag = strdup(rest + 1);
        s->current_doc = nnew(N_DOC); s->current_doc->header = strdup(content);
        Node *map = nmap(NULL); if (tag) map->tag = tag; s->current_doc->children = map;
        return;
    }
    if (!s->current_doc) { s->current_doc = nnew(N_DOC); s->current_doc->children = nmap(NULL); }
    if (content[0] == '{' && content[strlen(content)-1] == '}') { s->current_doc->children = parse_flow_map(content); return; }
    if (content[0] == '[' && content[strlen(content)-1] == ']') { s->current_doc->children = parse_flow_seq(content); return; }
    char *pp = strchr(content, ':');
    if (pp) {
        *pp = 0; char *key_str = trim(content); char *val_str = trim(pp+1); key_str = unquote(key_str);
        if (strcmp(val_str, "|") == 0) { s->in_block = 1; s->block_key = strdup(key_str); s->block_val = NULL; s->block_indent = -1; return; }
        Node *val_node = NULL;
        if (val_str[0] == '[' && val_str[strlen(val_str)-1] == ']') val_node = parse_flow_seq(val_str);
        else if (val_str[0] == '{' && val_str[strlen(val_str)-1] == '}') val_node = parse_flow_map(val_str);
        else { val_str = unquote(val_str); val_node = nscalar(strdup(val_str)); }
        Node *key_node = nscalar(strdup(key_str)); key_node->next = val_node;
        if (s->current_doc->children) { if (!s->current_doc->children->children) s->current_doc->children->children = key_node; else nappend(s->current_doc->children->children, key_node); }
    }
}

void finalize_stream(ParserState *s) {
    if (s->in_block && s->block_key) {
        Node *k = nscalar(strdup(s->block_key)); Node *v = nscalar(strdup(s->block_val ? s->block_val : "")); k->next = v;
        if (s->current_doc->children) { if (!s->current_doc->children->children) s->current_doc->children->children = k; else nappend(s->current_doc->children->children, k); }
    }
    if (s->current_doc) { if (!s->stream->children) s->stream->children = s->current_doc; else nappend(s->stream->children, s->current_doc); }
    if (s->saw_directive) printf("%%YAML 1.2.2\n");
}

int run_parser(int boot_flag, char *filename) {
    ParserState s; init_state(&s);
    FILE *in = stdin; 
    
    if (boot_flag) { in = fopen("prompt", "r"); if (!in) return 1; }
    else if (filename) { in = fopen(filename, "r"); if (!in) { fprintf(stderr, "Error opening input\n"); return 1; } }

    if (in == stdin && isatty(0)) {
        printf("# Titi Bootstrap REPL (? for help, !cmd for shell, Ctrl+D to exit)\n");
        while(fgets(buffer, BUF_SIZE, stdin)) {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = 0;
            process_line(buffer, &s);
        }
    } else {
        size_t len = fread(buffer, 1, BUF_SIZE - 1, in); buffer[len] = 0; if (in != stdin) fclose(in);
        char *line = strtok(buffer, "\n");
        while (line) {
            process_line(line, &s);
            line = strtok(NULL, "\n");
        }
    }
    finalize_stream(&s);
    nyaml(s.stream, 0, 0); 
    return 0;
}

int run_client(char *host, int port) {
    int sock; struct sockaddr_in serv_addr; struct hostent *server;
    sock = socket(AF_INET, SOCK_STREAM, 0); if (sock < 0) exit(1);
    server = gethostbyname(host); if (!server) exit(1);
    bzero((char *) &serv_addr, sizeof(serv_addr)); serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    serv_addr.sin_port = htons(port);
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) exit(1);
    fd_set fds;
    while(1) {
        FD_ZERO(&fds); FD_SET(0, &fds); FD_SET(sock, &fds);
        if (select(sock+1, &fds, NULL, NULL, NULL) < 0) break;
        if (FD_ISSET(0, &fds)) { int n = read(0, buffer, BUF_SIZE); if (n <= 0) break; write(sock, buffer, n); }
        if (FD_ISSET(sock, &fds)) { int n = read(sock, buffer, BUF_SIZE); if (n <= 0) break; write(1, buffer, n); }
    }
    close(sock); return 0;
}

int run_server() {
    int server_fd, new_socket; struct sockaddr_in address; int opt = 1; int addrlen = sizeof(address);
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) exit(1);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    address.sin_family = AF_INET; address.sin_addr.s_addr = INADDR_ANY; address.sin_port = htons(8080);
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) exit(1);
    if (listen(server_fd, 3) < 0) exit(1);
    fcntl(server_fd, F_SETFL, O_NONBLOCK);
    printf("# titi socket io mode on 8080\n");
    while(1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket >= 0) {
                if (fork() == 0) {
                close(server_fd); dup2(new_socket, 0); dup2(new_socket, 1);
                run_parser(0, NULL); exit(0);
                } else { close(new_socket); continue; }
        } else { usleep(100000); continue; }
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc > 1) {
        if (strcmp(argv[1], "--socket") == 0) return run_server();
        if (strcmp(argv[1], "--connect") == 0 && argc > 3) return run_client(argv[2], atoi(argv[3]));
    }
    int boot = 0; char *filename = NULL;
    if (argc > 1) {
        if (strcmp(argv[1], "--boot") == 0 || strcmp(argv[1], "--idempotent") == 0) boot = 1;
        else filename = argv[1];
    }
    return run_parser(boot, filename);
}
