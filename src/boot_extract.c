#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void print_content(const char *content) {
    printf("%s", content);
}

void print_file(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "Error: Could not open referenced file %s\n", path);
        return;
    }
    char buf[4096];
    while (fgets(buf, sizeof(buf), f)) {
        printf("%s", buf);
    }
    fclose(f);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <yaml_file> <key>\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "r");
    if (!f) return 1;
    char line[4096];
    char key_match[256];
    sprintf(key_match, "%s:", argv[2]);
    int printing = 0;
    while (fgets(line, sizeof(line), f)) {
        char *p = line;
        while (isspace(*p)) p++;
        
        if (printing) {
            // Check if we are still indented
            if (line[0] != ' ' && line[0] != '\t' && line[0] != '\n' && line[0] != '\r' && line[0] != '#') {
                printing = 0;
            } else {
                // Strip 2 spaces of indent
                char *out = line;
                if (strncmp(out, "  ", 2) == 0) out += 2;
                else if (out[0] == ' ') out += 1;
                printf("%s", out);
                continue;
            }
        }
        
        if (strncmp(p, key_match, strlen(key_match)) == 0) {
            char *val = p + strlen(key_match);
            while (isspace(*val)) val++;
            
            if (strncmp(val, "!include ", 9) == 0) {
                char *path = val + 9;
                char *end = path;
                while (*end && !isspace(*end)) end++;
                *end = 0;
                print_file(path);
            } else if (*val == '|' || *val == '>') {
                printing = 1;
            }
        }
    }
    fclose(f);
    return 0;
}
