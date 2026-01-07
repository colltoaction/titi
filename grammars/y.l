%{
#include "node.h"
#include "parser_yy.h"
#include "y_util.h"
%}

%option noyywrap yylineno prefix="yy" noinput nounput
%x SECTION ACTION

%%

"%{"[^{]*"%}"       return Y_PROLOGUE;
"%token"            return Y_TOKEN_DECL;
"%type"             return Y_TYPE_DECL;
"%start"            return Y_START_DECL;
"%left"             return Y_LEFT_DECL;
"%right"            return Y_RIGHT_DECL;
"%nonassoc"         return Y_NONASSOC_DECL;
"%define"           return Y_DEFINE_DECL;

"%%"                BEGIN(SECTION); return Y_BOUNDARY;

<INITIAL,SECTION>[a-zA-Z_][a-zA-Z0-9_]* yylval.str = strdup(yytext); return Y_ID;
<INITIAL,SECTION>"<"[a-zA-Z_][a-zA-Z0-9_]*">" yylval.str = strndup(yytext+1, strlen(yytext)-2); return Y_TAG;
<INITIAL,SECTION>":" return Y_COLON;
<INITIAL,SECTION>"|" return Y_PIPE;
<INITIAL,SECTION>";" return Y_SEMI;
<INITIAL,SECTION>"{" BEGIN(ACTION); return Y_LBRACE;

<ACTION>[^}]*       yylval.str = strdup(yytext); return Y_CODE;
<ACTION>"}"         BEGIN(SECTION); return Y_RBRACE;

[ \t\n\r]+          /* skip */
"/*"[^*]*"*/"       /* skip */
"//"[^\n]*          /* skip */

.                   return yytext[0];

%%
