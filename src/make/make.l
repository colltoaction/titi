%{
#define _POSIX_C_SOURCE 200809L
#include "m_util.h"
#include "parser_m.h"
%}

%option noyywrap yylineno prefix="m_" noinput nounput

%%

^[ \t]*#.*        /* ignore comments */
^[A-Za-z0-9._/-]+/[ \t]*= return m_token_var(m_text, m_leng);
^[A-Za-z0-9._/-]+/[ \t]*: return m_token_target(m_text, m_leng);
^\t.*             return m_token_cmd(m_text);
[A-Za-z0-9._/-]+  return m_token_word(m_text);
\n                return m_token_newline();
":"               return m_token_char(M_COLON);
"="               return m_token_char(M_ASSIGN);
[ \t]+            /* ignore */
.                 return m_text[0];

%%
