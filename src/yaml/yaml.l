%{
#define _POSIX_C_SOURCE 200809L
#include <string.h>
#include "node.h"
#include "parser_y.h"
#include "yaml_util.h"

extern Y_STYPE y_lval;

// Removed local state and helpers in favor of y_util.c/h

#define YY_DECL int real_y_lex(void)
#define YY_USER_INIT { BEGIN(BOL); }
#define y_pushback_all() yyless(0)
%}

%option noyywrap yylineno prefix="y_" noinput nounput reject
%x BOL FLOW
NEWLINE     \n|\r\n|\r
SEP         [ \t\n\r,\[\]\{\}]

%%


<BOL>"%"[^\n\r]*            BEGIN(INITIAL); y_directive(yytext)
<BOL>[ \t]*("#"[^\n\r]*)?     { if (strchr(yytext, '#')) { yyless(strchr(yytext, '#') - yytext); y_cur_col -= yyleng; BEGIN(INITIAL); } else { BEGIN(INITIAL); y_bol_indent(yytext, yyleng); } }
<BOL>{NEWLINE}                y_reset_col(); return Y_NEWLINE;
<BOL><<EOF>>                  y_handle_eof()
<BOL>.                         y_pushback_all(); BEGIN(INITIAL); y_bol_node()

<INITIAL>"%"[^\n\r]*          y_directive(yytext)

<INITIAL,FLOW>"---"/({SEP}|$)  { y_last_was_complex=0; return y_doc_start(); }
<INITIAL,FLOW>"..."/({SEP}|$)  { y_last_was_complex=0; return y_doc_end(); }
<INITIAL>"-"/({SEP}|$)         { y_last_was_complex=0; return y_seq_entry(yyleng); }
<INITIAL>"?"/({SEP}|$)         { y_last_was_complex=0; return y_map_key(yyleng); }
<FLOW>","                      { y_last_was_complex=0; return Y_COMMA; }
<INITIAL,FLOW>"["              { y_last_was_complex=0; y_flow_start(Y_LBRACKET); BEGIN(FLOW); return Y_LBRACKET; }
<FLOW>"]"                      { y_last_was_complex=1; y_flow_end(Y_RBRACKET); if(y_flow_level==0) BEGIN(INITIAL); return Y_RBRACKET; }
<INITIAL,FLOW>"{"              { y_last_was_complex=0; y_flow_start(Y_LBRACE); BEGIN(FLOW); return Y_LBRACE; }
<FLOW>"}"                      { y_last_was_complex=1; y_flow_end(Y_RBRACE); if(y_flow_level==0) BEGIN(INITIAL); return Y_RBRACE; }
<INITIAL,FLOW>":"/[ \t\n\r]    { y_last_was_complex=0; return Y_COLON; }
<INITIAL,FLOW>":"              { if (y_flow_level > 0 && y_last_was_complex) { y_last_was_complex=0; return Y_COLON; } REJECT; }

<INITIAL,FLOW>"&"([^ \t\n\r,\[\]\{\}:]|":"[^ \t\n\r,\[\]\{\}])+ { y_last_was_complex=0; return y_anchor(yytext); }
<INITIAL,FLOW>"*"([^ \t\n\r,\[\]\{\}:]|":"[^ \t\n\r,\[\]\{\}])+ { y_last_was_complex=0; return y_alias(yytext); }
<INITIAL,FLOW>"!"[^ \t\n\r,\[\]\{\}:]* { y_last_was_complex=0; return y_tag(yytext); }

<INITIAL,FLOW>\"([^\"\\]|\\(.|\n|\r))*\" { y_last_was_complex=1; return y_dquote(yytext, yyleng); }
<INITIAL,FLOW>\'([^']|'')*\'      { y_last_was_complex=1; return y_squote(yytext, yyleng); }

<INITIAL>("-"|"?"|":")[^ \t\n\r]([^ \t\n\r:!#&*\[\]\{\},\x22\x27]|":"[^ \t\n\r]|[ \t])* {
    if (y_is_doc_marker(yytext)) REJECT;
    y_last_was_complex=0;
    return y_plain(yytext);
}
<INITIAL>[^ \t\n\r\-\?:\[\{\}!#&*|>\x22\x27%@\x60]([^ \t\n\r:!#&*\[\]\{\},\x22\x27]|":"[^ \t\n\r]|[ \t])* {
    if (y_is_doc_marker(yytext)) REJECT;
    y_last_was_complex=0;
    return y_plain(yytext);
}

<FLOW>("-"|"?"|":")[^ \t\n\r,\[\]\{\}]([^ \t\n\r,\[\]\{\}:]|":"[^ \t\n\r,\[\]\{\}])* { y_last_was_complex=0; return y_plain(yytext); }
<FLOW>[^ \t\n\r\-\?:,\[\]\{\}!#&*|>\x22\x27%@\x60]([^ \t\n\r,\[\]\{\}:]|":"[^ \t\n\r,\[\]\{\}])* { y_last_was_complex=0; return y_plain(yytext); }

<INITIAL>"|"[0-9\+\-]*[ \t]*  { y_last_was_complex=0; return y_literal(yytext); }
<INITIAL>">"[0-9\+\-]*[ \t]*  { y_last_was_complex=0; return y_folded(yytext); }

<INITIAL,FLOW>"#"[^\n\r]*     /* ignore */
<INITIAL>{NEWLINE}            { y_reset_col(); BEGIN(BOL); return Y_NEWLINE; }
<FLOW>{NEWLINE}               { y_reset_col(); }

[ \t]+                        /* whitespace */
.                             return yytext[0];
<<EOF>>                       y_handle_eof()

[ \t]+                        /* whitespace */
.                             return yytext[0];
<<EOF>>                       y_handle_eof()
%%
#undef yylex

