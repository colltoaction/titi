#include "util.h"

char* u_dup(const char* s) {
    if (!s) return NULL;
    return strdup(s);
}

char* u_ndup(const char* s, size_t n) {
    if (!s) return NULL;
    return strndup(s, n);
}

char* u_unquote(const char* s, size_t n) {
    if (!s || n < 2) return NULL;
    return strndup(s + 1, n - 2);
}

char* u_trim(const char* s, size_t n, int left, int right) {
    if (!s || (int)n < left + right) return NULL;
    return strndup(s + left, n - left - right);
}

char* u_load_file(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *c = malloc(size + 1);
    if (!c) { fclose(f); return NULL; }
    size_t read_size = fread(c, 1, size, f);
    c[read_size] = '\0';
    fclose(f);
    return c;
}

int u_token_char(int t) {
    return t;
}
