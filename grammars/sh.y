%{
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "node.h"
#include "sh_util.h"

int sh_lex(void);
void sh_error(const char *s);
%}

%define api.prefix {sh_}
%define api.token.prefix {SH_}
%define api.value.type {union NodeUnion}

%token <str> WORD
%token CD CHROOT EXIT NEWLINE

%type <str> args

%start line

%%

line : /* empty */
     | command NEWLINE { return 1; }
     | NEWLINE { return 0; }
     ;

command : CD WORD { sh_cmd_cd($2); }
        | CD { sh_cmd_cd(NULL); }
        | CHROOT WORD { sh_cmd_chroot($2); }
        | EXIT { exit(0); }
        | args { sh_cmd_exec($1); }
        ;

args : WORD { $$ = $1; }
     | args WORD { $$ = sh_append_arg($1, $2); }
     ;

%%
