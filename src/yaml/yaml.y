%{
#include <string.h>
#include "node.h"
#include "node_ops.h"
#include "node_print.h"
#include "parser_api.h"
#include "yaml_util.h"
%}

%define api.prefix {y_}
%define api.token.prefix {Y_}
%define api.value.type {union NodeUnion}

%token DOC_START LBRACKET RBRACKET LBRACE RBRACE COMMA SEQ_ENTRY MAP_KEY COLON NEWLINE INDENT DEDENT DOC_END TOKEN_ERROR
%token <str> ANCHOR ALIAS TAG PLAIN_SCALAR DQUOTE_STRING SQUOTE_STRING LITERAL FOLDED DIRECTIVE

%nonassoc LOW_PREC
%left DEDENT
%left INDENT
%nonassoc MAP_LIST_END
%right COLON

%type <node> stream stream_content bare_document marked_document document node atom flow_node node_content pair_value flow_seq_item flow_entry
%type <list> map_list seq_list seq_entry flow_seq_items flow_map_entries pair
%type <str> plain plain_simple lines_literal lines_folded block_line block_content special_char anchor_text alias_text tag_text directives
%type <node> properties property

%start stream

%%

stream : /* empty */ y_stream_init()
       | stream_content ;

opt_newlines : /* empty */ | opt_newlines NEWLINE ;

stream_content : opt_newlines bare_document y_stream_append(y_stream_init(), $2)
               | opt_newlines marked_document y_stream_append(y_stream_init(), $2)
                | stream_content marked_document y_stream_append($1, $2)
               | stream_content DOC_END opt_newlines bare_document { y_stream_mark_explicit_end($1); $$ = y_stream_append($1, $4); }
               | stream_content DOC_END { y_stream_mark_explicit_end($1); $$ = $1; }
               | stream_content NEWLINE $1
               | stream_content DEDENT $1 ;

bare_document : node y_doc_create($1, NULL)
              | map_list y_doc_create(y_map_create($1, 0), NULL)
              | seq_list y_doc_create(y_seq_create($1, 0), NULL) ;

marked_document : DOC_START opt_newlines node y_marked_doc_create($3, NULL)
                | DOC_START opt_newlines map_list y_marked_doc_create(y_map_create($3, 0), NULL)
                | DOC_START opt_newlines seq_list y_marked_doc_create(y_seq_create($3, 0), NULL)
                | DOC_START opt_newlines y_marked_doc_empty(NULL)
                | directives DOC_START opt_newlines node y_marked_doc_create($4, $1)
                | directives DOC_START opt_newlines map_list y_marked_doc_create(y_map_create($4, 0), $1)
                | directives DOC_START opt_newlines seq_list y_marked_doc_create(y_seq_create($4, 0), $1)
                | directives DOC_START opt_newlines y_marked_doc_empty($1) ;

directives : DIRECTIVE y_directive_create($1)
           | directives DIRECTIVE y_directive_append($1, $2)
           | directives NEWLINE $1 ;

node : properties opt_newlines node_content y_node_apply($3, $1)
     | node_content $1
     | properties opt_newlines y_node_apply_empty($1) ;

node_content : atom %prec LOW_PREC
     | INDENT node opt_newlines DEDENT $2
     | INDENT map_list opt_newlines DEDENT y_map_create($2, 0)
     | INDENT seq_list opt_newlines DEDENT y_seq_create($2, 0)
     | LITERAL opt_newlines INDENT lines_literal DEDENT y_scalar_create($4, '|')
     | LITERAL lines_literal y_scalar_create($2, '|')
     | FOLDED opt_newlines INDENT lines_folded DEDENT y_scalar_create($4, '>')
     | FOLDED lines_folded y_scalar_create($2, '>') ;

map_list : pair $1
         | map_list pair y_list_concat($1, $2)
         | map_list NEWLINE %prec MAP_LIST_END $1

pair : node COLON opt_newlines pair_value y_map_entry($1, $4)
     | MAP_KEY node opt_newlines pair_value y_map_entry($2, $4)
     | MAP_KEY node opt_newlines y_map_entry_empty($2)
     | COLON opt_newlines pair_value y_map_entry(nnull(), $3) ;

pair_value : node $1
           | /* empty */ %prec LOW_PREC nnull() ;

atom : flow_node ;

seq_list : seq_entry $1
         | seq_list seq_entry y_list_concat($1, $2)
         | seq_list NEWLINE %prec MAP_LIST_END $1

seq_entry : SEQ_ENTRY opt_newlines node y_seq_entry_create($3)
          | SEQ_ENTRY opt_newlines map_list y_seq_entry_create(y_map_create($3, 0))
          | SEQ_ENTRY opt_newlines y_seq_entry_create(nnull()) ;

flow_node : plain y_scalar_create($1, ':') | DQUOTE_STRING y_scalar_create($1, '"') | SQUOTE_STRING y_scalar_create($1, '\'')
          | ALIAS y_alias_create($1)
          | LBRACE flow_map_entries RBRACE y_map_create($2, '{') | LBRACE RBRACE y_map_create(NULL, '{')
          | LBRACKET flow_seq_items RBRACKET y_seq_create($2, '[') | LBRACKET RBRACKET y_seq_create(NULL, '[') ;

plain : plain_simple ;

plain_simple : PLAIN_SCALAR | plain_simple PLAIN_SCALAR y_scalar_join($1, $2) ;

lines_literal : block_line $1
               | lines_literal NEWLINE block_line y_nl_scalar($1, $3)
               | lines_literal NEWLINE y_nl_scalar($1, strdup("")) ;

lines_folded : block_line $1
              | lines_folded NEWLINE block_line y_scalar_join($1, $3)
              | lines_folded NEWLINE y_scalar_join($1, strdup("")) ;

block_line : block_content $1
            | block_line block_content y_scalar_join($1, $2) ;

block_content : plain | special_char | anchor_text | alias_text | tag_text ;

anchor_text : ANCHOR y_anchor_str($1) ;
alias_text : ALIAS y_alias_str($1) ;
tag_text : TAG y_tag_str($1) ;

special_char : LBRACE y_special_str("{") | RBRACE y_special_str("}")
              | LBRACKET y_special_str("[") | RBRACKET y_special_str("]")
              | COLON y_special_str(":") | COMMA y_special_str(",")
              | SEQ_ENTRY y_special_str("-") | MAP_KEY y_special_str("?") ;

flow_seq_items : flow_seq_item y_seq_entry_create($1) | flow_seq_items COMMA flow_seq_item y_item_append($1, $3) | flow_seq_items COMMA y_item_append($1, nnull()) ;
flow_seq_item : node %prec LOW_PREC $1 ;

flow_map_entries : flow_entry y_seq_entry_create($1) | flow_map_entries COMMA flow_entry y_list_concat($1, y_seq_entry_create($3)) | flow_map_entries COMMA $1 ;
flow_entry : pair y_map_create($1, 0)
            | atom y_map_create(y_map_entry($1, nnull()), 0) %prec LOW_PREC ;

properties : property | properties property y_prop_merge($1, $2) ;
property : ANCHOR y_prop_create_anchor($1) | TAG y_prop_create_tag($1) ;
