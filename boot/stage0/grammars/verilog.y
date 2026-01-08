%{
/* Verilog Parser */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "verilog_util.h"

extern int vl_line;
extern int verilog_lex(void);
void verilog_error(const char *s);

%}

%define api.prefix {verilog_}

%union {
    int num;
    char *str;
    struct node *node;
    struct decl_node *decl;
    struct expr_node *expr;
}

%token MODULE ENDMODULE INPUT OUTPUT INOUT WIRE REG LOCALPARAM PARAMETER
%token ALWAYS ASSIGN INITIAL
%token KW_BEGIN KW_END KW_IF KW_ELSE KW_CASE ENDCASE DEFAULT
%token POSEDGE NEGEDGE
%token LBRACKET RBRACKET LPAREN RPAREN LBRACE RBRACE
%token COMMA SEMI COLON DOT AT EQUALS
%token AMP PIPE CARET TILDE PLUS MINUS TOK_MULT TOK_DIV
%token LT GT LE GE EQ NEQ
%token <num> NUMBER
%token <str> IDENTIFIER BASED_NUMBER

%right QUESTION COLON
%left PIPE
%left CARET
%left AMP
%left EQ NEQ
%left LT GT LE GE
%left PLUS MINUS
%left TOK_MULT TOK_DIV
%right UMINUS NOT
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%type <node> module_item assign_stmt
%type <str> port_id direction
%type <decl> port_decl net_decl reg_decl
%type <expr> expression primary
%type <num> const_expr range_opt

%%

source_text:
    description_list
    ;

description_list:
    /* empty */
    | description_list description
    ;

description:
    module_declaration
    ;

module_declaration:
    MODULE IDENTIFIER {
        verilog_root = vl_create_module($2);
    } list_of_ports_opt SEMI module_items ENDMODULE {
        /* Module parsed */
    }
    ;

list_of_ports_opt:
    /* empty */
    | LPAREN list_of_ports RPAREN
    ;

list_of_ports:
    port
    | list_of_ports COMMA port
    ;

port:
    IDENTIFIER { free($1); }
    | ansi_port_decl
    ;

ansi_port_decl:
    direction net_type_opt range_opt IDENTIFIER {
        /* Add port to AST */
        decl_node_t *d = vl_create_decl($1, $4, $3, 0); 
        vl_add_port(verilog_root, d);
    }
    ;

direction:
    INPUT { $$ = "input"; }
    | OUTPUT { $$ = "output"; }
    | INOUT { $$ = "inout"; }
    ;

net_type_opt:
    /* empty */
    | WIRE
    | REG
    ;

module_items:
    /* empty */
    | module_items module_item {
        if ($2) vl_add_item(verilog_root, $2);
    }
    ;

module_item:
    port_decl { $$ = (node_t*)$1; }
    | net_decl { $$ = (node_t*)$1; }
    | reg_decl { $$ = (node_t*)$1; }
    | assign_stmt { $$ = (node_t*)$1; }
    | always_construct { $$ = NULL; /* Ignore procedural blocks in simplified AST */ }
    | localparam_decl { $$ = NULL; }
    ;

port_decl:
    direction range_opt list_of_port_ids SEMI {
        $$ = vl_create_decl($1, NULL, $2, 0); // Simplified
    }
    ;

net_decl:
    WIRE range_opt list_of_net_decls SEMI {
        $$ = vl_create_decl("wire", NULL, $2, 0);
    }
    ;

list_of_net_decls:
    net_decl_assign
    | list_of_net_decls COMMA net_decl_assign
    ;

net_decl_assign:
    IDENTIFIER {
        decl_node_t *d = vl_create_decl("wire", $1, 0, 0);
        vl_add_item(verilog_root, (node_t*)d);
    }
    | IDENTIFIER EQUALS expression {
        decl_node_t *d = vl_create_decl("wire", $1, 0, 0);
        vl_add_item(verilog_root, (node_t*)d);
        // wire assignment logic ignored in simplified AST
    }
    ;

reg_decl:
    REG range_opt list_of_reg_decls SEMI {
        $$ = vl_create_decl("reg", NULL, $2, 0);
    }
    ;

list_of_reg_decls:
    reg_decl_assign
    | list_of_reg_decls COMMA reg_decl_assign
    ;

reg_decl_assign:
    IDENTIFIER {
        decl_node_t *d = vl_create_decl("reg", $1, 0, 0);
        vl_add_item(verilog_root, (node_t*)d);
    }
    | IDENTIFIER EQUALS expression {
        decl_node_t *d = vl_create_decl("reg", $1, 0, 0);
        vl_add_item(verilog_root, (node_t*)d);
    }
    ;

localparam_decl:
    LOCALPARAM list_of_param_assigns SEMI
    ;

list_of_param_assigns:
    param_assign
    | list_of_param_assigns COMMA param_assign
    ;

param_assign:
    IDENTIFIER EQUALS expression { free($1); }
    ;

range_opt:
    /* empty */ { $$ = 0; }
    | LBRACKET const_expr COLON const_expr RBRACKET { $$ = $2; }
    ;

const_expr:
    expression { $$ = 0; /* Simplify */ }
    ;

list_of_port_ids:
    IDENTIFIER { free($1); }
    | list_of_port_ids COMMA IDENTIFIER { free($3); }
    ;

assign_stmt:
    ASSIGN IDENTIFIER EQUALS expression SEMI {
        $$ = (node_t*)vl_create_assign($2, (node_t*)$4);
    }
    ;

always_construct:
    ALWAYS AT LPAREN event_expression RPAREN statement
    ;

event_expression:
    expression
    | POSEDGE expression
    | NEGEDGE expression
    | event_expression COMMA event_expression
    | event_expression PIPE event_expression
    ;

statement:
    seq_block
    | if_stmt
    | case_stmt
    | nonblocking_assign
    | blocking_assign
    | SEMI
    ;

seq_block:
    KW_BEGIN statement_list KW_END
    ;

statement_list:
    /* empty */
    | statement_list statement
    ;

if_stmt:
    KW_IF LPAREN expression RPAREN statement %prec LOWER_THAN_ELSE
    | KW_IF LPAREN expression RPAREN statement KW_ELSE statement
    ;

case_stmt:
    KW_CASE LPAREN expression RPAREN case_items ENDCASE
    ;

case_items:
    /* empty */
    | case_items case_item
    ;

case_item:
    expression COLON statement
    | DEFAULT COLON statement
    ;

blocking_assign:
    lvalue EQUALS expression SEMI
    ;

nonblocking_assign:
    lvalue LE expression SEMI
    ;

lvalue:
    IDENTIFIER
    | IDENTIFIER range_suffix
    | LBRACE concatenation_list RBRACE
    ;

concatenation_list:
    expression
    | concatenation_list COMMA expression
    ;

expression:
    primary { $$ = $1; }
    | expression AMP expression { $$ = vl_create_expr_binop(OP_AND, (node_t*)$1, (node_t*)$3); }
    | expression PIPE expression { $$ = vl_create_expr_binop(OP_OR, (node_t*)$1, (node_t*)$3); }
    | expression PLUS expression { $$ = vl_create_expr_binop(OP_ADD, (node_t*)$1, (node_t*)$3); }
    | expression MINUS expression { $$ = vl_create_expr_binop(OP_SUB, (node_t*)$1, (node_t*)$3); }
    | expression TOK_MULT expression { $$ = vl_create_expr_binop(OP_MUL, (node_t*)$1, (node_t*)$3); }
    | expression TOK_DIV expression { $$ = vl_create_expr_binop(OP_DIV, (node_t*)$1, (node_t*)$3); }
    | expression EQ expression { $$ = vl_create_expr_binop(OP_EQ, (node_t*)$1, (node_t*)$3); }
    | expression NEQ expression { $$ = vl_create_expr_binop(OP_NEQ, (node_t*)$1, (node_t*)$3); }
    | expression CARET expression { $$ = vl_create_expr_binop(OP_XOR, (node_t*)$1, (node_t*)$3); }
    | expression LE expression { $$ = vl_create_expr_binop(OP_EQ, (node_t*)$1, (node_t*)$3); } // Reuse EQ for now or add OP_LE
    | expression GE expression { $$ = vl_create_expr_binop(OP_EQ, (node_t*)$1, (node_t*)$3); }
    | expression LT expression { $$ = vl_create_expr_binop(OP_EQ, (node_t*)$1, (node_t*)$3); }
    | expression GT expression { $$ = vl_create_expr_binop(OP_EQ, (node_t*)$1, (node_t*)$3); }
    | NOT expression { $$ = (expr_node_t*)$2; }
    | TILDE expression { $$ = (expr_node_t*)$2; }
    ;

primary:
    NUMBER { $$ = vl_create_expr_num($1); }
    | IDENTIFIER { $$ = vl_create_expr_ident($1); }
    | IDENTIFIER range_suffix { $$ = vl_create_expr_ident($1); /* parse range but return generic ident expr */ }
    | BASED_NUMBER { free($1); $$ = vl_create_expr_num(0); }
    | LPAREN expression RPAREN { $$ = $2; }
    ;

range_suffix:
    LBRACKET expression RBRACKET
    | LBRACKET expression COLON expression RBRACKET
    ;

%%

void verilog_error(const char *s) {
    fprintf(stderr, "Verilog parse error at line %d: %s\n", vl_line, s);
}
