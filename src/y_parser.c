/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Substitute the type names.  */
#define YYSTYPE         Y_STYPE
/* Substitute the variable and function names.  */
#define yyparse         y_parse
#define yylex           y_lex
#define yyerror         y_error
#define yydebug         y_debug
#define yynerrs         y_nerrs
#define yylval          y_lval
#define yychar          y_char

/* First part of user prologue.  */
#line 1 "yaml/yaml.y"

#include <string.h>
#include "node.h"
#include "node_ops.h"
#include "node_print.h"
#include "parser_api.h"
#include "y_util.h"

#line 88 "y_parser.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser_y.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_DOC_START = 3,                  /* DOC_START  */
  YYSYMBOL_LBRACKET = 4,                   /* LBRACKET  */
  YYSYMBOL_RBRACKET = 5,                   /* RBRACKET  */
  YYSYMBOL_LBRACE = 6,                     /* LBRACE  */
  YYSYMBOL_RBRACE = 7,                     /* RBRACE  */
  YYSYMBOL_COMMA = 8,                      /* COMMA  */
  YYSYMBOL_SEQ_ENTRY = 9,                  /* SEQ_ENTRY  */
  YYSYMBOL_MAP_KEY = 10,                   /* MAP_KEY  */
  YYSYMBOL_COLON = 11,                     /* COLON  */
  YYSYMBOL_NEWLINE = 12,                   /* NEWLINE  */
  YYSYMBOL_INDENT = 13,                    /* INDENT  */
  YYSYMBOL_DEDENT = 14,                    /* DEDENT  */
  YYSYMBOL_DOC_END = 15,                   /* DOC_END  */
  YYSYMBOL_ANCHOR = 16,                    /* ANCHOR  */
  YYSYMBOL_ALIAS = 17,                     /* ALIAS  */
  YYSYMBOL_TAG = 18,                       /* TAG  */
  YYSYMBOL_PLAIN_SCALAR = 19,              /* PLAIN_SCALAR  */
  YYSYMBOL_DQUOTE_STRING = 20,             /* DQUOTE_STRING  */
  YYSYMBOL_SQUOTE_STRING = 21,             /* SQUOTE_STRING  */
  YYSYMBOL_LITERAL = 22,                   /* LITERAL  */
  YYSYMBOL_FOLDED = 23,                    /* FOLDED  */
  YYSYMBOL_DIRECTIVE = 24,                 /* DIRECTIVE  */
  YYSYMBOL_LOW_PREC = 25,                  /* LOW_PREC  */
  YYSYMBOL_MAP_LIST_END = 26,              /* MAP_LIST_END  */
  YYSYMBOL_YYACCEPT = 27,                  /* $accept  */
  YYSYMBOL_stream = 28,                    /* stream  */
  YYSYMBOL_opt_newlines = 29,              /* opt_newlines  */
  YYSYMBOL_document = 30,                  /* document  */
  YYSYMBOL_directives = 31,                /* directives  */
  YYSYMBOL_node = 32,                      /* node  */
  YYSYMBOL_node_content = 33,              /* node_content  */
  YYSYMBOL_map_list = 34,                  /* map_list  */
  YYSYMBOL_pair = 35,                      /* pair  */
  YYSYMBOL_pair_value = 36,                /* pair_value  */
  YYSYMBOL_atom = 37,                      /* atom  */
  YYSYMBOL_seq_list = 38,                  /* seq_list  */
  YYSYMBOL_seq_entry = 39,                 /* seq_entry  */
  YYSYMBOL_flow_node = 40,                 /* flow_node  */
  YYSYMBOL_plain = 41,                     /* plain  */
  YYSYMBOL_plain_simple = 42,              /* plain_simple  */
  YYSYMBOL_lines_literal = 43,             /* lines_literal  */
  YYSYMBOL_lines_folded = 44,              /* lines_folded  */
  YYSYMBOL_block_line = 45,                /* block_line  */
  YYSYMBOL_block_content = 46,             /* block_content  */
  YYSYMBOL_anchor_text = 47,               /* anchor_text  */
  YYSYMBOL_alias_text = 48,                /* alias_text  */
  YYSYMBOL_tag_text = 49,                  /* tag_text  */
  YYSYMBOL_special_char = 50,              /* special_char  */
  YYSYMBOL_flow_seq_items = 51,            /* flow_seq_items  */
  YYSYMBOL_flow_seq_item = 52,             /* flow_seq_item  */
  YYSYMBOL_flow_map_entries = 53,          /* flow_map_entries  */
  YYSYMBOL_flow_entry = 54,                /* flow_entry  */
  YYSYMBOL_properties = 55,                /* properties  */
  YYSYMBOL_property = 56                   /* property  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined Y_STYPE_IS_TRIVIAL && Y_STYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  2
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   350

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  27
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  30
/* YYNRULES -- Number of rules.  */
#define YYNRULES  97
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  128

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   281


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26
};

#if Y_DEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    32,    32,    33,    34,    35,    36,    38,    38,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      52,    53,    54,    56,    57,    58,    60,    61,    62,    63,
      64,    65,    66,    67,    70,    71,    72,    74,    75,    76,
      77,    79,    80,    82,    84,    85,    86,    88,    89,    90,
      92,    92,    92,    93,    94,    94,    95,    95,    98,   100,
     100,   102,   103,   104,   106,   107,   108,   110,   111,   113,
     113,   113,   113,   113,   115,   116,   117,   119,   119,   120,
     120,   121,   121,   122,   122,   124,   124,   124,   125,   127,
     127,   127,   128,   129,   132,   132,   133,   133
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if Y_DEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "DOC_START",
  "LBRACKET", "RBRACKET", "LBRACE", "RBRACE", "COMMA", "SEQ_ENTRY",
  "MAP_KEY", "COLON", "NEWLINE", "INDENT", "DEDENT", "DOC_END", "ANCHOR",
  "ALIAS", "TAG", "PLAIN_SCALAR", "DQUOTE_STRING", "SQUOTE_STRING",
  "LITERAL", "FOLDED", "DIRECTIVE", "LOW_PREC", "MAP_LIST_END", "$accept",
  "stream", "opt_newlines", "document", "directives", "node",
  "node_content", "map_list", "pair", "pair_value", "atom", "seq_list",
  "seq_entry", "flow_node", "plain", "plain_simple", "lines_literal",
  "lines_folded", "block_line", "block_content", "anchor_text",
  "alias_text", "tag_text", "special_char", "flow_seq_items",
  "flow_seq_item", "flow_map_entries", "flow_entry", "properties",
  "property", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-87)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-27)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -87,    50,   -87,   -87,   -87,   -87,   119,   -87,   -87,    35,
     171,   -87,   291,   -87,   -87,   191,   -87,   -87,   -87,   -87,
     -87,   -87,   331,   331,   -87,    -1,    -6,   -87,   211,   -87,
     -87,     7,   -87,   -87,   -87,    23,    11,   -87,   149,   -87,
     -87,    17,   -87,   -87,    -6,   -87,    24,    13,   -87,   231,
     -87,   271,    -6,   211,     7,   -87,   -87,   -87,   -87,   -87,
     -87,   -87,   -87,   -87,   -87,   -87,    61,   -87,    37,   331,
     -87,   -87,   -87,   -87,   -87,    64,    51,   331,   -87,   -87,
     -87,   -87,   -87,   -87,   -87,   -87,   -87,   311,   -87,    -6,
     211,     7,   -87,   291,   -87,   251,    -6,   211,   271,   -87,
     -87,    16,    22,    33,   331,   331,   -87,   331,   331,   149,
     271,   -87,   -87,   -87,   -87,   -87,   -87,   -87,    55,   331,
      58,   331,    -6,   211,     7,   -87,   -87,   -87
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       2,     7,     1,     5,     6,     4,     0,     3,     7,     0,
       0,     7,     0,     7,     8,     0,    96,    53,    97,    59,
      51,    52,     7,     7,    20,     0,     9,    24,    10,    34,
      26,    11,    44,    43,    50,    58,     7,    94,    15,    57,
      88,     0,    85,    55,     0,    92,    93,     0,    89,    49,
       7,    42,     7,     7,     7,    79,    80,    77,    78,    82,
      83,    84,    81,    74,    75,    76,     0,    69,    31,    61,
      67,    71,    72,    73,    70,     0,    33,    64,     7,    22,
      21,     7,    36,    35,    46,    45,    60,    25,    95,    12,
      13,    14,    56,    87,    54,    91,    47,    48,    39,    41,
      40,     0,     0,     0,     0,    63,    68,     0,    66,    19,
      42,    23,    86,    90,    38,    27,    28,    29,     0,    62,
       0,    65,    16,    17,    18,    37,    30,    32
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -87,   -87,    98,   -87,   -87,    -5,   -21,   -12,   -10,   -86,
      -4,    -7,   -16,   -87,    -9,   -87,   -33,   -29,     9,   -60,
     -87,   -87,   -87,   -87,   -87,   -14,   -87,   -13,   -87,    45
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     6,     7,    25,    44,    27,    28,    29,   100,
      30,    31,    32,    33,    34,    35,    68,    76,    69,    70,
      71,    72,    73,    74,    41,    42,    47,    48,    36,    37
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      45,    26,    78,    53,    40,    81,    46,    50,    54,   106,
      52,    79,   114,    67,    67,    85,    11,   106,    83,    84,
      94,    95,    92,    80,   125,    93,    90,    16,    14,    18,
     115,    91,    77,    89,    14,   -26,   116,    97,    85,     9,
      39,    10,    86,    83,    96,    14,    99,   117,    15,   105,
       2,    16,    17,    18,    19,    20,    21,    22,    23,   106,
      67,   106,     3,   108,     4,     5,   111,   105,    67,   126,
     108,   118,   127,    14,   104,    85,    14,   107,   120,   112,
      83,    88,   113,     0,     0,    45,     0,    83,    40,     0,
       0,    46,     0,    99,     0,    67,    67,   123,    67,    67,
       0,     0,   124,     0,   122,    99,    38,     0,    85,    49,
      67,    51,    67,    83,   119,     0,    77,   121,     0,     0,
      66,    75,     8,     9,     0,    10,     0,     0,    11,    12,
      13,    14,    15,     0,    87,    16,    17,    18,    19,    20,
      21,    22,    23,    24,     0,     0,     0,     0,    98,     0,
     101,   102,   103,     9,     0,    10,     0,     0,    11,    12,
      13,    14,    15,     0,     0,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     9,   109,    10,    43,   110,
       0,    12,    13,     0,    15,     0,     0,    16,    17,    18,
      19,    20,    21,    22,    23,     9,     0,    10,     0,     0,
      11,    12,    13,     0,    15,     0,     0,    16,    17,    18,
      19,    20,    21,    22,    23,     9,     0,    10,     0,     0,
       0,    12,    13,    82,    15,     0,     0,    16,    17,    18,
      19,    20,    21,    22,    23,     9,     0,    10,     0,     0,
       0,    12,    13,    14,    15,     0,     0,    16,    17,    18,
      19,    20,    21,    22,    23,     9,     0,    10,     0,     0,
       0,    12,    13,     0,    15,     0,     0,    16,    17,    18,
      19,    20,    21,    22,    23,     9,     0,    10,     0,     0,
       0,     0,     0,    14,    15,     0,     0,    16,    17,    18,
      19,    20,    21,    22,    23,     9,     0,    10,     0,     0,
       0,     0,     0,     0,    15,     0,     0,    16,    17,    18,
      19,    20,    21,    22,    23,     9,     0,    10,     0,     0,
       0,     0,     0,    14,    15,     0,     0,     0,    17,     0,
      19,    20,    21,    22,    23,    55,    56,    57,    58,    59,
      60,    61,    62,     0,     0,     0,     0,    63,    64,    65,
      19
};

static const yytype_int8 yycheck[] =
{
      10,     6,     3,    15,     9,    11,    10,    12,    15,    69,
      15,    12,    98,    22,    23,    31,     9,    77,    28,    12,
       7,     8,     5,    24,   110,     8,    38,    16,    12,    18,
      14,    38,    23,    38,    12,    11,    14,    49,    54,     4,
       5,     6,    19,    53,    49,    12,    51,    14,    13,    12,
       0,    16,    17,    18,    19,    20,    21,    22,    23,   119,
      69,   121,    12,    12,    14,    15,    87,    12,    77,    14,
      12,   104,    14,    12,    13,    91,    12,    13,   107,    93,
      90,    36,    95,    -1,    -1,    95,    -1,    97,    93,    -1,
      -1,    95,    -1,    98,    -1,   104,   105,   109,   107,   108,
      -1,    -1,   109,    -1,   109,   110,     8,    -1,   124,    11,
     119,    13,   121,   123,   105,    -1,   107,   108,    -1,    -1,
      22,    23,     3,     4,    -1,     6,    -1,    -1,     9,    10,
      11,    12,    13,    -1,    36,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    -1,    -1,    -1,    -1,    50,    -1,
      52,    53,    54,     4,    -1,     6,    -1,    -1,     9,    10,
      11,    12,    13,    -1,    -1,    16,    17,    18,    19,    20,
      21,    22,    23,    -1,    -1,     4,    78,     6,     7,    81,
      -1,    10,    11,    -1,    13,    -1,    -1,    16,    17,    18,
      19,    20,    21,    22,    23,     4,    -1,     6,    -1,    -1,
       9,    10,    11,    -1,    13,    -1,    -1,    16,    17,    18,
      19,    20,    21,    22,    23,     4,    -1,     6,    -1,    -1,
      -1,    10,    11,    12,    13,    -1,    -1,    16,    17,    18,
      19,    20,    21,    22,    23,     4,    -1,     6,    -1,    -1,
      -1,    10,    11,    12,    13,    -1,    -1,    16,    17,    18,
      19,    20,    21,    22,    23,     4,    -1,     6,    -1,    -1,
      -1,    10,    11,    -1,    13,    -1,    -1,    16,    17,    18,
      19,    20,    21,    22,    23,     4,    -1,     6,    -1,    -1,
      -1,    -1,    -1,    12,    13,    -1,    -1,    16,    17,    18,
      19,    20,    21,    22,    23,     4,    -1,     6,    -1,    -1,
      -1,    -1,    -1,    -1,    13,    -1,    -1,    16,    17,    18,
      19,    20,    21,    22,    23,     4,    -1,     6,    -1,    -1,
      -1,    -1,    -1,    12,    13,    -1,    -1,    -1,    17,    -1,
      19,    20,    21,    22,    23,     4,     5,     6,     7,     8,
       9,    10,    11,    -1,    -1,    -1,    -1,    16,    17,    18,
      19
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    28,     0,    12,    14,    15,    29,    30,     3,     4,
       6,     9,    10,    11,    12,    13,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    31,    32,    33,    34,    35,
      37,    38,    39,    40,    41,    42,    55,    56,    29,     5,
      32,    51,    52,     7,    32,    35,    37,    53,    54,    29,
      32,    29,    32,    34,    38,     4,     5,     6,     7,     8,
       9,    10,    11,    16,    17,    18,    29,    41,    43,    45,
      46,    47,    48,    49,    50,    29,    44,    45,     3,    12,
      24,    11,    12,    35,    12,    39,    19,    29,    56,    32,
      34,    38,     5,     8,     7,     8,    32,    34,    29,    32,
      36,    29,    29,    29,    13,    12,    46,    13,    12,    29,
      29,    33,    52,    54,    36,    14,    14,    14,    43,    45,
      44,    45,    32,    34,    38,    36,    14,    14
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    27,    28,    28,    28,    28,    28,    29,    29,    30,
      30,    30,    30,    30,    30,    30,    30,    30,    30,    30,
      31,    31,    31,    32,    32,    32,    33,    33,    33,    33,
      33,    33,    33,    33,    34,    34,    34,    35,    35,    35,
      35,    36,    36,    37,    38,    38,    38,    39,    39,    39,
      40,    40,    40,    40,    40,    40,    40,    40,    41,    42,
      42,    43,    43,    43,    44,    44,    44,    45,    45,    46,
      46,    46,    46,    46,    47,    48,    49,    50,    50,    50,
      50,    50,    50,    50,    50,    51,    51,    51,    52,    53,
      53,    53,    54,    54,    55,    55,    56,    56
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     2,     2,     2,     2,     0,     2,     2,
       2,     2,     4,     4,     4,     3,     5,     5,     5,     4,
       1,     2,     2,     3,     1,     2,     1,     4,     4,     4,
       5,     2,     5,     2,     1,     2,     2,     4,     4,     3,
       3,     1,     0,     1,     1,     2,     2,     3,     3,     2,
       1,     1,     1,     1,     3,     2,     3,     2,     1,     1,
       2,     1,     3,     2,     1,     3,     2,     1,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     2,     1,     1,
       3,     2,     1,     1,     1,     2,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = Y_Y_EMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == Y_Y_EMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use Y_Y_error or Y_Y_UNDEF. */
#define YYERRCODE Y_Y_UNDEF


/* Enable debugging if requested.  */
#if Y_DEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !Y_DEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !Y_DEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = Y_Y_EMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == Y_Y_EMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= Y_YYEOF)
    {
      yychar = Y_YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == Y_Y_error)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = Y_Y_UNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = Y_Y_EMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* stream: %empty  */
#line 32 "yaml/yaml.y"
                     { root = nnew(N_STREAM); (yyval.node) = root; }
#line 1267 "y_parser.c"
    break;

  case 3: /* stream: stream document  */
#line 33 "yaml/yaml.y"
                         { if((yyvsp[0].node)) (yyvsp[-1].node)->children = nappend((yyvsp[-1].node)->children, (yyvsp[0].node)); (yyval.node)=(yyvsp[-1].node); }
#line 1273 "y_parser.c"
    break;

  case 4: /* stream: stream DOC_END  */
#line 34 "yaml/yaml.y"
                        { (yyval.node)=(yyvsp[-1].node); }
#line 1279 "y_parser.c"
    break;

  case 5: /* stream: stream NEWLINE  */
#line 35 "yaml/yaml.y"
                        { (yyval.node)=(yyvsp[-1].node); }
#line 1285 "y_parser.c"
    break;

  case 6: /* stream: stream DEDENT  */
#line 36 "yaml/yaml.y"
                       { (yyval.node)=(yyvsp[-1].node); }
#line 1291 "y_parser.c"
    break;

  case 9: /* document: opt_newlines node  */
#line 40 "yaml/yaml.y"
                             { (yyval.node) = ndoc((yyvsp[0].node), NULL); }
#line 1297 "y_parser.c"
    break;

  case 10: /* document: opt_newlines map_list  */
#line 41 "yaml/yaml.y"
                                 { (yyval.node) = ndoc(nmap((yyvsp[0].list), 0), NULL); }
#line 1303 "y_parser.c"
    break;

  case 11: /* document: opt_newlines seq_list  */
#line 42 "yaml/yaml.y"
                                 { (yyval.node) = ndoc(nseq((yyvsp[0].list), 0), NULL); }
#line 1309 "y_parser.c"
    break;

  case 12: /* document: opt_newlines DOC_START opt_newlines node  */
#line 43 "yaml/yaml.y"
                                                    { (yyval.node) = ndoc((yyvsp[0].node), strdup("---\n")); }
#line 1315 "y_parser.c"
    break;

  case 13: /* document: opt_newlines DOC_START opt_newlines map_list  */
#line 44 "yaml/yaml.y"
                                                        { (yyval.node) = ndoc(nmap((yyvsp[0].list), 0), strdup("---\n")); }
#line 1321 "y_parser.c"
    break;

  case 14: /* document: opt_newlines DOC_START opt_newlines seq_list  */
#line 45 "yaml/yaml.y"
                                                        { (yyval.node) = ndoc(nseq((yyvsp[0].list), 0), strdup("---\n")); }
#line 1327 "y_parser.c"
    break;

  case 15: /* document: opt_newlines DOC_START opt_newlines  */
#line 46 "yaml/yaml.y"
                                               { (yyval.node) = ndoc(nnull(), strdup("---\n")); }
#line 1333 "y_parser.c"
    break;

  case 16: /* document: opt_newlines directives DOC_START opt_newlines node  */
#line 47 "yaml/yaml.y"
                                                               { (yyval.node) = ndoc((yyvsp[0].node), strdup("---\n")); }
#line 1339 "y_parser.c"
    break;

  case 17: /* document: opt_newlines directives DOC_START opt_newlines map_list  */
#line 48 "yaml/yaml.y"
                                                                   { (yyval.node) = ndoc(nmap((yyvsp[0].list), 0), strdup("---\n")); }
#line 1345 "y_parser.c"
    break;

  case 18: /* document: opt_newlines directives DOC_START opt_newlines seq_list  */
#line 49 "yaml/yaml.y"
                                                                   { (yyval.node) = ndoc(nseq((yyvsp[0].list), 0), strdup("---\n")); }
#line 1351 "y_parser.c"
    break;

  case 19: /* document: opt_newlines directives DOC_START opt_newlines  */
#line 50 "yaml/yaml.y"
                                                          { (yyval.node) = ndoc(nnull(), strdup("---\n")); }
#line 1357 "y_parser.c"
    break;

  case 20: /* directives: DIRECTIVE  */
#line 52 "yaml/yaml.y"
                       { (yyval.str) = y_directive_create((yyvsp[0].str)); }
#line 1363 "y_parser.c"
    break;

  case 21: /* directives: directives DIRECTIVE  */
#line 53 "yaml/yaml.y"
                                  { (yyval.str) = y_directive_append((yyvsp[-1].str), (yyvsp[0].str)); }
#line 1369 "y_parser.c"
    break;

  case 22: /* directives: directives NEWLINE  */
#line 54 "yaml/yaml.y"
                                { (yyval.str) = (yyvsp[-1].str); }
#line 1375 "y_parser.c"
    break;

  case 23: /* node: properties opt_newlines node_content  */
#line 56 "yaml/yaml.y"
                                            { (yyval.node) = napply((yyvsp[0].node), (yyvsp[-2].node)); }
#line 1381 "y_parser.c"
    break;

  case 24: /* node: node_content  */
#line 57 "yaml/yaml.y"
                    { (yyval.node) = (yyvsp[0].node); }
#line 1387 "y_parser.c"
    break;

  case 25: /* node: properties opt_newlines  */
#line 58 "yaml/yaml.y"
                               { (yyval.node) = napply(NULL, (yyvsp[-1].node)); }
#line 1393 "y_parser.c"
    break;

  case 27: /* node_content: INDENT node opt_newlines DEDENT  */
#line 61 "yaml/yaml.y"
                                                      { (yyval.node) = (yyvsp[-2].node); }
#line 1399 "y_parser.c"
    break;

  case 28: /* node_content: INDENT map_list opt_newlines DEDENT  */
#line 62 "yaml/yaml.y"
                                                      { (yyval.node) = nmap((yyvsp[-2].list), 0); }
#line 1405 "y_parser.c"
    break;

  case 29: /* node_content: INDENT seq_list opt_newlines DEDENT  */
#line 63 "yaml/yaml.y"
                                                      { (yyval.node) = nseq((yyvsp[-2].list), 0); }
#line 1411 "y_parser.c"
    break;

  case 30: /* node_content: LITERAL opt_newlines INDENT lines_literal DEDENT  */
#line 64 "yaml/yaml.y"
                                                        { (yyval.node) = nscalar((yyvsp[-1].str), '|'); }
#line 1417 "y_parser.c"
    break;

  case 31: /* node_content: LITERAL lines_literal  */
#line 65 "yaml/yaml.y"
                                         { (yyval.node) = nscalar((yyvsp[0].str), '|'); }
#line 1423 "y_parser.c"
    break;

  case 32: /* node_content: FOLDED opt_newlines INDENT lines_folded DEDENT  */
#line 66 "yaml/yaml.y"
                                                        { (yyval.node) = nscalar((yyvsp[-1].str), '>'); }
#line 1429 "y_parser.c"
    break;

  case 33: /* node_content: FOLDED lines_folded  */
#line 67 "yaml/yaml.y"
                                         { (yyval.node) = nscalar((yyvsp[0].str), '>'); }
#line 1435 "y_parser.c"
    break;

  case 34: /* map_list: pair  */
#line 70 "yaml/yaml.y"
                { (yyval.list) = (yyvsp[0].list); }
#line 1441 "y_parser.c"
    break;

  case 35: /* map_list: map_list pair  */
#line 71 "yaml/yaml.y"
                         { (yyval.list) = nconcat((yyvsp[-1].list), (yyvsp[0].list)); }
#line 1447 "y_parser.c"
    break;

  case 36: /* map_list: map_list NEWLINE  */
#line 72 "yaml/yaml.y"
                                               { (yyval.list) = (yyvsp[-1].list); }
#line 1453 "y_parser.c"
    break;

  case 37: /* pair: node COLON opt_newlines pair_value  */
#line 74 "yaml/yaml.y"
                                          { (yyval.list) = nappend(nappend(NULL, (yyvsp[-3].node)), (yyvsp[0].node)); }
#line 1459 "y_parser.c"
    break;

  case 38: /* pair: MAP_KEY node opt_newlines pair_value  */
#line 75 "yaml/yaml.y"
                                            { (yyval.list) = nappend(nappend(NULL, (yyvsp[-2].node)), (yyvsp[0].node)); }
#line 1465 "y_parser.c"
    break;

  case 39: /* pair: MAP_KEY node opt_newlines  */
#line 76 "yaml/yaml.y"
                                 { (yyval.list) = nappend(nappend(NULL, (yyvsp[-1].node)), nnull()); }
#line 1471 "y_parser.c"
    break;

  case 40: /* pair: COLON opt_newlines pair_value  */
#line 77 "yaml/yaml.y"
                                     { (yyval.list) = nappend(nappend(NULL, nnull()), (yyvsp[0].node)); }
#line 1477 "y_parser.c"
    break;

  case 41: /* pair_value: node  */
#line 79 "yaml/yaml.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1483 "y_parser.c"
    break;

  case 42: /* pair_value: %empty  */
#line 80 "yaml/yaml.y"
                                        { (yyval.node) = nnull(); }
#line 1489 "y_parser.c"
    break;

  case 44: /* seq_list: seq_entry  */
#line 84 "yaml/yaml.y"
                     { (yyval.list) = (yyvsp[0].list); }
#line 1495 "y_parser.c"
    break;

  case 45: /* seq_list: seq_list seq_entry  */
#line 85 "yaml/yaml.y"
                              { (yyval.list) = nconcat((yyvsp[-1].list), (yyvsp[0].list)); }
#line 1501 "y_parser.c"
    break;

  case 46: /* seq_list: seq_list NEWLINE  */
#line 86 "yaml/yaml.y"
                                               { (yyval.list) = (yyvsp[-1].list); }
#line 1507 "y_parser.c"
    break;

  case 47: /* seq_entry: SEQ_ENTRY opt_newlines node  */
#line 88 "yaml/yaml.y"
                                        { (yyval.list) = nappend(NULL, (yyvsp[0].node)); }
#line 1513 "y_parser.c"
    break;

  case 48: /* seq_entry: SEQ_ENTRY opt_newlines map_list  */
#line 89 "yaml/yaml.y"
                                            { (yyval.list) = nappend(NULL, nmap((yyvsp[0].list), 0)); }
#line 1519 "y_parser.c"
    break;

  case 49: /* seq_entry: SEQ_ENTRY opt_newlines  */
#line 90 "yaml/yaml.y"
                                   { (yyval.list) = nappend(NULL, nnull()); }
#line 1525 "y_parser.c"
    break;

  case 50: /* flow_node: plain  */
#line 92 "yaml/yaml.y"
                  { (yyval.node) = nscalar((yyvsp[0].str), ':'); }
#line 1531 "y_parser.c"
    break;

  case 51: /* flow_node: DQUOTE_STRING  */
#line 92 "yaml/yaml.y"
                                                             { (yyval.node) = nscalar((yyvsp[0].str), '"'); }
#line 1537 "y_parser.c"
    break;

  case 52: /* flow_node: SQUOTE_STRING  */
#line 92 "yaml/yaml.y"
                                                                                                        { (yyval.node) = nscalar((yyvsp[0].str), '\''); }
#line 1543 "y_parser.c"
    break;

  case 53: /* flow_node: ALIAS  */
#line 93 "yaml/yaml.y"
                  { (yyval.node) = nalias((yyvsp[0].str)); }
#line 1549 "y_parser.c"
    break;

  case 54: /* flow_node: LBRACE flow_map_entries RBRACE  */
#line 94 "yaml/yaml.y"
                                           { (yyval.node) = nmap((yyvsp[-1].list), '{'); }
#line 1555 "y_parser.c"
    break;

  case 55: /* flow_node: LBRACE RBRACE  */
#line 94 "yaml/yaml.y"
                                                                                   { (yyval.node) = nmap(NULL, '{'); }
#line 1561 "y_parser.c"
    break;

  case 56: /* flow_node: LBRACKET flow_seq_items RBRACKET  */
#line 95 "yaml/yaml.y"
                                             { (yyval.node) = nseq((yyvsp[-1].list), '['); }
#line 1567 "y_parser.c"
    break;

  case 57: /* flow_node: LBRACKET RBRACKET  */
#line 95 "yaml/yaml.y"
                                                                                         { (yyval.node) = nseq(NULL, '['); }
#line 1573 "y_parser.c"
    break;

  case 60: /* plain_simple: plain_simple PLAIN_SCALAR  */
#line 100 "yaml/yaml.y"
                                                        { (yyval.str) = jscalar((yyvsp[-1].str), (yyvsp[0].str)); }
#line 1579 "y_parser.c"
    break;

  case 61: /* lines_literal: block_line  */
#line 102 "yaml/yaml.y"
                           { (yyval.str) = (yyvsp[0].str); }
#line 1585 "y_parser.c"
    break;

  case 62: /* lines_literal: lines_literal NEWLINE block_line  */
#line 103 "yaml/yaml.y"
                                                 { (yyval.str) = nlscalar((yyvsp[-2].str), (yyvsp[0].str)); }
#line 1591 "y_parser.c"
    break;

  case 63: /* lines_literal: lines_literal NEWLINE  */
#line 104 "yaml/yaml.y"
                                      { (yyval.str) = nlscalar((yyvsp[-1].str), strdup("")); }
#line 1597 "y_parser.c"
    break;

  case 64: /* lines_folded: block_line  */
#line 106 "yaml/yaml.y"
                          { (yyval.str) = (yyvsp[0].str); }
#line 1603 "y_parser.c"
    break;

  case 65: /* lines_folded: lines_folded NEWLINE block_line  */
#line 107 "yaml/yaml.y"
                                               { (yyval.str) = jscalar((yyvsp[-2].str), (yyvsp[0].str)); }
#line 1609 "y_parser.c"
    break;

  case 66: /* lines_folded: lines_folded NEWLINE  */
#line 108 "yaml/yaml.y"
                                    { (yyval.str) = jscalar((yyvsp[-1].str), strdup("")); }
#line 1615 "y_parser.c"
    break;

  case 67: /* block_line: block_content  */
#line 110 "yaml/yaml.y"
                           { (yyval.str) = (yyvsp[0].str); }
#line 1621 "y_parser.c"
    break;

  case 68: /* block_line: block_line block_content  */
#line 111 "yaml/yaml.y"
                                      { (yyval.str) = jscalar((yyvsp[-1].str), (yyvsp[0].str)); }
#line 1627 "y_parser.c"
    break;

  case 74: /* anchor_text: ANCHOR  */
#line 115 "yaml/yaml.y"
                     { (yyval.str) = y_anchor_str((yyvsp[0].str)); }
#line 1633 "y_parser.c"
    break;

  case 75: /* alias_text: ALIAS  */
#line 116 "yaml/yaml.y"
                   { (yyval.str) = y_alias_str((yyvsp[0].str)); }
#line 1639 "y_parser.c"
    break;

  case 76: /* tag_text: TAG  */
#line 117 "yaml/yaml.y"
               { (yyval.str) = y_tag_str((yyvsp[0].str)); }
#line 1645 "y_parser.c"
    break;

  case 77: /* special_char: LBRACE  */
#line 119 "yaml/yaml.y"
                      { (yyval.str) = y_special_str("{"); }
#line 1651 "y_parser.c"
    break;

  case 78: /* special_char: RBRACE  */
#line 119 "yaml/yaml.y"
                                                            { (yyval.str) = y_special_str("}"); }
#line 1657 "y_parser.c"
    break;

  case 79: /* special_char: LBRACKET  */
#line 120 "yaml/yaml.y"
                        { (yyval.str) = y_special_str("["); }
#line 1663 "y_parser.c"
    break;

  case 80: /* special_char: RBRACKET  */
#line 120 "yaml/yaml.y"
                                                                { (yyval.str) = y_special_str("]"); }
#line 1669 "y_parser.c"
    break;

  case 81: /* special_char: COLON  */
#line 121 "yaml/yaml.y"
                     { (yyval.str) = y_special_str(":"); }
#line 1675 "y_parser.c"
    break;

  case 82: /* special_char: COMMA  */
#line 121 "yaml/yaml.y"
                                                          { (yyval.str) = y_special_str(","); }
#line 1681 "y_parser.c"
    break;

  case 83: /* special_char: SEQ_ENTRY  */
#line 122 "yaml/yaml.y"
                         { (yyval.str) = y_special_str("-"); }
#line 1687 "y_parser.c"
    break;

  case 84: /* special_char: MAP_KEY  */
#line 122 "yaml/yaml.y"
                                                                { (yyval.str) = y_special_str("?"); }
#line 1693 "y_parser.c"
    break;

  case 85: /* flow_seq_items: flow_seq_item  */
#line 124 "yaml/yaml.y"
                               { (yyval.list) = nappend(NULL, (yyvsp[0].node)); }
#line 1699 "y_parser.c"
    break;

  case 86: /* flow_seq_items: flow_seq_items COMMA flow_seq_item  */
#line 124 "yaml/yaml.y"
                                                                                                { (yyval.list) = nappend((yyvsp[-2].list), (yyvsp[0].node)); }
#line 1705 "y_parser.c"
    break;

  case 87: /* flow_seq_items: flow_seq_items COMMA  */
#line 124 "yaml/yaml.y"
                                                                                                                                                 { (yyval.list) = nappend((yyvsp[-1].list), nnull()); }
#line 1711 "y_parser.c"
    break;

  case 88: /* flow_seq_item: node  */
#line 125 "yaml/yaml.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1717 "y_parser.c"
    break;

  case 89: /* flow_map_entries: flow_entry  */
#line 127 "yaml/yaml.y"
                              { (yyval.list) = nappend(NULL, (yyvsp[0].node)); }
#line 1723 "y_parser.c"
    break;

  case 90: /* flow_map_entries: flow_map_entries COMMA flow_entry  */
#line 127 "yaml/yaml.y"
                                                                                              { (yyval.list) = nconcat((yyvsp[-2].list), nappend(NULL, (yyvsp[0].node))); }
#line 1729 "y_parser.c"
    break;

  case 91: /* flow_map_entries: flow_map_entries COMMA  */
#line 127 "yaml/yaml.y"
                                                                                                                                                                { (yyval.list) = (yyvsp[-1].list); }
#line 1735 "y_parser.c"
    break;

  case 92: /* flow_entry: pair  */
#line 128 "yaml/yaml.y"
                  { (yyval.node) = nmap((yyvsp[0].list), 0); }
#line 1741 "y_parser.c"
    break;

  case 93: /* flow_entry: atom  */
#line 129 "yaml/yaml.y"
                  { (yyval.node) = nmap(nappend(nappend(NULL, (yyvsp[0].node)), nnull()), 0); }
#line 1747 "y_parser.c"
    break;

  case 95: /* properties: properties property  */
#line 132 "yaml/yaml.y"
                                            { (yyval.node) = y_prop_merge((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1753 "y_parser.c"
    break;

  case 96: /* property: ANCHOR  */
#line 133 "yaml/yaml.y"
                  { (yyval.node) = y_prop_create_anchor((yyvsp[0].str)); }
#line 1759 "y_parser.c"
    break;

  case 97: /* property: TAG  */
#line 133 "yaml/yaml.y"
                                                           { (yyval.node) = y_prop_create_tag((yyvsp[0].str)); }
#line 1765 "y_parser.c"
    break;


#line 1769 "y_parser.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == Y_Y_EMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= Y_YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == Y_YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = Y_Y_EMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != Y_Y_EMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

