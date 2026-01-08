%{
#include "node.h"
#include "node_ops.h"
#include "node_print.h"
#include "parser_api.h"
#include "m_util.h"
%}

%define api.prefix {m_}
%define api.token.prefix {M_}
%define api.value.type {union NodeUnion}

%token <str> VAR TARGET CMD WORD
%token COLON ASSIGN NEWLINE INCLUDE PIPE

%type <node> stream item rule var include word_part
%type <list> items lines deps words

%start stream

%%

stream : items { root = nseq($1, 0); } ;

items : /* empty */ { $$ = NULL; }
      | items item { if ($2) $$ = nappend($1, $2); else $$ = $1; } ;

item : rule { $$ = $1; }
     | var { $$ = $1; }
     | include { $$ = $1; }
     | NEWLINE { $$ = NULL; } ;

include : INCLUDE words NEWLINE { $$ = m_include_create($2); } ;

rule : TARGET COLON deps NEWLINE lines { $$ = m_rule_create($1, $3, $5); } ;

var : VAR ASSIGN words NEWLINE { $$ = m_var_create($1, $3); } ;

deps : /* empty */ { $$ = NULL; }
     | deps WORD { $$ = nappend($1, nscalar($2, 0)); }
     | deps PIPE { $$ = nappend($1, nscalar("|", 0)); } ;

words : /* empty */ { $$ = NULL; }
      | words word_part { $$ = nappend($1, $2); } ;

word_part : WORD { $$ = nscalar($1, 0); }
          | ASSIGN { $$ = nscalar("=", 0); }
          | COLON { $$ = nscalar(":", 0); }
          | PIPE { $$ = nscalar("|", 0); } ;

lines : /* empty */ { $$ = NULL; }
      | lines CMD NEWLINE { $$ = nappend($1, nscalar($2, '|')); }
      | lines NEWLINE { $$ = $1; } ;

%%
