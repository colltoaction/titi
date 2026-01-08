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
%token SE_SEMI SH_AND SH_OR SH_GT SH_GTGT SH_SEMI

%type <list> args
%type <ptr> redirects command term list line

%start script

%%

script : line
       | script line
       ;

line : /* empty */
     | list NEWLINE { sh_line_done($1); return 1; }
     | NEWLINE { sh_line_done(NULL); return 0; }
     ;

list : list SH_SEMI { sh_skip = 0; } term { $$ = NULL; }
     | list SH_AND { sh_check_and(); } term { $$ = NULL; }
     | list SH_OR { sh_check_or(); } term { $$ = NULL; }
     | term { $$ = $1; }
     ;

term : command { $$ = $1; }
     ;

command : CD WORD { $$ = sh_cmd_cd($2); }
        | CD { $$ = sh_cmd_cd(NULL); }
        | CHROOT WORD { $$ = sh_cmd_chroot($2); }
        | EXIT { $$ = sh_cmd_exit(); }
        | args redirects { $$ = sh_cmd_exec($1, (ShRedir*)$2); }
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
