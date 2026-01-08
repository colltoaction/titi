#ifndef VERILOG_UTIL_H
#define VERILOG_UTIL_H

#include <stdint.h>

/* AST Node Types */
typedef enum {
    NODE_MODULE,
    NODE_PORT,
    NODE_WIRE,
    NODE_ASSIGN,
    NODE_EXPR,
    NODE_CONST
} node_type_t;

/* Expression Operators */
typedef enum {
    OP_AND, OP_OR, OP_XOR, OP_NOT,
    OP_ADD, OP_SUB, OP_MUL, OP_DIV,
    OP_EQ,  OP_NEQ
} op_type_t;

/* Base Node */
typedef struct node {
    node_type_t type;
    struct node *next; /* Linked list for sequences */
} node_t;

/* Expression Node */
typedef struct expr_node {
    node_t base;
    op_type_t op;
    struct node *left;
    struct node *right;
    char *name;   /* For identifiers */
    int value;    /* For constants */
    int is_const;
    int is_ident;
    int range_start; /* For range expressions [x] or [x:y] */
    int range_end;
    int has_range;
} expr_node_t;

/* Port/Wire Node */
typedef struct decl_node {
    node_t base;
    char *name;
    char *direction; /* input, output, wire */
    int msb;
    int lsb;
} decl_node_t;

/* Assignment Node */
typedef struct assign_node {
    node_t base;
    char *target_name;
    int target_msb;
    int target_lsb;
    int has_range;
    node_t *value;
} assign_node_t;

/* Module Node */
typedef struct module_node {
    node_t base;
    char *name;
    node_t *ports;  /* List of decl_node */
    node_t *items;  /* List of decl/assign nodes */
} module_node_t;

/* Global Root */
extern module_node_t *verilog_root;

/* API */
int verilog_parse_file(const char *filename);
void verilog_print_ast(void);
void verilog_free_ast(void);

/* Node Constructors */
module_node_t *vl_create_module(char *name);
decl_node_t *vl_create_decl(char *type, char *name, int msb, int lsb);
assign_node_t *vl_create_assign(char *target, node_t *expr);
expr_node_t *vl_create_expr_binop(op_type_t op, node_t *left, node_t *right);
expr_node_t *vl_create_expr_ident(char *name);
expr_node_t *vl_create_expr_num(int val);

void vl_add_port(module_node_t *mod, decl_node_t *port);
void vl_add_item(module_node_t *mod, node_t *item);

#endif
