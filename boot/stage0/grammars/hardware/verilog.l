%{
/* Verilog Lexer */
#define _POSIX_C_SOURCE 200809L
#include "verilog.tab.h"
#include <string.h>

int vl_line = 1;
%}

%option prefix="verilog_"
%option noyywrap
%option nounput
%option noinput

%%

"module"      { return MODULE; }
"endmodule"   { return ENDMODULE; }
"input"       { return INPUT; }
"output"      { return OUTPUT; }
"inout"       { return INOUT; }
"wire"        { return WIRE; }
"reg"         { return REG; }
"localparam"  { return LOCALPARAM; }
"parameter"   { return PARAMETER; }
"always"      { return ALWAYS; }
"assign"      { return ASSIGN; }
"initial"     { return INITIAL; }
"begin"       { return KW_BEGIN; }
"end"         { return KW_END; }
"if"          { return KW_IF; }
"else"        { return KW_ELSE; }
"case"        { return KW_CASE; }
"endcase"     { return ENDCASE; }
"default"     { return DEFAULT; }
"posedge"     { return POSEDGE; }
"negedge"     { return NEGEDGE; }

[0-9]+'[hHbBdDoO][0-9a-fA-F_]+ {
    verilog_lval.str = strdup(verilog_text);
    return BASED_NUMBER;
}

[0-9][0-9_]*  { 
    verilog_lval.num = strtol(verilog_text, NULL, 0); 
    return NUMBER; 
}

[a-zA-Z_][a-zA-Z0-9_$]* { 
    verilog_lval.str = strdup(verilog_text); 
    return IDENTIFIER; 
}

"["   { return LBRACKET; }
"]"   { return RBRACKET; }
"("   { return LPAREN; }
")"   { return RPAREN; }
"{"   { return LBRACE; }
"}"   { return RBRACE; }
","   { return COMMA; }
";"   { return SEMI; }
":"   { return COLON; }
"@"   { return AT; }
"."   { return DOT; }
"="   { return EQUALS; }

"<="  { return LE; }
">="  { return GE; }
"=="  { return EQ; }
"!="  { return NEQ; }
"<"   { return LT; }
">"   { return GT; }

"&"   { return AMP; }
"|"   { return PIPE; }
"^"   { return CARET; }
"~"   { return TILDE; }
"+"   { return PLUS; }
"-"   { return MINUS; }
"*"   { return TOK_MULT; }
"/"   { return TOK_DIV; }

"//"[^\n]*    { /* line comment */ }
[ \t\r]+      { /* whitespace */ }
\n            { vl_line++; }

.             { /* ignore bad chars */ }

%%
