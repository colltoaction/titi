%{
#include <stdio.h>
#include <string.h>
#include "parser_r.h"
#include "node.h"

// Define Y_RUN_LVAL to match the union in run.y if needed,
// but usually we rely on the generated header.
// However, since we are using reentrant parser or similar, we should check `y.y`.
// Here we assume standard flex/bison setup.
// We need to define YYSTYPE if not already.
// But wait, we usually include "parser_r.h" which is generated from run.y.

// Helper to copy string
void r_copy_str(char **dest, const char *src) {
    *dest = strdup(src);
}
%}

%option noyywrap
%option prefix="r_"

%%

[ \t\r\n]+          ; /* Skip whitespace */
"#".*               ; /* Skip comments */

"name"              { return R_NAME; }
"boot"              { return R_BOOT; }
"supercompile"      { return R_SUPERCOMPILE; }
"run"               { return R_RUN; }
"tag"               { return R_TAG; }
"left"              { return R_LEFT; }
"right"             { return R_RIGHT; }
"obj"               { return R_OBJ; }
"mor"               { return R_MOR; }
"dom"               { return R_DOM; }
"cod"               { return R_COD; }
"category"          { return R_CATEGORY; }
"monoid"            { return R_MONOID; }
"unit"              { return R_UNIT; }
"multiplication"    { return R_MULTIPLICATION; }
"diagram"           { return R_DIAGRAM; }
"stage0"            { return R_STAGE0; }
"stage1"            { return R_STAGE1; }
"stage2"            { return R_STAGE2; }

":"                 { return R_COLON; }
"-"                 { return R_DASH; }
"&"                 { return R_AMP; }
"*"                 { return R_STAR; }
"{"                 { return R_LBRACE; }
"}"                 { return R_RBRACE; }
"["                 { return R_LBRACKET; }
"]"                 { return R_RBRACKET; }
","                 { return R_COMMA; }
"o"                 { return R_COMPOSITION; }
"\\otimes"          { return R_TENSOR_OP; }

\"[^"]*\"           { r_lval.str = strdup(yytext+1); r_lval.str[strlen(r_lval.str)-1] = 0; return R_STRING; }
\'[^']*\'           { r_lval.str = strdup(yytext+1); r_lval.str[strlen(r_lval.str)-1] = 0; return R_STRING; }

[a-zA-Z0-9_]+       { r_lval.str = strdup(yytext); return R_IDENTIFIER; }

.                   { printf("Unexpected character: %s\n", yytext); return R_ERROR; }

%%
