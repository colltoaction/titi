%{
#define _POSIX_C_SOURCE 200809L
#include "sh_util.h"
#include "parser_sh.h"
%}

%option noyywrap yylineno prefix="sh_" noinput nounput

%%

[ \t]+            /* ignore whitespace */
\n                return SH_NEWLINE;
"cd"              return SH_CD;
"chroot"          return SH_CHROOT;
"exit"            return SH_EXIT;
[^ \t\n]+         return sh_token_word(sh_text);
.                 return sh_text[0];

%%
