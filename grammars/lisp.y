%{
#include "node.h"
#include "node_ops.h"
#include "node_print.h"
#include "parser_api.h"
%}

%define api.prefix {l_}
%define api.token.prefix {L_}
%define api.value.type {union NodeUnion}

%token <str> STRING
%token NIL

%type <node> value list
%type <list> elements

%start value

%%

value: STRING nscalar($1, ':')
     | list   $1
     | NIL    nnull() ;

list: '(' ')' nseq(NULL, '(')
    | '(' elements ')' nseq($2, '(') ;

elements: value nappend(NULL, $1)
        | elements value nappend($1, $2) ;

%%
