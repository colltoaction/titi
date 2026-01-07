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

%token <str> VAR ASSIGN TARGET COLON CMD NEWLINE
%type <node> stream rule line
%type <list> rules lines

%start stream

%%

stream : rules { root = nseq($1, 0); $$ = root; } ;

rules : /* empty */ { $$ = NULL; }
      | rules rule { $$ = nappend($1, $2); }
      | rules NEWLINE { $$ = $1; } ;

rule : TARGET COLON opt_newlines lines { $$ = m_rule_create($1, $4); } ;

lines : /* empty */ { $$ = NULL; }
      | lines line { $$ = nappend($1, $2); } ;

line : CMD NEWLINE { $$ = nscalar($1, '|'); } ;

opt_newlines : /* empty */ | opt_newlines NEWLINE ;

%%
