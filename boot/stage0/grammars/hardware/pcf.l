%{
/* PCF Lexer - Physical Constraints File for iCE40 FPGAs */
#define _POSIX_C_SOURCE 200809L
%}

%{
#include "pcf.tab.h"
#include <string.h>

int pcf_line = 1;
%}

%option prefix="pcf_"
%option noyywrap
%option nounput
%option noinput

%%

"set_io"            { return SET_IO; }
"--warn-no-port"    { return WARN_NO_PORT; }
"--nowarn"          { return NOWARN; }

[a-zA-Z_][a-zA-Z0-9_]* { 
    pcf_lval.str = strdup(pcf_text); 
    return IDENTIFIER; 
}

[A-Z][0-9]+         { 
    pcf_lval.str = strdup(pcf_text); 
    return ALPHA_PIN; 
}

[0-9]+              { 
    pcf_lval.num = atoi(pcf_text); 
    return NUMBER; 
}

"["                 { return LBRACKET; }
"]"                 { return RBRACKET; }

"#"[^\n]*           { /* comment - ignore */ }

[ \t]+              { /* whitespace - ignore */ }

\n                  { pcf_line++; return NEWLINE; }

.                   { /* ignore unknown characters */ }

%%
