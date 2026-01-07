/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_M_M_PARSER_H_INCLUDED
# define YY_M_M_PARSER_H_INCLUDED
/* Debug traces.  */
#ifndef M_DEBUG
# if defined YYDEBUG
#if YYDEBUG
#   define M_DEBUG 1
#  else
#   define M_DEBUG 0
#  endif
# else /* ! defined YYDEBUG */
#  define M_DEBUG 0
# endif /* ! defined YYDEBUG */
#endif  /* ! defined M_DEBUG */
#if M_DEBUG
extern int m_debug;
#endif

/* Token kinds.  */
#ifndef M_TOKENTYPE
# define M_TOKENTYPE
  enum m_tokentype
  {
    M_M_EMPTY = -2,
    M_YYEOF = 0,                   /* "end of file"  */
    M_M_error = 256,               /* error  */
    M_M_UNDEF = 257,               /* "invalid token"  */
    M_VAR = 258,                   /* VAR  */
    M_ASSIGN = 259,                /* ASSIGN  */
    M_TARGET = 260,                /* TARGET  */
    M_COLON = 261,                 /* COLON  */
    M_CMD = 262,                   /* CMD  */
    M_NEWLINE = 263                /* NEWLINE  */
  };
  typedef enum m_tokentype m_token_kind_t;
#endif

/* Value type.  */
#if ! defined M_STYPE && ! defined M_STYPE_IS_DECLARED
typedef union NodeUnion M_STYPE;
# define M_STYPE_IS_TRIVIAL 1
# define M_STYPE_IS_DECLARED 1
#endif


extern M_STYPE m_lval;


int m_parse (void);


#endif /* !YY_M_M_PARSER_H_INCLUDED  */
