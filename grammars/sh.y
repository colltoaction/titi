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

%type <list> args

%start line

%%

line : /* empty */
     |  command NEWLINE { return 1; }
     |  NEWLINE { return 0; }
     ;

command : CD WORD { sh_cmd_cd($2); }
        |  CD { sh_cmd_cd(NULL); }
        |  EXIT { exit(sh_exit_status); }
        |  EXIT WORD { exit(atoi($2)); }
        |  args { sh_exit_status = sh_cmd_exec($1); }
        ;

args : WORD { $$ = nappend(NULL, nscalar($1, 0)); }
     |  args WORD { $$ = nappend($1, nscalar($2, 0)); }
     ;

%%
