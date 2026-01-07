%{
#include "node.h"
#include "y_util.h"
int yylex();
void yyerror(const char* s);
%}

%define api.token.prefix {Y_}
%define api.value.type {union NodeUnion}

%token ID TAG CODE
%token PROLOGUE TOKEN_DECL TYPE_DECL START_DECL LEFT_DECL RIGHT_DECL NONASSOC_DECL DEFINE_DECL BOUNDARY
%token COLON PIPE SEMI LBRACE RBRACE

%start bison_file

%%

bison_file : declarations BOUNDARY rules BOUNDARY epilogue
           | declarations BOUNDARY rules ;

declarations : /* empty */
             | declarations declaration ;

declaration : TOKEN_DECL ids
            | TYPE_DECL TAG ids
            | START_DECL ID
            | LEFT_DECL ids
            | RIGHT_DECL ids
            | NONASSOC_DECL ids
            | DEFINE_DECL ID CODE
            | PROLOGUE ;

ids : ID
    | ids ID ;

rules : rule
      | rules rule ;

rule : ID COLON components SEMI ;

components : component
           | components PIPE component
           | components component ;

component : ID
          | TAG
          | LBRACE CODE RBRACE 
          | /* empty */ ;

epilogue : /* empty */
         | CODE ;

%%
void yyerror(const char* s) { fprintf(stderr, "Y-Parser Error: %s\n", s); }
