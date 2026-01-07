#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

char* prefixes[] = {
    "y_", "j_", "l_", "m_", "b_", "nappend", "nscalar", "nnull", "nmap", "nseq", 
    "nconcat", "ndoc", "nalias", "napply", "nnew", "y_item_append", "y_list_concat",
    "m_rule_create", "jscalar", "nlscalar", "u_dup", "u_trim", "u_unquote", "strdup",
    "return", "BEGIN", "NULL", "yyless"
};

void process_shared_action(char *line, char *p, int is_grammar, int first) {
    char *act = NULL;
    char *dollar = strchr(p, '$');
    if (dollar && isdigit(dollar[1]) && (dollar == p || !isalnum(dollar[-1]))) act = dollar;

    for (int i = 0; i < (int)(sizeof(prefixes)/sizeof(prefixes[0])); i++) {
        char *found = strstr(p, prefixes[i]);
        if (found && (found == p || !isalnum(found[-1]))) {
            if (act == NULL || found < act) act = found;
        }
    }

    if (act) {
        char *check = act;
        while (check > p && isspace(check[-1])) check--;
        if (check > p && (check[-1] == '{' || check[-1] == '|' || check[-1] == '(' || check[-1] == ',' || check[-1] == '?' || check[-1] == ':' || check[-1] == '=')) { 
            printf("%s", p); return; 
        }

        if (is_grammar) {
            char *prec = strstr(p, "%prec");
            if (prec) {
                char *pat_end = act < prec ? act : prec;
                printf("%.*s ", (int)(pat_end - p), p);
                char *prec_p = prec;
                char *prec_val = prec + 5;
                while (*prec_val && isspace(*prec_val)) prec_val++;
                char *prec_val_end = prec_val;
                while (*prec_val_end && !isspace(*prec_val_end)) prec_val_end++;
                printf(" %.*s ", (int)(prec_val_end - prec_p), prec_p);
                printf(" { $$ = ");
                char *actual_act = act;
                char *end = actual_act + strlen(actual_act);
                if (prec > actual_act) end = prec;
                while (end > actual_act && (isspace(end[-1]) || end[-1] == ';')) end--;
                printf("%.*s; }", (int)(end - actual_act), actual_act);
            } else {
                printf("%.*s { $$ = ", (int)(act - p), p);
                char *end = act + strlen(act);
                while (end > act && (isspace(end[-1]) || end[-1] == ';')) end--;
                printf("%.*s; }", (int)(end - act), act);
            }
        } else {
            // Lexer: wrap only if there is a space before act (separating pattern from action)
            char *s = act;
            while (s > p && (isspace(s[-1]))) s--;
            if (s > p) {
                // Heuristic: check if the action is a simple function call expression (implicit return)
                // We assume if it contains 'y_' it might return a token.
                // We wrap it as: { int ret = Y_IGNORE; <ACTION>; if (ret != Y_IGNORE) return ret; }
                // But we need to assign the result of the last expression to ret.
                // Since we can't parse C, we only do this if it looks like a single expression (no ';')
                // OR if the user provides us a way to identify it.
                // Re-reading user request: "implicit braces without return".
                // I will assume ALL actions in lexer should be wrapped this way.
                // But how to handle `BEGIN(INITIAL); y_func()`? `ret = ...` fails if not expression.
                // Strategy: 
                // 1. Wrap in braces always (implicit braces).
                // 2. If it contains `return`, leave as is.
                // 3. If not, append `if (val != Y_IGNORE) return val;` ?? No.
                
                // New Strategy:
                // Scan for last semicolon.
                // If found, split. `PRE; val = LAST;`
                // If not found, `val = ACT;`
                
                // We need to find the split point.
                char *last_semi = strrchr(act, ';');
                if (strstr(act, "return ")) {
                     printf("%.*s { %s }", (int)(s - p), p, act);
                } else {
                     printf("%.*s { int ret = Y_IGNORE; ", (int)(s - p), p);
                     if (last_semi) {
                         // Print up to last_semi + 1
                         printf("%.*s ", (int)(last_semi - act + 1), act);
                         // Assign rest ONLY if not empty
                         char *rest = last_semi + 1;
                         while (*rest && isspace(*rest)) rest++;
                         if (*rest) {
                             printf("ret = (%s); ", rest);
                         }
                     } else {
                         printf("ret = (%s); ", act);
                     }
                     printf("if (ret != Y_IGNORE) return ret; }");
                }
            } else {
                printf("%s", p);
            }
        }
    } else {
        printf("%s", p);
    }
}

void print_wrapped(char *line, const char *section) {
    char *newline = strchr(line, '\n');
    if (newline) *newline = '\0';
    char *p = line;
    while (*p && isspace(*p)) p++;
    if (!*p || *p == '%' || *p == '#' || strstr(p, "extern") || strstr(p, "static") || strstr(p, "typedef") || (strstr(p, "int") == p) || (strstr(p, "void") == p)) { 
        printf("%s\n", line); return; 
    }

    if (strcmp(section, "lexer") == 0) {
        process_shared_action(line, p, 0, 1);
        printf("\n");
        return;
    } else if (strcmp(section, "grammar") == 0) {
        char *copy = strdup(line);
        char *segment = copy;
        char *next;
        int first = 1;

        while (segment) {
            next = strstr(segment, " | ");
            if (!next) next = strstr(segment, "\t|");
            
            if (next) {
                *next = '\0';
                if (!first) printf(" | ");
                process_shared_action(segment, first ? segment : segment + (segment[0]=='|'?1:0), 1, first);
                segment = next + 2;
                first = 0;
            } else {
                if (!first) printf(" | ");
                process_shared_action(segment, first ? segment : segment + (segment[0]=='|'?1:0), 1, first);
                segment = NULL;
            }
        }
        printf("\n");
        free(copy);
        return;
    }
    printf("%s\n", line);
}

void print_file(const char *path, const char *section) {
    FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "Error: %s\n", path); return; }
    char line[4096];
    while (fgets(line, sizeof(line), f)) print_wrapped(line, section);
    fclose(f);
}

int main(int argc, char **argv) {
    if (argc < 3) return 1;
    char *yaml_path = argv[1];
    char *section_key = argv[2];
    FILE *f = fopen(yaml_path, "r");
    if (!f) return 1;
    char line[4096];
    char key_match[256];
    sprintf(key_match, "%s:", section_key);
    int printing = 0;
    while (fgets(line, sizeof(line), f)) {
        char *p = line;
        while (isspace(*p)) p++;
        if (printing) {
            if (line[0] != ' ' && line[0] != '\t' && line[0] != '\n' && line[0] != '\r' && line[0] != '#') {
                printing = 0;
            } else {
                char *out = line;
                if (strncmp(out, "  ", 2) == 0) out += 2;
                else if (out[0] == ' ') out += 1;
                print_wrapped(out, section_key);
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
                print_file(path, section_key);
            } else if (*val == '|' || *val == '>') {
                printing = 1;
            }
        }
    }
    fclose(f);
    return 0;
}
