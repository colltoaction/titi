#include "node.h"
#include "node_ops.h"
#include "node_print.h"

Node *root = NULL;

typedef struct {
    int cap;
    int len;
} list_header;

#define LIST_HEADER(l) ((list_header *)(l) - 1)

Node *nnew(int type) {
    Node *n = (Node *)calloc(1, sizeof(Node));
    n->type = type;
    return n;
}

Node *nscalar(char *s, int style) {
    Node *n = nnew(N_SCALAR);
    n->scalar = s ? strdup(s) : NULL;
    n->style = style;
    return n;
}

Node *nnull() { 
    Node *n = nnew(N_NULL);
    n->scalar = strdup("null");
    return n;
}

Node *nalias(char *s) {
    Node *n = nnew(N_ALIAS);
    n->scalar = s ? strdup(s) : NULL;
    return n;
}

Node *ndoc(Node *n, char *h) {
    Node *d = nnew(N_DOC);
    d->header = h;
    d->children = nappend(NULL, n);
    return d;
}

Node **nappend(Node **list, Node *n) {
    list_header *h;
    if (!list) {
        h = (list_header *)malloc(sizeof(list_header) + 8 * sizeof(Node *));
        h->cap = 8;
        h->len = 0;
        list = (Node **)(h + 1);
    } else {
        h = LIST_HEADER(list);
        if (h->len + 1 >= h->cap) {
            h->cap *= 2;
            h = (list_header *)realloc(h, sizeof(list_header) + h->cap * sizeof(Node *));
            list = (Node **)(h + 1);
        }
    }
    list[h->len++] = n;
    list[h->len] = NULL;
    return list;
}

Node **nconcat(Node **l1, Node **l2) {
    if (!l1) return l2;
    if (!l2) return l1;
    list_header *h1 = LIST_HEADER(l1);
    list_header *h2 = LIST_HEADER(l2);
    int total = h1->len + h2->len;
    if (total >= h1->cap) {
        h1->cap = total + 1;
        h1 = (list_header *)realloc(h1, sizeof(list_header) + h1->cap * sizeof(Node *));
        l1 = (Node **)(h1 + 1);
    }
    memcpy(l1 + h1->len, l2, h2->len * sizeof(Node *));
    h1->len = total;
    l1[h1->len] = NULL;
    free(h2);
    return l1;
}

Node *nseq(Node **list, int style) {
    Node *n = nnew(N_SEQ);
    n->children = list;
    n->style = style;
    return n;
}

Node *nmap(Node **list, int style) {
    Node *n = nnew(N_MAP);
    n->children = list;
    n->style = style;
    return n;
}

Node *napply(Node *n, Node *props) {
    if (!n) n = nnull();
    if (props) {
        if (props->anchor) n->anchor = props->anchor;
        if (props->tag) n->tag = props->tag;
        free(props);
    }
    return n;
}

char *jscalar(char *s1, char *s2) {
    if (!s1) return s2;
    if (!s2) return s1;
    char *s = (char *)malloc(strlen(s1) + strlen(s2) + 2);
    sprintf(s, "%s %s", s1, s2);
    free(s1); free(s2);
    return s;
}

char *nlscalar(char *s1, char *s2) {
    if (!s1) return s2;
    if (!s2) return s1;
    char *s = (char *)malloc(strlen(s1) + strlen(s2) + 2);
    sprintf(s, "%s\n%s", s1, s2);
    free(s1); free(s2);
    return s;
}

void p_scalar(char *s) {
    if (!s) { printf("null"); return; }
    int quote = 0;
    if (strpbrk(s, ":#[]{}&*!|>-") || strchr(s, ' ')) quote = 1;
    if (quote) putchar('"');
    for (char *c = s; *c; c++) {
        if (*c == '"') printf("\\\""); else if (*c == '\\') printf("\\\\"); else putchar(*c);
    }
    if (quote) putchar('"');
}

void nyaml(Node *n, int indent, int is_seq) {
    if (!n) return;
    if (n->type == N_STREAM) {
        if (n->children) {
            for (int i = 0; n->children[i]; i++) {
                nyaml(n->children[i], 0, 0);
            }
        }
        return;
    }
    if (n->type == N_DOC) {
        if (n->header) printf("%s", n->header);
        else printf("---\n");
        if (n->children && n->children[0]) nyaml(n->children[0], 0, 0);
        return;
    }

    if (n->anchor) printf("&%s ", n->anchor);
    if (n->tag) printf("!%s ", n->tag);

    switch (n->type) {
        case N_STREAM:
        case N_DOC:
            // Already handled above
            break;
        case N_SCALAR: p_scalar(n->scalar); if (!is_seq) putchar('\n'); break;
        case N_NULL: printf("null"); if (!is_seq) putchar('\n'); break;
        case N_ALIAS: printf("*%s", n->scalar); if (!is_seq) putchar('\n'); break;
        case N_SEQ:
            if (is_seq) putchar('\n');
            if (n->children) {
                for (int i = 0; n->children[i]; i++) {
                    for (int j=0; j<indent*2; j++) putchar(' ');
                    printf("- ");
                    nyaml(n->children[i], indent + 1, 1);
                    putchar('\n');
                }
            } else printf("[]\n");
            break;
        case N_MAP:
            if (is_seq) putchar('\n');
            if (n->children) {
                for (int i = 0; n->children[i]; i += 2) {
                    for (int j=0; j<indent*2; j++) putchar(' ');
                    nyaml(n->children[i], indent, 1);
                    printf(": ");
                    nyaml(n->children[i+1], indent + 1, 1);
                    putchar('\n');
                }
            } else printf("{}\n");
            break;
    }
}

void nast(Node *n, int d) {
    if (!n) return;
    for (int i=0; i<d*2; i++) putchar(' ');
    switch(n->type) {
        case N_SCALAR: printf("SCALAR: %s\n", n->scalar ? n->scalar : "null"); break;
        case N_SEQ: printf("SEQUENCE\n"); break;
        case N_MAP: printf("MAPPING\n"); break;
        case N_ALIAS: printf("ALIAS: %s\n", n->scalar); break;
        case N_STREAM: printf("STREAM\n"); break;
        case N_NULL: printf("SCALAR: null\n"); break;
        case N_DOC: printf("DOCUMENT\n"); break;
    }
    if (n->tag || n->anchor) {
        for (int i=0; i<(d+1)*2; i++) putchar(' ');
        if (n->tag) printf("TAG: %s\n", n->tag);
        if (n->anchor) printf("ANCHOR: %s\n", n->anchor);
    }
    if (n->children) {
        for (int i=0; n->children[i]; i++) {
            nast(n->children[i], d+1);
        }
    }
}

void pevent_scalar(char *s, int style) {
    if (!s) { printf(":null"); return; }
    char style_char = style ? style : ':';
    printf("%c", style_char);
    for (char *c = s; *c; c++) {
        if (*c == '\\') printf("\\\\");
        else if (*c == '\n') printf("\\n");
        else if (*c == '\r') printf("\\r");
        else if (*c == '\t') printf("\\t");
        else if (*c == '\b') printf("\\b");
        else if (*c < 32) printf("\\x%02x", (unsigned char)*c);
        else putchar(*c);
    }
}

void nevents(Node *n) {
    if (!n) return;
    switch(n->type) {
        case N_STREAM: 
            printf("+STR\n"); 
            if (n->children) for (int i=0; n->children[i]; i++) nevents(n->children[i]); 
            printf("-STR\n"); 
            break;
        case N_DOC:
            printf("+DOC");
            if (n->header && strstr(n->header, "---")) printf(" ---");
            printf("\n");
            if (n->children && n->children[0]) nevents(n->children[0]);
            printf("-DOC");
            if (n->footer) printf(" ...");
            printf("\n");
            break;
        case N_SEQ:
            printf("+SEQ");
            if (n->anchor) printf(" &%s", n->anchor);
            if (n->tag) printf(" <%s>", n->tag);
            if (n->style == '[') printf(" []");
            printf("\n");
            if (n->children) for (int i=0; n->children[i]; i++) nevents(n->children[i]);
            printf("-SEQ\n");
            break;
        case N_MAP:
            printf("+MAP");
            if (n->anchor) printf(" &%s", n->anchor);
            if (n->tag) printf(" <%s>", n->tag);
            if (n->style == '{') printf(" {}");
            printf("\n");
            if (n->children) {
                for (int i = 0; n->children[i]; i += 2) {
                    nevents(n->children[i]);
                    nevents(n->children[i+1]);
                }
            }
            printf("-MAP\n");
            break;
        case N_SCALAR:
            printf("=VAL");
            if (n->anchor) printf(" &%s", n->anchor);
            if (n->tag) printf(" <%s>", n->tag);
            printf(" ");
            pevent_scalar(n->scalar, n->style);
            printf("\n");
            break;
        case N_NULL:
             printf("=VAL");
             if (n->anchor) printf(" &%s", n->anchor);
             if (n->tag) printf(" <%s>", n->tag);
             printf(" :null\n");
             break;
        case N_ALIAS:
            printf("*%s\n", n->scalar);
            break;
    }
}


// LISP-inspired core
Node *ncons(Node *car, Node *cdr) {
    Node **list = NULL;
    list = nappend(list, car);
    if (cdr && cdr->type == N_SEQ && cdr->children) {
        for (int i = 0; cdr->children[i]; i++) {
            list = nappend(list, cdr->children[i]);
        }
    } else if (cdr) {
        list = nappend(list, cdr);
    }
    return nseq(list, 0);
}

Node *ncar(Node *n) {
    if (n && n->type == N_SEQ && n->children && n->children[0]) return n->children[0];
    return nnull();
}

Node *ncdr(Node *n) {
    if (n && n->type == N_SEQ && n->children && n->children[0]) {
        Node **list = NULL;
        for (int i = 1; n->children[i]; i++) {
            list = nappend(list, n->children[i]);
        }
        return nseq(list, 0);
    }
    return nseq(NULL, 0);
}
