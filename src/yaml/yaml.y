%{
#include <string.h>
#include "node.h"
#include "node_ops.h"
#include "node_print.h"
#include "parser_api.h"
#include "y_util.h"
%}

%define api.prefix {y_}
%define api.token.prefix {Y_}
%define api.value.type {union NodeUnion}

%token DOC_START LBRACKET RBRACKET LBRACE RBRACE COMMA SEQ_ENTRY MAP_KEY COLON NEWLINE INDENT DEDENT DOC_END
%token <str> ANCHOR ALIAS TAG PLAIN_SCALAR DQUOTE_STRING SQUOTE_STRING LITERAL FOLDED DIRECTIVE

%nonassoc LOW_PREC
%left DEDENT
%left INDENT
%nonassoc MAP_LIST_END
%right COLON

%type <node> stream document node atom flow_node node_content pair_value flow_seq_item flow_entry
%type <list> map_list seq_list seq_entry flow_seq_items flow_map_entries pair
%type <str> plain plain_simple lines_literal lines_folded block_line block_content special_char anchor_text alias_text tag_text directives
%type <node> properties property

%start stream

%%

stream : /* empty */ { root = nnew(N_STREAM); $$ = root; }
       | stream document { if($2) $1->children = nappend($1->children, $2); $$=$1; }
       | stream DOC_END { $$=$1; } 
       | stream NEWLINE { $$=$1; }
       | stream DEDENT { $$=$1; } ;

opt_newlines : /* empty */ | opt_newlines NEWLINE ;

document : opt_newlines node { $$ = ndoc($2, NULL); }
         | opt_newlines map_list { $$ = ndoc(nmap($2, 0), NULL); }
         | opt_newlines seq_list { $$ = ndoc(nseq($2, 0), NULL); }
         | opt_newlines DOC_START opt_newlines node { $$ = ndoc($4, strdup("---\n")); }
         | opt_newlines DOC_START opt_newlines map_list { $$ = ndoc(nmap($4, 0), strdup("---\n")); }
         | opt_newlines DOC_START opt_newlines seq_list { $$ = ndoc(nseq($4, 0), strdup("---\n")); }
         | opt_newlines DOC_START opt_newlines { $$ = ndoc(nnull(), strdup("---\n")); }
         | opt_newlines directives DOC_START opt_newlines node { $$ = ndoc($5, strdup("---\n")); }
         | opt_newlines directives DOC_START opt_newlines map_list { $$ = ndoc(nmap($5, 0), strdup("---\n")); }
         | opt_newlines directives DOC_START opt_newlines seq_list { $$ = ndoc(nseq($5, 0), strdup("---\n")); }
         | opt_newlines directives DOC_START opt_newlines { $$ = ndoc(nnull(), strdup("---\n")); } ;

directives : DIRECTIVE { $$ = y_directive_create($1); }
           | directives DIRECTIVE { $$ = y_directive_append($1, $2); }
           | directives NEWLINE { $$ = $1; } ;

node : properties opt_newlines node_content { $$ = napply($3, $1); }
     | node_content { $$ = $1; } 
     | properties opt_newlines { $$ = napply(NULL, $1); } ;

node_content : atom %prec LOW_PREC
     | INDENT node opt_newlines DEDENT                { $$ = $2; }
     | INDENT map_list opt_newlines DEDENT            { $$ = nmap($2, 0); }
     | INDENT seq_list opt_newlines DEDENT            { $$ = nseq($2, 0); }
     | LITERAL opt_newlines INDENT lines_literal DEDENT { $$ = nscalar($4, '|'); }
     | LITERAL lines_literal             { $$ = nscalar($2, '|'); }
     | FOLDED opt_newlines INDENT lines_folded DEDENT   { $$ = nscalar($4, '>'); }
     | FOLDED lines_folded               { $$ = nscalar($2, '>'); }
     ;

map_list : pair { $$ = $1; }
         | map_list pair { $$ = nconcat($1, $2); }
         | map_list NEWLINE %prec MAP_LIST_END { $$ = $1; }

pair : node COLON opt_newlines pair_value { $$ = nappend(nappend(NULL, $1), $4); }
     | MAP_KEY node opt_newlines pair_value { $$ = nappend(nappend(NULL, $2), $4); }
     | MAP_KEY node opt_newlines { $$ = nappend(nappend(NULL, $2), nnull()); }
     | COLON opt_newlines pair_value { $$ = nappend(nappend(NULL, nnull()), $3); } ;

pair_value : node { $$ = $1; }
           | /* empty */ %prec LOW_PREC { $$ = nnull(); } ;

atom : flow_node ;

seq_list : seq_entry { $$ = $1; }
         | seq_list seq_entry { $$ = nconcat($1, $2); }
         | seq_list NEWLINE %prec MAP_LIST_END { $$ = $1; }

seq_entry : SEQ_ENTRY opt_newlines node { $$ = nappend(NULL, $3); } 
          | SEQ_ENTRY opt_newlines map_list { $$ = nappend(NULL, nmap($3, 0)); }
          | SEQ_ENTRY opt_newlines { $$ = nappend(NULL, nnull()); } ;

flow_node : plain { $$ = nscalar($1, ':'); } | DQUOTE_STRING { $$ = nscalar($1, '"'); } | SQUOTE_STRING { $$ = nscalar($1, '\''); }
          | ALIAS { $$ = nalias($1); }
          | LBRACE flow_map_entries RBRACE { $$ = nmap($2, '{'); } | LBRACE RBRACE { $$ = nmap(NULL, '{'); }
          | LBRACKET flow_seq_items RBRACKET { $$ = nseq($2, '['); } | LBRACKET RBRACKET { $$ = nseq(NULL, '['); }
          ;

plain : plain_simple ;

plain_simple : PLAIN_SCALAR | plain_simple PLAIN_SCALAR { $$ = jscalar($1, $2); } ;

lines_literal : block_line { $$ = $1; } 
              | lines_literal NEWLINE block_line { $$ = nlscalar($1, $3); }
              | lines_literal NEWLINE { $$ = nlscalar($1, strdup("")); } ;

lines_folded : block_line { $$ = $1; }
             | lines_folded NEWLINE block_line { $$ = jscalar($1, $3); }
             | lines_folded NEWLINE { $$ = jscalar($1, strdup("")); } ;

block_line : block_content { $$ = $1; }
           | block_line block_content { $$ = jscalar($1, $2); } ;

block_content : plain | special_char | anchor_text | alias_text | tag_text ;

anchor_text : ANCHOR { $$ = y_anchor_str($1); } ;
alias_text : ALIAS { $$ = y_alias_str($1); } ;
tag_text : TAG { $$ = y_tag_str($1); } ;

special_char : LBRACE { $$ = y_special_str("{"); } | RBRACE { $$ = y_special_str("}"); }
             | LBRACKET { $$ = y_special_str("["); } | RBRACKET { $$ = y_special_str("]"); }
             | COLON { $$ = y_special_str(":"); } | COMMA { $$ = y_special_str(","); }
             | SEQ_ENTRY { $$ = y_special_str("-"); } | MAP_KEY { $$ = y_special_str("?"); } ;

flow_seq_items : flow_seq_item { $$ = nappend(NULL, $1); } | flow_seq_items COMMA flow_seq_item { $$ = nappend($1, $3); } | flow_seq_items COMMA { $$ = nappend($1, nnull()); } ;
flow_seq_item : node %prec LOW_PREC { $$ = $1; } ;

flow_map_entries : flow_entry { $$ = nappend(NULL, $1); } | flow_map_entries COMMA flow_entry { $$ = nconcat($1, nappend(NULL, $3)); } | flow_map_entries COMMA { $$ = $1; } ;
flow_entry : pair { $$ = nmap($1, 0); } 
           | atom { $$ = nmap(nappend(nappend(NULL, $1), nnull()), 0); } %prec LOW_PREC
           ;

properties : property | properties property { $$ = y_prop_merge($1, $2); } ;
property : ANCHOR { $$ = y_prop_create_anchor($1); } | TAG { $$ = y_prop_create_tag($1); } ;
