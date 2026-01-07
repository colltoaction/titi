%{
#define _POSIX_C_SOURCE 200809L
#include "l_util.h"
%}

%option noyywrap yylineno prefix="l_" noinput nounput

%%

"("               { return l_token_char('('); }
")"               { return l_token_char(')'); }
\"([^\"\\]|\\.)*\" { return l_token_str(l_text, l_leng); }
"NIL"             { return l_token_nil(); }
[^() \t\n\r]+     { return l_token_atom(l_text); }
[ \t\n\r]+        { /* ignore */ }
.                 { return l_text[0]; }

%%
