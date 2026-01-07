%{
#include "node.h"
#include "node_ops.h"
#include "node_print.h"
#include "parser_api.h"
#include "bnf_util.h"
%}

%define api.prefix {b_}
%define api.token.prefix {B_}
%define api.value.type {union NodeUnion}

%token <str> NAME STRING
%token ASSIGN BAR LT GT EOL

%type <node> syntax rule expression alternative term
%type <list> rules alternatives terms

%start syntax

%%

syntax : rules { root = nseq($1, 0); $$ = root; }
       ;

rules : rule { $$ = nappend(NULL, $1); }
      | rules rule { $$ = nappend($1, $2); }
      | rules EOL { $$ = $1; }
      ;

rule : LT NAME GT ASSIGN expression EOL { $$ = b_rule_create($2, $5); }
     ;

expression : alternatives { $$ = nseq($1, '|'); }
           ;

alternatives : alternative { $$ = nappend(NULL, $1); }
             | alternatives BAR alternative { $$ = nappend($1, $3); }
             ;

alternative : terms { $$ = nseq($1, 0); }
            ;

terms : term { $$ = nappend(NULL, $1); }
      | terms term { $$ = nappend($1, $2); }
      ;

term : STRING { $$ = nscalar($1, '"'); }
     | LT NAME GT { $$ = nscalar($2, '<'); }
     ;

%%
