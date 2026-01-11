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

%{
int yycolumn = 1;
#define YY_USER_ACTION \
    sh_lloc.first_line = sh_lloc.last_line = yylineno; \
    sh_lloc.first_column = yycolumn; \
    sh_lloc.last_column = yycolumn + yyleng - 1; \
    yycolumn += yyleng;
%}

%%

[ \t]+            /* ignore whitespace */
#.*               /* ignore comments */
\n                { yycolumn = 1; return SH_NEWLINE; }
";"               return SH_SEMI;
"&&"              return SH_AND;
"||"              return SH_OR;
">"               return SH_GT;
">>"              return SH_GTGT;
"|"               return SH_PIPE;
"cd"              return SH_CD;
"chroot"          return SH_CHROOT;
"exit"            return SH_EXIT;
"set"             return SH_SET;
"yaml"            return SH_YAML;
"history"         return SH_HISTORY;

"@RED"            return SH_CL_RED;
"@GREEN"          return SH_CL_GREEN;
"@YELLOW"         return SH_CL_YELLOW;
"@BLUE"           return SH_CL_BLUE;
"@MAGENTA"        return SH_CL_MAGENTA;
"@CYAN"           return SH_CL_CYAN;
"@RESET"          return SH_CL_RESET;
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
                    return sh_token_word(sh_text);
                  }
[^ \t\n;>|&]+     return sh_token_word(sh_text);
.                 return sh_text[0];

%%
