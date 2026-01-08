%{
/* YAML Lexer - Refined for LALR(1) compatibility */
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "parser.h"
#include "titi.h"

extern YYSTYPE yylval;
int indent_stack[100] = {0}, indent_level = 0, flow_level = 0;
int token_queue[1024], q_head = 0, q_tail = 0;
int cur_col = 0;
void enqueue(int t) { if (q_tail < 1024) token_queue[q_tail++] = t; }
int dequeue() { return (q_head < q_tail) ? token_queue[q_head++] : 0; }

int process_indent(int indent) {
    if (flow_level > 0) return 0;
    if (indent > indent_stack[indent_level]) {
        indent_stack[++indent_level] = indent;
        return INDENT;
    }
    int d = 0;
    while (indent < indent_stack[indent_level] && indent_level > 0) {
        indent_level--; enqueue(DEDENT); d = 1;
    }
    return d ? dequeue() : 0;
}

int real_yylex();
int next_tok = -1;
const char* tok_name(int tok);

int yylex(void) {
    int ret;
    if (next_tok != -1) { ret = next_tok; next_tok = -1; return ret; }
    ret = (q_head < q_tail) ? dequeue() : real_yylex();
    return ret;
}

const char* tok_name(int tok) {
    switch(tok) {
        case DOC_START: return "DOC_START"; case DOC_END: return "DOC_END";
        case LBRACKET: return "LBRACKET"; case RBRACKET: return "RBRACKET";
        case LBRACE: return "LBRACE"; case RBRACE: return "RBRACE";
        case COMMA: return "COMMA"; case SEQ_ENTRY: return "SEQ_ENTRY";
        case MAP_KEY: return "MAP_KEY"; case COLON: return "COLON";
        case NEWLINE: return "NEWLINE"; case INDENT: return "INDENT";
        case DEDENT: return "DEDENT"; case NEWLINE_DEDENT: return "NEWLINE_DEDENT";
        case NEWLINE_INDENT: return "NEWLINE_INDENT"; case ANCHOR: return "ANCHOR";
        case ALIAS: return "ALIAS"; case TAG: return "TAG";
        case PLAIN_SCALAR: return "PLAIN_SCALAR"; case DQUOTE_STRING: return "DQUOTE_STRING";
        case SQUOTE_STRING: return "SQUOTE_STRING"; case LITERAL: return "LITERAL";
        case FOLDED: return "FOLDED"; case LITERAL_CONTENT: return "LITERAL_CONTENT";
        case 0: return "EOF";
        default: return "CHAR";
    }
}
#define YY_DECL int real_yylex(void)
#define YY_USER_ACTION cur_col += yyleng;
#define YY_USER_INIT { BEGIN(BOL); }
%}

%option noyywrap yylineno
%x BOL FLOW
NEWLINE     \n|\r\n|\r
SEP         [ \t\n\r,\[\]\{\}]

%%

%{
#undef yylex
%}

<BOL>[ \t]*("#"[^\n\r]*)? { 
    if (strchr(yytext, '#')) { BEGIN(INITIAL); yyless(strchr(yytext, '#') - yytext); }
    else {
        int indent = 0;
        for (int i = 0; i < yyleng; i++) indent += (yytext[i] == '\t') ? 8 - (indent % 8) : 1;
        BEGIN(INITIAL);
        int tok = process_indent(indent);
        if (tok) return tok;
    }
}
<BOL>{NEWLINE} { cur_col = 0; return NEWLINE; }
<BOL>"%"[^\n]* { yylval.str = strdup(yytext); return DIRECTIVE; }
<BOL><<EOF>>   { while (indent_level > 0) { indent_level--; enqueue(DEDENT); } if (q_head < q_tail) return dequeue(); return 0; }
<BOL>.         { 
    yyless(0); 
    BEGIN(INITIAL); 
    int tok = process_indent(0);
    if (tok) return tok;
}

<INITIAL>"%"[^\n]* { yylval.str = strdup(yytext); return DIRECTIVE; }

<INITIAL,FLOW>"---"/({SEP}|$) { while(indent_level > 0) { indent_level--; enqueue(DEDENT); } return DOC_START; }
<INITIAL,FLOW>"..."/({SEP}|$) { while(indent_level > 0) { indent_level--; enqueue(DEDENT); } return DOC_END; }
<INITIAL>"-"/({SEP}|$)        { int t = process_indent(cur_col - yyleng); if (t) { next_tok = SEQ_ENTRY; return t; } return SEQ_ENTRY; }
<INITIAL>"?"/({SEP}|$)        { int t = process_indent(cur_col - yyleng); if (t) { next_tok = MAP_KEY; return t; } return MAP_KEY; }
<INITIAL,FLOW>","                                  { return COMMA; }
<INITIAL,FLOW>"["                          { flow_level++; BEGIN(FLOW); return LBRACKET; }
<INITIAL,FLOW>"]"                          { if (flow_level > 0 && --flow_level == 0) BEGIN(INITIAL); return RBRACKET; }
<INITIAL,FLOW>"{"                          { flow_level++; BEGIN(FLOW); return LBRACE; }
<INITIAL,FLOW>"}"                          { if (flow_level > 0 && --flow_level == 0) BEGIN(INITIAL); return RBRACE; }
<INITIAL,FLOW>":"/([ \t\n\r]|$)            { return COLON; }

<INITIAL,FLOW>"&"[^ \t\n\r,\[\]\{\}]+           { yylval.str = strdup(yytext+1); return ANCHOR; }
<INITIAL,FLOW>"*"[^ \t\n\r,\[\]\{\}]+           { yylval.str = strdup(yytext+1); return ALIAS; }
<INITIAL,FLOW>"!"[^ \t\n\r,\[\]\{\}]*           { yylval.str = strdup(yytext+1); return TAG; }

<INITIAL,FLOW>\"([^\"\\]|\\(.|\n|\r))*\"           { yylval.str = strndup(yytext+1, yyleng-2); return DQUOTE_STRING; }
<INITIAL,FLOW>\'([^']|'')*\'                   { yylval.str = strndup(yytext+1, yyleng-2); return SQUOTE_STRING; }

<INITIAL,FLOW>[^ \t\n\r\-\?:,\[\]\{\}!#&*|>\x22\x27%@\x60]([^ \t\n\r,\[\]\{\}:]|":"[^ \t\n\r,\[\]\{\}])*(:[^ \t\n\r,\[\]\{\}:]+)* {
    yylval.str = strdup(yytext); return PLAIN_SCALAR;
}

<INITIAL>"|"[0-9\+\-]*[ \t]* { yylval.str = strdup(yytext); return LITERAL; }
<INITIAL>">"[0-9\+\-]*[ \t]* { yylval.str = strdup(yytext); return FOLDED; }

<INITIAL,FLOW>"#"[^\n\r]*                  { /* ignore */ }
<INITIAL>{NEWLINE}                         { cur_col = 0; BEGIN(BOL); return NEWLINE; }
<FLOW>{NEWLINE}                            { cur_col = 0; }
[ \t]+                                     { /* whitespace */ }
.                                          { return yytext[0]; }
<<EOF>>                                    { while (indent_level > 0) { indent_level--; enqueue(DEDENT); } if (q_head < q_tail) return dequeue(); return 0; }

%%
#undef yylex
