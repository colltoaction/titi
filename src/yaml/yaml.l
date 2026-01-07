%{
#define _POSIX_C_SOURCE 200809L
#include <string.h>
#include "node.h"
#include "parser_y.h"
#include "y_util.h"

extern Y_STYPE y_lval;

// Removed local state and helpers in favor of y_util.c/h
// (y_indent_stack, y_process_indent etc)

#define YY_DECL int real_y_lex(void)
#define YY_USER_INIT { BEGIN(BOL); }
%}

%option noyywrap yylineno prefix="y_" noinput nounput
%x BOL FLOW
NEWLINE     \n|\r\n|\r
SEP         [ \t\n\r,\[\]\{\}]

%%

%{
#undef yylex
%}

<BOL>"%"[^\n\r]* { y_lval.str = strdup(yytext); BEGIN(INITIAL); return Y_DIRECTIVE; }
<BOL>[ \t]*("#"[^\n\r]*)? { 
    if (strchr(yytext, '#')) { BEGIN(INITIAL); yyless(strchr(yytext, '#') - yytext); y_cur_col -= yyleng; }
    else {
        int indent = 0;
        for (int i = 0; i < yyleng; i++) indent += (yytext[i] == '\t') ? 8 - (indent % 8) : 1;
        BEGIN(INITIAL);
        int tok = y_process_indent(indent);
        if (tok) return tok;
    }
}
<BOL>{NEWLINE} { y_cur_col = 0; return Y_NEWLINE; }
<BOL><<EOF>>   { while (y_indent_level > 0) { y_indent_level--; y_enqueue(Y_DEDENT); } if (y_q_head < y_q_tail) return y_dequeue(); return 0; }
<BOL>.         { 
    y_cur_col -= yyleng;
    yyless(0); 
    BEGIN(INITIAL); 
    int tok = y_process_indent(0);
    if (tok) return tok;
}

<INITIAL>"%"[^\n\r]* { y_lval.str = strdup(yytext); return Y_DIRECTIVE; }

<INITIAL,FLOW>"---"/({SEP}|$) { while(y_indent_level > 0) { y_indent_level--; y_enqueue(Y_DEDENT); } return Y_DOC_START; }
<INITIAL,FLOW>"..."/({SEP}|$) { while(y_indent_level > 0) { y_indent_level--; y_enqueue(Y_DEDENT); } return Y_DOC_END; }
<INITIAL>"-"/({SEP}|$)        { int t = y_process_indent(y_cur_col - yyleng); if (t) { next_tok = Y_SEQ_ENTRY; return t; } return Y_SEQ_ENTRY; }
<INITIAL>"?"/({SEP}|$)        { int t = y_process_indent(y_cur_col - yyleng); if (t) { next_tok = Y_MAP_KEY; return t; } return Y_MAP_KEY; }
<FLOW>","                                  { return Y_COMMA; }
<INITIAL,FLOW>"["                          { y_flow_level++; BEGIN(FLOW); return Y_LBRACKET; }
<FLOW>"]"                          { if (y_flow_level > 0 && --y_flow_level == 0) BEGIN(INITIAL); return Y_RBRACKET; }
<INITIAL,FLOW>"{"                          { y_flow_level++; BEGIN(FLOW); return Y_LBRACE; }
<FLOW>"}"                          { if (y_flow_level > 0 && --y_flow_level == 0) BEGIN(INITIAL); return Y_RBRACE; }
<INITIAL,FLOW>":"/([ \t\n\r]|$)            { return Y_COLON; }

<INITIAL,FLOW>"&"([^ \t\n\r,\[\]\{\}:]|":"[^ \t\n\r,\[\]\{\}])+           { y_lval.str = strdup(yytext+1); return Y_ANCHOR; }
<INITIAL,FLOW>"*"([^ \t\n\r,\[\]\{\}:]|":"[^ \t\n\r,\[\]\{\}])+           { y_lval.str = strdup(yytext+1); return Y_ALIAS; }
<INITIAL,FLOW>"!"[^ \t\n\r,\[\]\{\}:]*           { y_lval.str = strdup(yytext+1); return Y_TAG; }

<INITIAL,FLOW>\"([^\"\\]|\\(.|\n|\r))*\"           { y_lval.str = strndup(yytext+1, yyleng-2); return Y_DQUOTE_STRING; }
<INITIAL,FLOW>\'([^']|'')*\'                   { y_lval.str = strndup(yytext+1, yyleng-2); return Y_SQUOTE_STRING; }

<INITIAL>("-"|"?"|":")[^ \t\n\r]([^ \t\n\r:!#&*\[\]\{\},\x22\x27]|":"[^ \t\n\r]|[ \t])* {
    y_lval.str = strdup(yytext); return Y_PLAIN_SCALAR;
}

<INITIAL>[^ \t\n\r\-\?:\[\{\}!#&*|>\x22\x27%@\x60]([^ \t\n\r:!#&*\[\]\{\},\x22\x27]|":"[^ \t\n\r]|[ \t])* {
    y_lval.str = strdup(yytext); return Y_PLAIN_SCALAR;
}

<FLOW>("-"|"?"|":")[^ \t\n\r,\[\]\{\}]([^ \t\n\r,\[\]\{\}:]|":"[^ \t\n\r,\[\]\{\}])* {
    y_lval.str = strdup(yytext); return Y_PLAIN_SCALAR;
}

<FLOW>[^ \t\n\r\-\?:,\[\]\{\}!#&*|>\x22\x27%@\x60]([^ \t\n\r,\[\]\{\}:]|":"[^ \t\n\r,\[\]\{\}])* {
    y_lval.str = strdup(yytext); return Y_PLAIN_SCALAR;
}

<INITIAL>"|"[0-9\+\-]*[ \t]* { y_lval.str = strdup(yytext); return Y_LITERAL; }
<INITIAL>">"[0-9\+\-]*[ \t]* { y_lval.str = strdup(yytext); return Y_FOLDED; }

<INITIAL,FLOW>"#"[^\n\r]*                  { /* ignore */ }
<INITIAL>{NEWLINE}                         { 
    y_cur_col = 0;
    BEGIN(BOL);
    return Y_NEWLINE;
}
<FLOW>{NEWLINE}                            { y_cur_col = 0; }
[ \t]+                                     { /* whitespace */ }
.                                          { return yytext[0]; }
<<EOF>>                                    { while (y_indent_level > 0) { y_indent_level--; y_enqueue(Y_DEDENT); } if (y_q_head < y_q_tail) return y_dequeue(); return 0; }


%%
#undef yylex

