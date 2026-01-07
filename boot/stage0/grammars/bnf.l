%{
#define _POSIX_C_SOURCE 200809L
#include <string.h>
#include <ctype.h>
#include "node.h"
#include "parser_b.h"
#include "bnf_util.h"

extern B_STYPE b_lval;
%}

%option noyywrap yylineno prefix="b_" noinput nounput

%%

[ \t]+          /* ignore whitespace */
\n|\r\n|\r      return B_EOL;

"::="           return B_ASSIGN;
"|"             return B_BAR;
"<"             return B_LT;
">"             return B_GT;

\"([^\"\\]|\\.)*\"  return b_token_str(yytext, yyleng);
\'([^\'\\]|\\.)*\'  return b_token_str(yytext, yyleng);

[a-zA-Z0-9_\-]+  { b_lval.str = strdup(yytext); return B_NAME; }

.               return yytext[0];

%%
