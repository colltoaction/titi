%{
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "node.h"
#include "node_ops.h"
#include "sh_util.h"

int sh_lex(void);
void sh_error(const char *s);
%}

%define api.prefix {sh_}
%define api.token.prefix {SH_}
%define api.value.type {union NodeUnion}

%token <str> WORD
%token CD EXIT NEWLINE

%type <node> script item command
%type <list> items args

%start script

%%

script : items { root = nseq($1, 0); } ;

items : /* empty */ { $$ = NULL; }
      | items item { if ($2) $$ = nappend($1, $2); else $$ = $1; } ;

item : command NEWLINE { $$ = $1; }
     | NEWLINE { $$ = NULL; } ;

command : CD WORD { 
            NodeList args = nappend(NULL, nscalar($2, 0));
            $$ = sh_cmd_create("cd", args); 
        }
        | CD { 
            $$ = sh_cmd_create("cd", NULL); 
        }
        | EXIT { 
            $$ = sh_cmd_create("exit", NULL); 
        }
        | WORD args { 
            $$ = sh_cmd_create($1, $2); 
        }
        ;

args : /* empty */ { $$ = NULL; }
     | args WORD { $$ = nappend($1, nscalar($2, 0)); }
     ;

%%
