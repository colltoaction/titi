#include "util.h"

char* u_dup(const char* s) {
    if (!s) return NULL;
    return strdup(s);
}

char* u_ndup(const char* s, size_t n) {
    if (!s) return NULL;
    return strndup(s, n);
}

// Helper to expand variables in string
static char* expand_vars(const char* s) {
    // Very basic expansion: replace $VAR with getenv(VAR)
    // We assume s is already unquoted, or we scan for $
    // This function allocates a new string
    // Implementation: scan, if $, parse VAR name, getenv, append.

    size_t cap = strlen(s) + 128;
    char *res = malloc(cap);
    size_t len = 0;
    res[0] = 0;

    const char *p = s;
    while (*p) {
        if (*p == '$') {
            p++;
            const char *start = p;
            while ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == '_') {
                p++;
            }
            if (p > start) {
                char varname[256];
                size_t vlen = p - start;
                if (vlen > 255) vlen = 255;
                strncpy(varname, start, vlen);
                varname[vlen] = 0;

                char *val = getenv(varname);
                if (val) {
                    size_t val_len = strlen(val);
                    while (len + val_len >= cap) {
                        cap *= 2;
                        res = realloc(res, cap);
                    }
                    strcpy(res + len, val);
                    len += val_len;
                }
            } else {
                // Just $
                if (len + 1 >= cap) { cap *= 2; res = realloc(res, cap); }
                res[len++] = '$';
                res[len] = 0;
            }
        } else {
            if (len + 1 >= cap) { cap *= 2; res = realloc(res, cap); }
            res[len++] = *p;
            res[len] = 0;
            p++;
        }
    }
    return res;
}

char* u_unquote(const char* s, size_t n) {
    if (!s || n < 2) return NULL;

    int double_quote = (s[0] == '"');
    char *inner = strndup(s + 1, n - 2);

    if (double_quote) {
        char *expanded = expand_vars(inner);
        free(inner);
        return expanded;
    }

    return inner;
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
