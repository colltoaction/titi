%{
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "node.h"
#include "node_ops.h"
#include "sh_util.h"

int sh_lex(void);
void sh_error(const char *s);
#define YY_DECL int sh_lex(YYLTYPE *yylval_param, yyscan_t yyscanner)
%}

%locations
%define api.prefix "sh_"
%define api.token.prefix "SH_"
%define api.value.type {union NodeUnion}

%code requires {
    #include "sh_util.h"
}

%token <str> WORD
%token CD CHROOT EXIT SET YAML HISTORY NEWLINE

%token CL_RED CL_GREEN CL_YELLOW CL_BLUE CL_MAGENTA CL_CYAN CL_RESET
%token SEMI AND OR PIPE GT GTGT

%type <list> args args1
%type <ptr> redirects command term list line pipeline arg_item redir_item redirects1

%start script

%%

script : /* empty */
       | script line
       ;

line : list NEWLINE { sh_line_done($1); return 1; }
     | NEWLINE { sh_line_done(NULL); return 0; }
     ;

list : list SEMI { sh_skip = 0; } term { $$ = sh_list_semi($1, $4); }
     | list AND { sh_check_and(); } term { $$ = sh_list_and($1, $4); }
     | list OR { sh_check_or(); } term { $$ = sh_list_or($1, $4); }
     | term { $$ = $1; }
     ;

term : pipeline { $$ = $1; }
     ;

pipeline : command { $$ = $1; }
         | pipeline PIPE command { $$ = sh_new_pipe($1, $3); }
         ;

command : CD WORD { $$ = sh_new_builtin(SH_BUILTIN_CD, $2); }
        | CD { $$ = sh_new_builtin(SH_BUILTIN_CD, NULL); }
        | CHROOT WORD { $$ = sh_new_builtin(SH_BUILTIN_CHROOT, $2); }
        | EXIT { $$ = sh_new_builtin(SH_BUILTIN_EXIT, NULL); }
        | SET WORD { $$ = sh_new_builtin(SH_BUILTIN_SET, $2); }
        | YAML WORD { $$ = sh_new_builtin(SH_BUILTIN_YAML, $2); }
        | HISTORY { $$ = sh_new_builtin(SH_BUILTIN_HISTORY, NULL); }

        | args1 redirects { $$ = sh_new_cmd($1, (ShRedir*)$2); }
        | redirects1 { $$ = sh_new_cmd(NULL, (ShRedir*)$1); }
        ;

arg_item : WORD { $$ = nscalar($1, 0); }
         | CL_RED { $$ = nscalar("\033[31m", 0); }
         | CL_GREEN { $$ = nscalar("\033[32m", 0); }
         | CL_YELLOW { $$ = nscalar("\033[33m", 0); }
         | CL_BLUE { $$ = nscalar("\033[34m", 0); }
         | CL_MAGENTA { $$ = nscalar("\033[35m", 0); }
         | CL_CYAN { $$ = nscalar("\033[36m", 0); }
         | CL_RESET { $$ = nscalar("\033[0m", 0); }
         ;

     ;

args1 : arg_item { $$ = nappend(NULL, $1); }
      | args1 arg_item { $$ = nappend($1, $2); }
      ;

redir_item : GT WORD { $$ = sh_redir_new(0, $2); }
           | GTGT WORD { $$ = sh_redir_new(1, $2); }
           ;

redirects : /* empty */ { $$ = NULL; }
          | redirects1 { $$ = $1; }
          ;

redirects1 : redir_item { $$ = sh_redir_append(NULL, $1); }
           | redirects1 redir_item { $$ = sh_redir_append($1, $2); }
           ;

%%

void sh_error(const char *s) {
    if (sh_lloc.first_line > 0) {
        fprintf(stderr, "sh:%u:%u: %s\n", sh_lloc.first_line, sh_lloc.first_column, s);
    } else {
        fprintf(stderr, "sh: %s\n", s);
    }
}

