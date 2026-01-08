#include "verilog_util.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Parser Hooks */
extern int verilog_parse(void);
extern void verilog_restart(FILE *f);
extern FILE *verilog_in;

module_node_t *verilog_root = NULL;

int verilog_parse_file(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Error: Cannot open Verilog file '%s'\n", filename);
        return -1;
    }
    
    verilog_in = f;
    // verilog_restart(f); // Will define this if needed, similar to PCF issue
    int res = verilog_parse();
    fclose(f);
    
    if (res != 0) {
        fprintf(stderr, "Error: Verilog parsing failed for '%s'\n", filename);
        return -1;
    }
    return 0;
}

/* --- AST Constructors --- */

module_node_t *vl_create_module(char *name) {
    module_node_t *n = calloc(1, sizeof(module_node_t));
    n->base.type = NODE_MODULE;
    n->name = name; // takes ownership
    return n;
}

decl_node_t *vl_create_decl(char *type, char *name, int msb, int lsb) {
    decl_node_t *n = calloc(1, sizeof(decl_node_t));
    n->base.type = (strcmp(type, "wire") == 0) ? NODE_WIRE : NODE_PORT;
    n->direction = strdup(type);
    n->name = name;
    n->msb = msb;
    n->lsb = lsb;
    return n;
}

assign_node_t *vl_create_assign(char *target, node_t *expr) {
    assign_node_t *n = calloc(1, sizeof(assign_node_t));
    n->base.type = NODE_ASSIGN;
    n->target_name = target;
    n->value = expr;
    return n;
}

expr_node_t *vl_create_expr_binop(op_type_t op, node_t *left, node_t *right) {
    expr_node_t *n = calloc(1, sizeof(expr_node_t));
    n->base.type = NODE_EXPR;
    n->op = op;
    n->left = left;
    n->right = right;
    return n;
}

expr_node_t *vl_create_expr_ident(char *name) {
    expr_node_t *n = calloc(1, sizeof(expr_node_t));
    n->base.type = NODE_EXPR;
    n->is_ident = 1;
    n->name = name;
    return n;
}

expr_node_t *vl_create_expr_num(int val) {
    expr_node_t *n = calloc(1, sizeof(expr_node_t));
    n->base.type = NODE_EXPR;
    n->is_const = 1;
    n->value = val;
    return n;
}

void vl_add_port(module_node_t *mod, decl_node_t *port) {
    if (!mod->ports) {
        mod->ports = (node_t*)port;
    } else {
        node_t *curr = mod->ports;
        while (curr->next) curr = curr->next;
        curr->next = (node_t*)port;
    }
}

void vl_add_item(module_node_t *mod, node_t *item) {
    if (!mod->items) {
        mod->items = (node_t*)item;
    } else {
        node_t *curr = mod->items;
        while (curr->next) curr = curr->next;
        curr->next = item;
    }
}

/* --- Printer --- */

void vl_print_indent(int depth) {
    for (int i=0; i<depth; i++) printf("  ");
}

void vl_print_node(node_t *node, int depth) {
    if (!node) return;
    
    vl_print_indent(depth);
    
    switch (node->type) {
        case NODE_MODULE: {
            module_node_t *m = (module_node_t*)node;
            printf("MODULE %s\n", m->name);
            printf("  PORTS:\n");
            node_t *p = m->ports;
            while(p) { vl_print_node(p, depth+2); p = p->next; }
            printf("  ITEMS:\n");
            node_t *i = m->items;
            while(i) { vl_print_node(i, depth+2); i = i->next; }
            break;
        }
        case NODE_PORT:
        case NODE_WIRE: {
            decl_node_t *d = (decl_node_t*)node;
            printf("%s %s [%d:%d]\n", d->direction, d->name, d->msb, d->lsb);
            break;
        }
        case NODE_ASSIGN: {
            assign_node_t *a = (assign_node_t*)node;
            printf("ASSIGN %s = ...\n", a->target_name);
            // vl_print_node(a->value, depth+1); // Minimal print
            break;
        }
        default:
            printf("NODE type %d\n", node->type);
    }
}

void verilog_print_ast(void) {
    if (!verilog_root) {
        printf("Empty AST\n");
        return;
    }
    vl_print_node((node_t*)verilog_root, 0);
}

void verilog_free_ast(void) {
    // Basic stub - in real sys would recurse free
    if (verilog_root) {
        free(verilog_root->name);
        free(verilog_root);
        verilog_root = NULL;
    }
}
