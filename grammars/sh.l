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
\n                return SH_NEWLINE;
"cd"              return SH_CD;
"exit"            return SH_EXIT;
\"([^"\\]|\\.)*\" {
                    // Remove quotes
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
[^ \t\n]+         return sh_token_word(sh_text);
.                 return sh_text[0];

%%
