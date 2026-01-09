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

%code requires {
    #include "sh_util.h"
}

%token <str> WORD
%token CD CHROOT EXIT NEWLINE
%token SE_SEMI SH_AND SH_OR SH_GT SH_GTGT SH_SEMI SH_PIPE

%type <list> args
%type <ptr> redirects command term list line pipeline

%start script

%%

script : line
       | script line
       ;

line : /* empty */
     | list NEWLINE { sh_line_done($1); return 1; }
     | NEWLINE { sh_line_done(NULL); return 0; }
     ;

list : list SH_SEMI { sh_skip = 0; } term { $$ = sh_list_semi($1, $4); }
     | list SH_AND { sh_check_and(); } term { $$ = sh_list_and($1, $4); }
     | list SH_OR { sh_check_or(); } term { $$ = sh_list_or($1, $4); }
     | term { $$ = $1; }
     ;

term : pipeline { $$ = $1; }
     ;

pipeline : command { $$ = $1; }
         | pipeline SH_PIPE command { $$ = sh_new_pipe($1, $3); }
         ;

command : CD WORD { $$ = sh_new_builtin(SH_BUILTIN_CD, $2); }
        | CD { $$ = sh_new_builtin(SH_BUILTIN_CD, NULL); }
        | CHROOT WORD { $$ = sh_new_builtin(SH_BUILTIN_CHROOT, $2); }
        | EXIT { $$ = sh_new_builtin(SH_BUILTIN_EXIT, NULL); }
        | args redirects { $$ = sh_new_cmd($1, (ShRedir*)$2); }
        ;

args : /* empty */ { $$ = NULL; }
     | args WORD { $$ = nappend($1, nscalar($2, 0)); }
     ;

redirects : /* empty */ { $$ = NULL; }
          | redirects SH_GT WORD { $$ = sh_redir_append($1, sh_redir_new(0, $3)); }
          | redirects SH_GTGT WORD { $$ = sh_redir_append($1, sh_redir_new(1, $3)); }
          ;

%%

void sh_error(const char *s) {
    fprintf(stderr, "sh: %s\n", s);
}
