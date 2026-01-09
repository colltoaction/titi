%{
#define _POSIX_C_SOURCE 200809L
#include "sh_util.h"
#include "parser_sh.h"
#include "util.h"

// We need to handle quotes. Since we don't have a complex state machine here,
// we can use start conditions or just regex for quoted strings.
// A simple quoted string regex: \"([^"\\]|\\.)*\"
%}

%option noyywrap yylineno prefix="sh_" noinput nounput

%%

[ \t]+            /* ignore whitespace */
#.*               /* ignore comments */
\n                return SH_NEWLINE;
";"               return SH_SH_SEMI;
"&&"              return SH_SH_AND;
"||"              return SH_SH_OR;
">"               return SH_SH_GT;
">>"              return SH_SH_GTGT;
"|"               return SH_SH_PIPE;
"cd"              return SH_CD;
"chroot"          return SH_CHROOT;
"exit"            return SH_EXIT;
\"([^"\\]|\\.)*\" {
                    char *s = u_unquote(sh_text, sh_leng);
                    int t = sh_token_word(s);
                    free(s);
                    return t;
                  }
\'([^'\\]|\\.)*\' {
                    char *s = u_unquote(sh_text, sh_leng);
                    int t = sh_token_word(s);
                    free(s);
                    return t;
                  }
\$[a-zA-Z_][a-zA-Z0-9_]* {
                    char *val = getenv(sh_text + 1);
                    if (!val) val = "";
                    int t = sh_token_word(val);
                    return t;
                  }
[^ \t\n;>|&]+     return sh_token_word(sh_text);
.                 return sh_text[0];

%%
