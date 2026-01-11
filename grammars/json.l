%{
#define _POSIX_C_SOURCE 200809L
#include "j_util.h"
%}

%option noyywrap yylineno prefix="j_" noinput nounput

DIGIT  [0-9]
NUMBER -?({DIGIT}+)(\.{DIGIT}+)?([eE][+-]?{DIGIT}+)?
STRING \"([^\"\\\\]|\\\\.|\\\\u[0-9a-fA-F]{4})*\"

%%

"{"               return j_token_char('{');
"}"               return j_token_char('}');
"["               return j_token_char('[');
"]"               return j_token_char(']');
":"               return j_token_char(':');
","               return j_token_char(',');

"true"            return j_token_key(J_TRUE);
"false"           return j_token_key(J_FALSE);
"null"            return j_token_key(J_NIL);

{NUMBER}          return j_token_num(j_text);
{STRING}          return j_token_str(j_text, j_leng);

"//".*              /* ignore single line comment */
"/*"([^*]|(\*+[^*/]))*\*+"/" /* ignore multi line comment */

[ \t\n\r]+        /* ignore whitespace */
.                 return j_text[0];

%%
