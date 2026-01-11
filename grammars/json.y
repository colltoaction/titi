%{
#include "node.h"
#include "node_ops.h"
#include "node_print.h"
#include "parser_api.h"
#include "j_util.h"
%}

%define api.prefix "j_"
%define api.token.prefix "J_"
%define api.value.type {union NodeUnion}

%token <str> STRING
%token TRUE FALSE NIL

%type <node> value object array
%type <list> members elements pair

%start start

%%

start: value { root = $1; } ;

value: STRING nscalar($1, '"')
     | object
     | array
     | TRUE   nscalar("true", 0)
     | FALSE  nscalar("false", 0)
     | NIL    nnull() ;

object: '{' '}' nmap(NULL, '{')
      | '{' members '}' nmap($2, '{') ;

members: pair $1
       | members ',' pair nconcat($1, $3) ;

pair: STRING ':' value j_pair_create($1, $3) ;

array: '[' ']' nseq(NULL, '[')
     | '[' elements ']' nseq($2, '[') ;

elements: value nappend(NULL, $1)
        | elements ',' value nappend($1, $3) ;

%%
