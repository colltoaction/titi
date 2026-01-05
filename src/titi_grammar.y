%{
/* YAML Parser - LALR-Safe with Cleaned Flow Entries */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "titi.h"

extern int yylineno;
extern char *yytext;
const char* tok_name(int tok);
void yyerror(const char *s);
int yylex(void);
int yyparse(void);
int run_test(const char *input);

Node *root = NULL;

int run_test(const char *input) {
    extern int yy_scan_string(const char *);
    yy_scan_string(input);
    if (!yyparse() && root) {
        nyaml(root, 0, 0);
        return 0;
    }
    return 1;
}
%}

%union { char *str; struct Node *node; }
%token DOC_START LBRACKET RBRACKET LBRACE RBRACE COMMA SEQ_ENTRY MAP_KEY COLON NEWLINE INDENT DEDENT DOC_END
%token <str> ANCHOR ALIAS TAG PLAIN_SCALAR DQUOTE_STRING SQUOTE_STRING LITERAL FOLDED DIRECTIVE

%nonassoc LOW_PREC
%nonassoc TAG ANCHOR
%nonassoc NEWLINE
%right COLON
%nonassoc DEDENT

%type <node> stream document node pair atom map_list seq_list seq_entry properties property flow_seq_items flow_map_entries flow_entry flow_seq_item flow_node node_content
%type <str> plain lines_literal lines_folded block_content special_char block_line anchor_text alias_text tag_text directives

%start stream

%%

stream : /* empty */ { root = nnew(N_STREAM); $$ = root; }
       | stream document { if($2) $1->children = nappend($1->children, $2); $$=$1; }
       | stream DOC_END { $$=$1; } 
       | stream NEWLINE { $$=$1; } ;

opt_newlines : /* empty */ | opt_newlines NEWLINE ;

document : opt_newlines node opt_newlines { $$ = ndoc($2, NULL); }
         | opt_newlines DOC_START opt_newlines node opt_newlines { $$ = ndoc($4, strdup("---\n")); }
         | opt_newlines directives DOC_START opt_newlines node opt_newlines { $$ = ndoc($5, $2); } ;

directives : DIRECTIVE { char *s = malloc(strlen($1)+6); sprintf(s, "%s\n---\n", $1); free($1); $$ = s; }
           | directives DIRECTIVE { char *s = malloc(strlen($1)+strlen($2)+2); sprintf(s, "%s%s\n", $1, $2); free($1); free($2); $$ = s; }
           | directives NEWLINE { $$ = $1; } ;

node : properties opt_newlines node_content { $$ = napply($3, $1); }
     | node_content { $$ = $1; } 
     | properties opt_newlines { $$ = napply(nnull(), $1); } ;

node_content : atom %prec LOW_PREC
     | map_list                          { $$ = nmap($1); }
     | seq_list                          { $$ = nseq($1); }
     | INDENT node DEDENT                { $$ = $2; }
     | LITERAL lines_literal             { $$ = nscalar($2); }
     | FOLDED lines_folded               { $$ = nscalar($2); }
     ;

map_list : pair { $$ = $1; }
         | map_list opt_newlines pair { $$ = nappend($1, $3); }
         | map_list pair { $$ = nappend($1, $2); } ;

pair : node COLON opt_newlines node { $$ = nappend($1, $4); }
     | node COLON opt_newlines %prec LOW_PREC { $$ = nappend($1, nnull()); } ;

atom : flow_node ;

seq_list : seq_entry { $$ = $1; }
         | seq_list opt_newlines seq_entry { $$ = nappend($1, $3); }
         | seq_list seq_entry { $$ = nappend($1, $2); } ;

seq_entry : SEQ_ENTRY opt_newlines node { $$ = $3; } | SEQ_ENTRY opt_newlines { $$ = nnull(); } ;

flow_node : plain { $$ = nscalar($1); } | DQUOTE_STRING { $$ = nscalar($1); } | SQUOTE_STRING { $$ = nscalar($1); }
          | ALIAS { $$ = nalias($1); }
          | LBRACE flow_map_entries RBRACE { $$ = nmap($2); } | LBRACE RBRACE { $$ = nmap(NULL); }
          | LBRACKET flow_seq_items RBRACKET { $$ = nseq($2); } | LBRACKET RBRACKET { $$ = nseq(NULL); }
          ;

plain : PLAIN_SCALAR | plain PLAIN_SCALAR { $$ = jscalar($1, $2); } ;

lines_literal : block_line { $$ = $1; } 
              | lines_literal NEWLINE block_line { $$ = nlscalar($1, $3); }
              | lines_literal NEWLINE { $$ = nlscalar($1, strdup("")); } ;

lines_folded : block_line { $$ = $1; }
             | lines_folded NEWLINE block_line { $$ = jscalar($1, $3); }
             | lines_folded NEWLINE { $$ = jscalar($1, strdup("")); } ;

block_line : block_content { $$ = $1; }
           | block_line block_content { $$ = jscalar($1, $2); } ;

block_content : plain | special_char | anchor_text | alias_text | tag_text ;

anchor_text : ANCHOR { char *s = malloc(strlen($1)+2); sprintf(s, "&%s", $1); free($1); $$ = s; } ;
alias_text : ALIAS { char *s = malloc(strlen($1)+2); sprintf(s, "*%s", $1); free($1); $$ = s; } ;
tag_text : TAG { char *s = malloc(strlen($1)+2); sprintf(s, "!%s", $1); free($1); $$ = s; } ;

special_char : LBRACE { $$ = strdup("{"); } | RBRACE { $$ = strdup("}"); }
             | LBRACKET { $$ = strdup("["); } | RBRACKET { $$ = strdup("]"); }
             | COLON { $$ = strdup(":"); } | COMMA { $$ = strdup(","); }
             | SEQ_ENTRY { $$ = strdup("-"); } | MAP_KEY { $$ = strdup("?"); } ;

flow_seq_items : flow_seq_item { $$ = $1; } | flow_seq_items COMMA flow_seq_item { $$ = nappend($1, $3); } | flow_seq_items COMMA { $$ = nappend($1, nnull()); } ;
flow_seq_item : node %prec LOW_PREC { $$ = $1; } ;

flow_map_entries : flow_entry { $$ = $1; } | flow_map_entries COMMA flow_entry { $$ = nappend($1, $3); } | flow_map_entries COMMA { $$ = $1; } ;
flow_entry : pair | atom { $$ = nappend($1, nnull()); } %prec LOW_PREC
           | COLON node { $$ = nappend(nnull(), $2); }
           | COLON { $$ = nappend(nnull(), nnull()); } %prec LOW_PREC ;

properties : property | properties property { if($2->anchor) $1->anchor = $2->anchor; if($2->tag) $1->tag = $2->tag; free($2); $$ = $1; } ;
property : ANCHOR { $$ = nnew(0); $$->anchor = $1; } | TAG { $$ = nnew(0); $$->tag = $1; } ;

%%
void yyerror(const char *s) { 
    fprintf(stderr, "--- # error\nline: %d\nerror: \"%s\"\ntoken: \"%s\"\ntext: \"%s\"\n", 
            yylineno, s, tok_name(yychar), yytext); 
}
