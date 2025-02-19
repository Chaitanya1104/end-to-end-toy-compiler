/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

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

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.3"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     ALIGNAS = 258,
     ALIGNOF = 259,
     ASM = 260,
     AUTO = 261,
     BOOL = 262,
     BREAK = 263,
     CASE = 264,
     CHAR = 265,
     CHAR16_T = 266,
     CHAR32_T = 267,
     CLASS = 268,
     CONST = 269,
     CONST_CAST = 270,
     CONSTEXPR = 271,
     CONTINUE = 272,
     DECLTYPE = 273,
     DEFAULT = 274,
     DELETE = 275,
     DO = 276,
     DOUBLE = 277,
     DYNAMIC_CAST = 278,
     ELSE = 279,
     ENUM = 280,
     EXPLICIT = 281,
     EXPORT = 282,
     EXTERN = 283,
     FALSE = 284,
     FLOAT = 285,
     FOR = 286,
     FRIEND = 287,
     GOTO = 288,
     IF = 289,
     INLINE = 290,
     INT = 291,
     LONG = 292,
     MUTABLE = 293,
     NAMESPACE = 294,
     NEW = 295,
     NOEXCEPT = 296,
     NULLPTR = 297,
     OPERATOR = 298,
     PRIVATE = 299,
     PROTECTED = 300,
     PUBLIC = 301,
     REGISTER = 302,
     REINTERPRET_CAST = 303,
     RETURN = 304,
     SHORT = 305,
     SIGNED = 306,
     SIZEOF = 307,
     STATIC = 308,
     STATIC_ASSERT = 309,
     STATIC_CAST = 310,
     STRUCT = 311,
     SWITCH = 312,
     TEMPLATE = 313,
     THIS = 314,
     THREAD_LOCAL = 315,
     TRUE = 316,
     TYPEDEF = 317,
     TYPEID = 318,
     TYPE_NAME = 319,
     UNION = 320,
     UNSIGNED = 321,
     USING = 322,
     VOID = 323,
     VIRTUAL = 324,
     VOLATILE = 325,
     WCHAR_T = 326,
     WHILE = 327,
     IDENTIFIER = 328,
     CONSTANT = 329,
     CHAR_LITERAL = 330,
     STRING_LITERAL = 331,
     DECIMAL = 332,
     ELLIPSIS = 333,
     SCOPE_RESOLUTION = 334,
     LEFT_OP = 335,
     RIGHT_OP = 336,
     ADD_ASSIGN = 337,
     SUB_ASSIGN = 338,
     MUL_ASSIGN = 339,
     DIV_ASSIGN = 340,
     MOD_ASSIGN = 341,
     XOR_ASSIGN = 342,
     AND_ASSIGN = 343,
     OR_ASSIGN = 344,
     LEFT_ASSIGN = 345,
     RIGHT_ASSIGN = 346,
     EQ_OP = 347,
     NE_OP = 348,
     LE_OP = 349,
     GE_OP = 350,
     AND_OP = 351,
     OR_OP = 352,
     INC_OP = 353,
     DEC_OP = 354,
     PTR_OP = 355,
     POINTER_MEMBER_ACCESS = 356,
     MEMBER_POINTER_ACCESS = 357,
     THEN = 358
   };
#endif
/* Tokens.  */
#define ALIGNAS 258
#define ALIGNOF 259
#define ASM 260
#define AUTO 261
#define BOOL 262
#define BREAK 263
#define CASE 264
#define CHAR 265
#define CHAR16_T 266
#define CHAR32_T 267
#define CLASS 268
#define CONST 269
#define CONST_CAST 270
#define CONSTEXPR 271
#define CONTINUE 272
#define DECLTYPE 273
#define DEFAULT 274
#define DELETE 275
#define DO 276
#define DOUBLE 277
#define DYNAMIC_CAST 278
#define ELSE 279
#define ENUM 280
#define EXPLICIT 281
#define EXPORT 282
#define EXTERN 283
#define FALSE 284
#define FLOAT 285
#define FOR 286
#define FRIEND 287
#define GOTO 288
#define IF 289
#define INLINE 290
#define INT 291
#define LONG 292
#define MUTABLE 293
#define NAMESPACE 294
#define NEW 295
#define NOEXCEPT 296
#define NULLPTR 297
#define OPERATOR 298
#define PRIVATE 299
#define PROTECTED 300
#define PUBLIC 301
#define REGISTER 302
#define REINTERPRET_CAST 303
#define RETURN 304
#define SHORT 305
#define SIGNED 306
#define SIZEOF 307
#define STATIC 308
#define STATIC_ASSERT 309
#define STATIC_CAST 310
#define STRUCT 311
#define SWITCH 312
#define TEMPLATE 313
#define THIS 314
#define THREAD_LOCAL 315
#define TRUE 316
#define TYPEDEF 317
#define TYPEID 318
#define TYPE_NAME 319
#define UNION 320
#define UNSIGNED 321
#define USING 322
#define VOID 323
#define VIRTUAL 324
#define VOLATILE 325
#define WCHAR_T 326
#define WHILE 327
#define IDENTIFIER 328
#define CONSTANT 329
#define CHAR_LITERAL 330
#define STRING_LITERAL 331
#define DECIMAL 332
#define ELLIPSIS 333
#define SCOPE_RESOLUTION 334
#define LEFT_OP 335
#define RIGHT_OP 336
#define ADD_ASSIGN 337
#define SUB_ASSIGN 338
#define MUL_ASSIGN 339
#define DIV_ASSIGN 340
#define MOD_ASSIGN 341
#define XOR_ASSIGN 342
#define AND_ASSIGN 343
#define OR_ASSIGN 344
#define LEFT_ASSIGN 345
#define RIGHT_ASSIGN 346
#define EQ_OP 347
#define NE_OP 348
#define LE_OP 349
#define GE_OP 350
#define AND_OP 351
#define OR_OP 352
#define INC_OP 353
#define DEC_OP 354
#define PTR_OP 355
#define POINTER_MEMBER_ACCESS 356
#define MEMBER_POINTER_ACCESS 357
#define THEN 358




/* Copy the first part of user declarations.  */
#line 1 "parser.y"

#include <iostream>
#include <cstdlib>
#include <cstdio>
using namespace std;

extern int yylex();
extern int yyparse();
void yyerror(const char *s);


/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 323 "parser.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int i)
#else
static int
YYID (i)
    int i;
#endif
{
  return i;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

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
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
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
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  61
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1875

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  128
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  64
/* YYNRULES -- Number of rules.  */
#define YYNRULES  214
/* YYNRULES -- Number of states.  */
#define YYNSTATES  358

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   358

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   115,     2,     2,     2,   110,   113,     2,
     121,   122,   108,   106,   118,   107,   117,   109,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   120,   119,
     103,   105,   104,   116,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   125,     2,   126,   111,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   123,   114,   124,   112,     2,     2,     2,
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
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   127
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     7,     9,    13,    15,    20,    24,
      29,    33,    37,    40,    43,    45,    49,    51,    54,    57,
      60,    63,    68,    70,    72,    74,    76,    78,    80,    82,
      87,    89,    93,    97,   101,   103,   107,   111,   113,   117,
     121,   123,   127,   131,   135,   139,   141,   145,   149,   151,
     155,   157,   161,   163,   167,   169,   173,   175,   179,   181,
     187,   189,   193,   195,   197,   199,   201,   203,   205,   207,
     209,   211,   213,   215,   217,   221,   223,   226,   230,   232,
     235,   237,   240,   242,   245,   247,   251,   253,   257,   259,
     261,   263,   265,   267,   269,   271,   273,   275,   277,   279,
     281,   283,   285,   287,   289,   291,   297,   302,   305,   307,
     309,   311,   314,   318,   321,   323,   326,   328,   330,   334,
     336,   339,   343,   348,   354,   357,   359,   363,   365,   369,
     371,   373,   376,   378,   380,   384,   389,   393,   398,   403,
     407,   409,   412,   415,   419,   421,   424,   426,   430,   432,
     436,   439,   442,   444,   446,   450,   452,   455,   457,   459,
     462,   466,   469,   473,   477,   482,   485,   489,   493,   498,
     500,   504,   509,   511,   515,   517,   519,   521,   523,   525,
     527,   531,   536,   540,   543,   547,   551,   556,   558,   561,
     563,   566,   568,   571,   577,   585,   591,   597,   605,   612,
     620,   628,   637,   641,   644,   647,   650,   654,   656,   659,
     661,   663,   668,   672,   676
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
     189,     0,    -1,    73,    -1,    74,    -1,    76,    -1,   121,
     148,   122,    -1,   129,    -1,   130,   125,   148,   126,    -1,
     130,   121,   122,    -1,   130,   121,   131,   122,    -1,   130,
     117,    73,    -1,   130,   100,    73,    -1,   130,    98,    -1,
     130,    99,    -1,   146,    -1,   131,   118,   146,    -1,   130,
      -1,    98,   132,    -1,    99,   132,    -1,   133,   134,    -1,
      52,   132,    -1,    52,   121,   175,   122,    -1,   113,    -1,
     108,    -1,   106,    -1,   107,    -1,   112,    -1,   115,    -1,
     132,    -1,   121,   175,   122,   134,    -1,   134,    -1,   135,
     108,   134,    -1,   135,   109,   134,    -1,   135,   110,   134,
      -1,   135,    -1,   136,   106,   135,    -1,   136,   107,   135,
      -1,   136,    -1,   137,    80,   136,    -1,   137,    81,   136,
      -1,   137,    -1,   138,   103,   137,    -1,   138,   104,   137,
      -1,   138,    94,   137,    -1,   138,    95,   137,    -1,   138,
      -1,   139,    92,   138,    -1,   139,    93,   138,    -1,   139,
      -1,   140,   113,   139,    -1,   140,    -1,   141,   111,   140,
      -1,   141,    -1,   142,   114,   141,    -1,   142,    -1,   143,
      96,   142,    -1,   143,    -1,   144,    97,   143,    -1,   144,
      -1,   144,   116,   148,   120,   145,    -1,   145,    -1,   132,
     147,   146,    -1,   105,    -1,    84,    -1,    85,    -1,    86,
      -1,    82,    -1,    83,    -1,    90,    -1,    91,    -1,    88,
      -1,    87,    -1,    89,    -1,   146,    -1,   148,   118,   146,
      -1,   145,    -1,   151,   119,    -1,   151,   152,   119,    -1,
     154,    -1,   154,   151,    -1,   155,    -1,   155,   151,    -1,
     166,    -1,   166,   151,    -1,   153,    -1,   152,   118,   153,
      -1,   167,    -1,   167,   105,   178,    -1,    62,    -1,    28,
      -1,    53,    -1,     6,    -1,    47,    -1,    68,    -1,    10,
      -1,    50,    -1,    36,    -1,    37,    -1,    30,    -1,    22,
      -1,    51,    -1,    66,    -1,   156,    -1,   163,    -1,    64,
      -1,   157,    73,   123,   158,   124,    -1,   157,   123,   158,
     124,    -1,   157,    73,    -1,    56,    -1,    65,    -1,   159,
      -1,   158,   159,    -1,   160,   161,   119,    -1,   155,   160,
      -1,   155,    -1,   166,   160,    -1,   166,    -1,   162,    -1,
     161,   118,   162,    -1,   167,    -1,   120,   149,    -1,   167,
     120,   149,    -1,    25,   123,   164,   124,    -1,    25,    73,
     123,   164,   124,    -1,    25,    73,    -1,   165,    -1,   164,
     118,   165,    -1,    73,    -1,    73,   105,   149,    -1,    14,
      -1,    70,    -1,   169,   168,    -1,   168,    -1,    73,    -1,
     121,   167,   122,    -1,   168,   125,   149,   126,    -1,   168,
     125,   126,    -1,   168,   121,   171,   122,    -1,   168,   121,
     174,   122,    -1,   168,   121,   122,    -1,   108,    -1,   108,
     170,    -1,   108,   169,    -1,   108,   170,   169,    -1,   166,
      -1,   170,   166,    -1,   172,    -1,   172,   118,    78,    -1,
     173,    -1,   172,   118,   173,    -1,   151,   167,    -1,   151,
     176,    -1,   151,    -1,    73,    -1,   174,   118,    73,    -1,
     160,    -1,   160,   176,    -1,   169,    -1,   177,    -1,   169,
     177,    -1,   121,   176,   122,    -1,   125,   126,    -1,   125,
     149,   126,    -1,   177,   125,   126,    -1,   177,   125,   149,
     126,    -1,   121,   122,    -1,   121,   171,   122,    -1,   177,
     121,   122,    -1,   177,   121,   171,   122,    -1,   146,    -1,
     123,   179,   124,    -1,   123,   179,   118,   124,    -1,   178,
      -1,   179,   118,   178,    -1,   181,    -1,   182,    -1,   185,
      -1,   186,    -1,   187,    -1,   188,    -1,    73,   120,   180,
      -1,     9,   149,   120,   180,    -1,    19,   120,   180,    -1,
     123,   124,    -1,   123,   184,   124,    -1,   123,   183,   124,
      -1,   123,   183,   184,   124,    -1,   150,    -1,   183,   150,
      -1,   180,    -1,   184,   180,    -1,   119,    -1,   148,   119,
      -1,    34,   121,   148,   122,   180,    -1,    34,   121,   148,
     122,   180,    24,   180,    -1,    57,   121,   148,   122,   180,
      -1,    72,   121,   148,   122,   180,    -1,    21,   180,    72,
     121,   148,   122,   119,    -1,    31,   121,   185,   185,   122,
     180,    -1,    31,   121,   185,   185,   148,   122,   180,    -1,
      31,   121,   150,   185,   185,   122,   180,    -1,    31,   121,
     150,   185,   185,   148,   122,   180,    -1,    33,    73,   119,
      -1,    17,   119,    -1,     8,   119,    -1,    49,   119,    -1,
      49,   148,   119,    -1,   190,    -1,   189,   190,    -1,   191,
      -1,   150,    -1,   151,   167,   183,   182,    -1,   151,   167,
     182,    -1,   167,   183,   182,    -1,   167,   182,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,    36,    36,    37,    38,    39,    43,    44,    45,    46,
      47,    48,    49,    50,    54,    55,    59,    60,    61,    62,
      63,    64,    68,    69,    70,    71,    72,    73,    77,    78,
      82,    83,    84,    85,    89,    90,    91,    95,    96,    97,
     101,   102,   103,   104,   105,   109,   110,   111,   115,   116,
     120,   121,   125,   126,   130,   131,   135,   136,   140,   141,
     145,   146,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   164,   165,   169,   173,   174,   178,   179,
     180,   181,   182,   183,   187,   188,   192,   193,   197,   198,
     199,   200,   201,   205,   206,   207,   208,   209,   210,   211,
     212,   213,   214,   215,   216,   220,   221,   222,   226,   227,
     231,   232,   236,   240,   241,   242,   243,   247,   248,   252,
     253,   254,   258,   259,   260,   264,   265,   269,   270,   274,
     275,   279,   280,   284,   285,   286,   287,   288,   289,   290,
     294,   295,   296,   297,   301,   302,   307,   308,   312,   313,
     317,   318,   319,   323,   324,   328,   329,   333,   334,   335,
     339,   340,   341,   342,   343,   344,   345,   346,   347,   351,
     352,   353,   357,   358,   362,   363,   364,   365,   366,   367,
     371,   372,   373,   377,   378,   379,   380,   384,   385,   389,
     390,   394,   395,   399,   400,   401,   405,   406,   407,   408,
     409,   410,   414,   415,   416,   417,   418,   422,   423,   427,
     428,   432,   433,   434,   435
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "ALIGNAS", "ALIGNOF", "ASM", "AUTO",
  "BOOL", "BREAK", "CASE", "CHAR", "CHAR16_T", "CHAR32_T", "CLASS",
  "CONST", "CONST_CAST", "CONSTEXPR", "CONTINUE", "DECLTYPE", "DEFAULT",
  "DELETE", "DO", "DOUBLE", "DYNAMIC_CAST", "ELSE", "ENUM", "EXPLICIT",
  "EXPORT", "EXTERN", "FALSE", "FLOAT", "FOR", "FRIEND", "GOTO", "IF",
  "INLINE", "INT", "LONG", "MUTABLE", "NAMESPACE", "NEW", "NOEXCEPT",
  "NULLPTR", "OPERATOR", "PRIVATE", "PROTECTED", "PUBLIC", "REGISTER",
  "REINTERPRET_CAST", "RETURN", "SHORT", "SIGNED", "SIZEOF", "STATIC",
  "STATIC_ASSERT", "STATIC_CAST", "STRUCT", "SWITCH", "TEMPLATE", "THIS",
  "THREAD_LOCAL", "TRUE", "TYPEDEF", "TYPEID", "TYPE_NAME", "UNION",
  "UNSIGNED", "USING", "VOID", "VIRTUAL", "VOLATILE", "WCHAR_T", "WHILE",
  "IDENTIFIER", "CONSTANT", "CHAR_LITERAL", "STRING_LITERAL", "DECIMAL",
  "ELLIPSIS", "SCOPE_RESOLUTION", "LEFT_OP", "RIGHT_OP", "ADD_ASSIGN",
  "SUB_ASSIGN", "MUL_ASSIGN", "DIV_ASSIGN", "MOD_ASSIGN", "XOR_ASSIGN",
  "AND_ASSIGN", "OR_ASSIGN", "LEFT_ASSIGN", "RIGHT_ASSIGN", "EQ_OP",
  "NE_OP", "LE_OP", "GE_OP", "AND_OP", "OR_OP", "INC_OP", "DEC_OP",
  "PTR_OP", "POINTER_MEMBER_ACCESS", "MEMBER_POINTER_ACCESS", "'<'", "'>'",
  "'='", "'+'", "'-'", "'*'", "'/'", "'%'", "'^'", "'~'", "'&'", "'|'",
  "'!'", "'?'", "'.'", "','", "';'", "':'", "'('", "')'", "'{'", "'}'",
  "'['", "']'", "THEN", "$accept", "primary_expression",
  "postfix_expression", "argument_expression_list", "unary_expression",
  "unary_operator", "cast_expression", "multiplicative_expression",
  "additive_expression", "shift_expression", "relational_expression",
  "equality_expression", "and_expression", "exclusive_or_expression",
  "inclusive_or_expression", "logical_and_expression",
  "logical_or_expression", "conditional_expression",
  "assignment_expression", "assignment_operator", "expression",
  "constant_expression", "declaration", "declaration_specifiers",
  "init_declarator_list", "init_declarator", "storage_class_specifier",
  "type_specifier", "struct_or_union_specifier", "struct_or_union",
  "struct_declaration_list", "struct_declaration",
  "specifier_qualifier_list", "struct_declarator_list",
  "struct_declarator", "enum_specifier", "enumerator_list", "enumerator",
  "type_qualifier", "declarator", "direct_declarator", "pointer",
  "type_qualifier_list", "parameter_type_list", "parameter_list",
  "parameter_declaration", "identifier_list", "type_name",
  "abstract_declarator", "direct_abstract_declarator", "initializer",
  "initializer_list", "statement", "labeled_statement",
  "compound_statement", "declaration_list", "statement_list",
  "expression_statement", "selection_statement", "iteration_statement",
  "jump_statement", "translation_unit", "external_declaration",
  "function_definition", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   354,
     355,   356,   357,    60,    62,    61,    43,    45,    42,    47,
      37,    94,   126,    38,   124,    33,    63,    46,    44,    59,
      58,    40,    41,   123,   125,    91,    93,   358
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,   128,   129,   129,   129,   129,   130,   130,   130,   130,
     130,   130,   130,   130,   131,   131,   132,   132,   132,   132,
     132,   132,   133,   133,   133,   133,   133,   133,   134,   134,
     135,   135,   135,   135,   136,   136,   136,   137,   137,   137,
     138,   138,   138,   138,   138,   139,   139,   139,   140,   140,
     141,   141,   142,   142,   143,   143,   144,   144,   145,   145,
     146,   146,   147,   147,   147,   147,   147,   147,   147,   147,
     147,   147,   147,   148,   148,   149,   150,   150,   151,   151,
     151,   151,   151,   151,   152,   152,   153,   153,   154,   154,
     154,   154,   154,   155,   155,   155,   155,   155,   155,   155,
     155,   155,   155,   155,   155,   156,   156,   156,   157,   157,
     158,   158,   159,   160,   160,   160,   160,   161,   161,   162,
     162,   162,   163,   163,   163,   164,   164,   165,   165,   166,
     166,   167,   167,   168,   168,   168,   168,   168,   168,   168,
     169,   169,   169,   169,   170,   170,   171,   171,   172,   172,
     173,   173,   173,   174,   174,   175,   175,   176,   176,   176,
     177,   177,   177,   177,   177,   177,   177,   177,   177,   178,
     178,   178,   179,   179,   180,   180,   180,   180,   180,   180,
     181,   181,   181,   182,   182,   182,   182,   183,   183,   184,
     184,   185,   185,   186,   186,   186,   187,   187,   187,   187,
     187,   187,   188,   188,   188,   188,   188,   189,   189,   190,
     190,   191,   191,   191,   191
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     1,     1,     3,     1,     4,     3,     4,
       3,     3,     2,     2,     1,     3,     1,     2,     2,     2,
       2,     4,     1,     1,     1,     1,     1,     1,     1,     4,
       1,     3,     3,     3,     1,     3,     3,     1,     3,     3,
       1,     3,     3,     3,     3,     1,     3,     3,     1,     3,
       1,     3,     1,     3,     1,     3,     1,     3,     1,     5,
       1,     3,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     3,     1,     2,     3,     1,     2,
       1,     2,     1,     2,     1,     3,     1,     3,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     5,     4,     2,     1,     1,
       1,     2,     3,     2,     1,     2,     1,     1,     3,     1,
       2,     3,     4,     5,     2,     1,     3,     1,     3,     1,
       1,     2,     1,     1,     3,     4,     3,     4,     4,     3,
       1,     2,     2,     3,     1,     2,     1,     3,     1,     3,
       2,     2,     1,     1,     3,     1,     2,     1,     1,     2,
       3,     2,     3,     3,     4,     2,     3,     3,     4,     1,
       3,     4,     1,     3,     1,     1,     1,     1,     1,     1,
       3,     4,     3,     2,     3,     3,     4,     1,     2,     1,
       2,     1,     2,     5,     7,     5,     5,     7,     6,     7,
       7,     8,     3,     2,     2,     2,     3,     1,     2,     1,
       1,     4,     3,     3,     2
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,    91,    94,   129,    99,     0,    89,    98,    96,    97,
      92,    95,   100,    90,   108,    88,   104,   109,   101,    93,
     130,   133,   140,     0,   210,     0,    78,    80,   102,     0,
     103,    82,     0,   132,     0,     0,   207,   209,   124,     0,
     144,   142,   141,     0,    76,     0,    84,    86,    79,    81,
     107,     0,    83,     0,   187,     0,   214,     0,     0,     0,
     131,     1,   208,     0,   127,     0,   125,   145,   143,   134,
       0,    77,     0,   212,     0,     0,   114,     0,   110,     0,
     116,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     2,     3,     4,     0,     0,    24,    25,
      23,    26,    22,    27,   191,     0,   183,     6,    16,    28,
       0,    30,    34,    37,    40,    45,    48,    50,    52,    54,
      56,    58,    60,    73,     0,   189,   174,   175,     0,     0,
     176,   177,   178,   179,    86,   188,   213,   153,   139,   152,
       0,   146,   148,     0,     2,   136,    28,    75,     0,     0,
       0,     0,   122,    85,     0,   169,    87,   211,     0,   113,
     106,   111,     0,     0,   117,   119,   115,   204,     0,   203,
       0,     0,     0,     0,     0,   205,     0,     0,    20,     0,
       0,     0,     0,    17,    18,     0,   155,     0,    12,    13,
       0,     0,     0,     0,    66,    67,    63,    64,    65,    71,
      70,    72,    68,    69,    62,     0,    19,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   192,   185,     0,
     184,   190,     0,     0,   150,   157,   151,   158,   137,     0,
       0,   138,   135,   123,   128,   126,   172,     0,   105,   120,
       0,   112,     0,     0,   182,     0,     0,     0,   202,     0,
     206,     0,     0,     0,   180,     5,     0,   157,   156,     0,
      11,    10,     8,     0,    14,     0,    61,    31,    32,    33,
      35,    36,    38,    39,    43,    44,    41,    42,    46,    47,
      49,    51,    53,    55,    57,     0,    74,   186,   165,     0,
       0,   161,     0,   159,     0,     0,   147,   149,   154,     0,
     170,   118,   121,   181,     0,     0,     0,     0,    21,     0,
       0,    29,     0,     9,     7,     0,   166,   160,   162,   167,
       0,   163,     0,   171,   173,     0,     0,     0,     0,   193,
     195,   196,    15,    59,   168,   164,     0,     0,     0,   198,
       0,     0,   197,   200,     0,   199,   194,   201
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,   107,   108,   273,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   205,
     124,   148,    54,    55,    45,    46,    26,    27,    28,    29,
      77,    78,    79,   163,   164,    30,    65,    66,    31,    32,
      33,    34,    42,   299,   141,   142,   143,   187,   300,   237,
     156,   247,   125,   126,   127,    57,   129,   130,   131,   132,
     133,    35,    36,    37
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -214
static const yytype_int16 yypact[] =
{
    1186,  -214,  -214,  -214,  -214,   -63,  -214,  -214,  -214,  -214,
    -214,  -214,  -214,  -214,  -214,  -214,  -214,  -214,  -214,  -214,
    -214,  -214,    -6,    35,  -214,   -37,  1781,  1781,  -214,   -43,
    -214,  1781,   736,   -80,   -59,   255,  -214,  -214,   -94,   -39,
    -214,  -214,    -6,   -79,  -214,   123,  -214,   673,  -214,  -214,
     -70,  1805,  -214,   461,  -214,   -37,  -214,   736,   909,  1317,
     -80,  -214,  -214,   -39,   -29,   -41,  -214,  -214,  -214,  -214,
      35,  -214,    52,  -214,   736,  1805,  1805,  1210,  -214,    27,
    1805,   -22,  1624,     5,    32,  1082,    12,    69,    34,  1562,
    1635,    42,    45,    54,  -214,  -214,  1686,  1686,  -214,  -214,
    -214,  -214,  -214,  -214,  -214,  1306,  -214,  -214,    97,   456,
    1624,  -214,   121,   145,   195,   194,   186,    88,    83,   -36,
     115,   -42,  -214,  -214,   163,  -214,  -214,  -214,   569,   776,
    -214,  -214,  -214,  -214,   130,  -214,  -214,  -214,  -214,   -52,
     134,   142,  -214,    -4,  -214,  -214,  -214,  -214,   137,   -25,
    1624,   -39,  -214,  -214,    52,  -214,  -214,  -214,  1259,  -214,
    -214,  -214,  1624,   177,  -214,   153,  -214,  -214,   164,  -214,
    1082,   214,  1011,   174,  1624,  -214,   181,  1306,  -214,  1624,
    1624,  1082,  1624,  -214,  -214,    22,    13,   179,  -214,  -214,
     230,   234,  1473,  1624,  -214,  -214,  -214,  -214,  -214,  -214,
    -214,  -214,  -214,  -214,  -214,  1624,  -214,  1624,  1624,  1624,
    1624,  1624,  1624,  1624,  1624,  1624,  1624,  1624,  1624,  1624,
    1624,  1624,  1624,  1624,  1624,  1624,  1624,  -214,  -214,   805,
    -214,  -214,   321,  1368,  -214,   -64,  -214,    20,  -214,  1492,
     243,  -214,  -214,  -214,  -214,  -214,  -214,   -12,  -214,  -214,
      27,  -214,  1624,  1082,  -214,   197,  1606,  1606,  -214,    31,
    -214,   200,    50,    81,  -214,  -214,   394,    85,  -214,  1624,
    -214,  -214,  -214,    90,  -214,   -86,  -214,  -214,  -214,  -214,
     121,   121,   145,   145,   195,   195,   195,   195,   194,   194,
     186,    88,    83,   -36,   115,   -68,  -214,  -214,  -214,   202,
     204,  -214,   203,    20,   958,  1397,  -214,  -214,  -214,  1062,
    -214,  -214,  -214,  -214,  1624,  1606,  1500,  1082,  -214,  1082,
    1082,  -214,  1624,  -214,  -214,  1624,  -214,  -214,  -214,  -214,
     208,  -214,   206,  -214,  -214,    91,  1544,  1082,    98,  -214,
    -214,  -214,  -214,  -214,  -214,  -214,   215,  1082,   105,  -214,
    1082,  1082,  -214,  -214,  1082,  -214,  -214,  -214
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -214,  -214,  -214,  -214,   -31,  -214,   -98,    99,   100,    30,
      96,   113,   116,   114,   118,   120,  -214,   -35,   -69,  -214,
     -88,   -33,    33,     0,  -214,   268,  -214,   -38,  -214,  -214,
     264,   -57,   -61,  -214,    92,  -214,   282,   196,   182,    -7,
     -28,   -17,  -214,   -54,  -214,   109,  -214,   173,  -116,  -213,
    -147,  -214,   -83,  -214,    56,    28,   224,  -161,  -214,  -214,
    -214,  -214,   318,  -214
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint16 yytable[] =
{
      25,   176,   171,   155,   140,    41,    60,   246,     3,    21,
      38,   257,   206,    76,    21,   159,    43,   185,    47,   166,
     161,    21,   303,   236,   147,    68,    48,    49,   146,    63,
      50,    52,   226,    24,    64,    25,    21,    76,    76,    76,
     324,    58,    76,    69,   186,    59,   231,   147,   134,   168,
     226,   146,   325,    75,   303,   224,    22,   232,   139,   178,
      39,   233,    23,   134,    20,   183,   184,    76,    24,   232,
     268,    22,   165,   233,   225,    74,   150,   151,   222,   146,
      51,   128,    44,   152,    23,   155,   259,   254,    56,   185,
     135,   262,   263,   151,   185,   315,   316,   167,   264,   243,
      21,   161,    22,    73,    90,   275,   309,   135,    21,   277,
     278,   279,   310,   136,   240,   147,   186,   244,   241,   146,
      76,    22,   235,   274,   169,   144,    94,   147,    95,   249,
     157,   146,   234,   172,   266,    22,   276,   295,   233,    76,
     226,   304,   173,    22,   265,   305,   231,   162,    23,   226,
      96,    97,   170,   317,   336,   174,    23,   296,    98,    99,
     100,   135,   334,   179,   101,   102,   180,   103,   226,   267,
     313,   321,   319,   105,   181,   154,   146,   146,   146,   146,
     146,   146,   146,   146,   146,   146,   146,   146,   146,   146,
     146,   146,   146,   146,   221,   188,   189,   190,   147,   226,
     302,   220,   146,   320,    40,   256,   266,    60,   322,   226,
     233,   223,   323,   346,   191,   235,   226,   147,   192,   312,
     350,   146,   193,   226,    67,    43,   335,   354,   338,   207,
     208,   209,   139,    80,   339,    72,   340,   341,   146,   139,
     155,    70,    71,   165,   284,   285,   286,   287,   348,   267,
     330,   210,   211,   342,   349,    61,   238,    80,    80,    80,
     239,     1,    80,   242,   353,     2,   139,   355,   356,     3,
     147,   357,   332,   252,   146,   212,   213,     4,   218,   219,
       5,   226,   227,     6,   253,     7,   255,    80,   214,   215,
     343,     8,     9,   258,   146,   250,   251,   216,   217,   226,
     260,   269,    10,   270,   139,    11,    12,   271,    13,   280,
     281,    14,   282,   283,   288,   289,   308,    15,   314,    16,
      17,    18,   318,    19,   326,    20,   327,     1,    21,   328,
     344,     2,   345,   290,   352,     3,   292,   291,   153,   158,
      80,   293,   311,     4,   294,   149,     5,   245,   307,     6,
     261,     7,   229,    62,     0,     0,     0,     8,     9,    80,
       0,     0,     0,    22,     0,     0,     0,     0,    10,     0,
       0,    11,    12,     0,    13,     0,    23,    14,     0,     0,
       0,     0,     0,    15,     0,    16,    17,    18,     0,    19,
       0,    20,     0,     0,    21,     0,     0,     0,     0,     0,
       1,     0,     0,     0,     2,     0,     0,     0,     3,     0,
       0,     0,     0,     0,     0,     0,     4,     0,     0,     5,
       0,     0,     6,     0,     7,     0,     0,     0,     0,    22,
       8,     9,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    10,   232,   298,    11,    12,   233,    13,     0,     0,
      14,     0,     0,     0,     0,     0,    15,     0,    16,    17,
      18,     0,    19,     0,    20,     0,     0,     1,     0,    81,
      82,     2,     0,     0,     0,     3,     0,     0,    83,     0,
      84,     0,    85,     4,     0,     0,     5,     0,     0,     6,
       0,     7,    86,     0,    87,    88,     0,     8,     9,     0,
       0,     0,    22,     0,     0,     0,     0,     0,    10,     0,
      89,    11,    12,    90,    13,   266,   298,    14,    91,   233,
       0,     0,     0,    15,     0,    16,    17,    18,     0,    19,
       0,    20,     0,    92,    93,    94,     0,    95,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    96,
      97,   204,     0,     0,     0,     0,     0,    98,    99,   100,
       0,     0,     0,   101,   102,     1,   103,    81,    82,     2,
     104,     0,   105,     3,    53,   106,    83,     0,    84,     0,
      85,     4,     0,     0,     5,     0,     0,     6,     0,     7,
      86,     0,    87,    88,     0,     8,     9,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    10,     0,    89,    11,
      12,    90,    13,     0,     0,    14,    91,     0,     0,     0,
       0,    15,     0,    16,    17,    18,     0,    19,     0,    20,
       0,    92,    93,    94,     0,    95,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    96,    97,     0,
       0,     0,     0,     0,     0,    98,    99,   100,     0,     1,
       0,   101,   102,     2,   103,     0,     0,     3,   104,     0,
     105,     0,    53,   228,     0,     4,     0,     0,     5,     0,
       0,     6,     0,     7,     0,     0,     0,     0,     0,     8,
       9,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      10,     0,     0,    11,    12,     0,    13,     0,     0,    14,
       0,     0,     0,     0,     0,    15,     0,    16,    17,    18,
       0,    19,     1,    20,     0,     0,     2,     0,     0,     0,
       3,     0,     0,     0,     0,     0,     0,     0,     4,     0,
       0,     5,     0,     0,     6,     0,     7,     0,     0,     0,
       0,     0,     8,     9,     0,     0,     0,     0,    72,     0,
       0,     0,     0,    10,    81,    82,    11,    12,     0,    13,
       0,     0,    14,    83,     0,    84,    53,    85,    15,     0,
      16,    17,    18,     0,    19,     0,    20,    86,     0,    87,
      88,     0,     0,    81,    82,     0,     0,     0,     0,     0,
       0,     0,    83,     0,    84,    89,    85,     0,    90,     0,
       0,     0,     0,    91,     0,     0,    86,     0,    87,    88,
       0,     0,     0,     0,     0,     0,     0,     0,    92,    93,
      94,     0,    95,     0,    89,     0,     0,    90,     0,    53,
       0,     0,    91,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    96,    97,     0,    92,    93,    94,
       0,    95,    98,    99,   100,     0,     0,     0,   101,   102,
       0,   103,     0,     0,     0,   104,     0,   105,     0,    53,
     230,     0,     0,    96,    97,     0,     0,     0,     0,     0,
       0,    98,    99,   100,     0,     1,     0,   101,   102,     2,
     103,     0,     0,     3,   104,     0,   105,     0,    53,   297,
       0,     4,     0,     0,     5,     0,     0,     6,     0,     7,
       0,     0,     0,     0,     0,     8,     9,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    10,     0,     0,    11,
      12,     0,    13,     0,     1,    14,     0,     0,     2,     0,
       0,    15,     3,    16,    17,    18,     0,    19,     0,    20,
       4,     0,   137,     5,     0,     0,     6,     0,     7,     0,
       0,     0,     0,     0,     8,     9,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    10,     0,     0,    11,    12,
       0,    13,     0,     0,    14,     0,     0,     1,     0,     0,
      15,     2,    16,    17,    18,     3,    19,     0,    20,     0,
       0,   138,     0,     4,     0,     0,     5,     0,     0,     6,
       0,     7,     0,     0,     0,     0,     0,     8,     9,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    10,     0,
       0,    11,    12,    90,    13,     0,     0,    14,     0,     0,
       0,     0,     0,    15,     0,    16,    17,    18,     0,    19,
     329,    20,     0,     0,   144,    94,     0,    95,     0,     0,
      81,    82,     0,     0,     0,     0,     0,     0,     0,    83,
       0,    84,     0,    85,     0,     0,     0,     0,     0,    96,
      97,     0,     0,    86,    90,    87,    88,    98,    99,   100,
       0,     0,     0,   101,   102,     0,   103,     0,     0,     0,
     104,    89,   105,     0,    90,   144,    94,     0,    95,    91,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    92,    93,    94,     0,    95,     0,
      96,    97,     0,     0,     0,     0,     0,     0,    98,    99,
     100,     0,     0,     0,   101,   102,     0,   103,     0,     0,
      96,    97,     0,   105,     0,   154,   333,     0,    98,    99,
     100,     0,     1,     0,   101,   102,     2,   103,     0,     0,
       3,   104,     0,   105,     0,    53,     0,     0,     4,     0,
       0,     5,     0,     0,     6,     0,     7,     0,     0,     0,
       2,     0,     8,     9,     3,     0,     0,     0,     0,     0,
       0,     0,     4,    10,     0,     5,    11,    12,     0,    13,
       7,     0,    14,     0,     0,     0,     8,     9,    15,     0,
      16,    17,    18,     0,    19,     0,    20,     0,     0,    21,
      11,    12,     0,     0,     0,     0,    14,     0,     0,     2,
       0,     0,     0,     3,    16,    17,    18,     0,    19,     0,
      20,     4,     0,     0,     5,     0,     0,     0,     0,     7,
       0,     0,     0,     0,    22,     8,     9,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    23,     0,    11,
      12,     0,     0,     0,     0,    14,     2,     0,     0,     0,
       3,     0,     0,    16,    17,    18,     0,    19,     4,    20,
       0,     5,     0,     0,   160,     0,     7,     0,     0,     0,
       0,     0,     8,     9,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    11,    12,    90,     0,
       0,     0,    14,     0,     0,     0,     0,     0,     0,    90,
      16,    17,    18,     0,    19,     0,    20,     0,     0,   144,
      94,     0,    95,   248,     0,     0,     0,     0,     0,     0,
     144,    94,     0,    95,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    96,    97,     0,     0,     0,     0,
       0,     0,    98,    99,   100,    96,    97,     0,   101,   102,
      90,   103,     0,    98,    99,   100,     0,   105,     0,   101,
     102,     0,   103,     0,     0,     0,     0,     0,   105,     0,
       0,   144,    94,   145,    95,     0,     0,     0,     0,    90,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    96,    97,     0,     0,
     144,    94,     0,    95,    98,    99,   100,     0,     0,     0,
     101,   102,     0,   103,     0,     0,     0,     0,     0,   105,
       0,     0,     0,     0,   301,    96,    97,     0,     1,     0,
       0,     0,     2,    98,    99,   100,     3,     0,     0,   101,
     102,     0,   103,     0,     4,     0,     0,     5,   105,     0,
       6,     0,     7,   331,     0,    90,     0,     0,     8,     9,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    10,
       0,     0,    11,    12,     0,    13,   144,    94,    14,    95,
       0,     0,    90,     0,    15,     0,    16,    17,    18,     0,
      19,     0,    20,     0,     0,     0,     0,     0,     0,     0,
     306,    96,    97,   144,    94,     0,    95,     0,     0,    98,
      99,   100,     0,     0,     0,   101,   102,     0,   103,     0,
       0,     0,     0,     0,   105,   272,    90,     0,    96,    97,
       0,     0,     0,     0,     0,     0,    98,    99,   100,     0,
       0,     0,   101,   102,    90,   103,     0,   144,    94,     0,
      95,   105,   337,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   144,    94,     0,    95,     0,
       0,     0,    96,    97,     0,     0,     0,     0,     0,     0,
      98,    99,   100,     0,     0,     0,   101,   102,    90,   103,
      96,    97,     0,     0,     0,   105,   347,     0,    98,    99,
     100,     0,     0,     0,   101,   102,    90,   103,     0,   144,
      94,   175,    95,   105,     0,     0,     0,    90,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   144,    94,     0,
      95,     0,     0,     0,    96,    97,     0,     0,   144,    94,
       0,    95,    98,    99,   100,     0,     0,     0,   101,   102,
       0,   103,    96,    97,     0,   104,     0,   105,     0,     0,
      98,    99,   100,    96,    97,     0,   101,   102,    90,   103,
       0,    98,    99,   100,     0,   105,     0,   101,   102,     0,
     103,     0,     0,     0,     0,     0,   177,     0,     0,   144,
      94,     0,    95,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    96,    97,     0,     1,     0,     0,
       0,     2,    98,    99,   100,     3,     0,     0,   101,   102,
       0,   103,     0,     4,     0,     0,     5,   182,     0,     6,
       0,     7,     0,     0,     0,     2,     0,     8,     9,     3,
       0,     0,     0,     0,     0,     0,     0,     4,    10,     0,
       5,    11,    12,     0,    13,     7,     0,    14,     0,     0,
       0,     8,     9,    15,     0,    16,    17,    18,     0,    19,
       0,    20,     0,     0,     0,    11,    12,     0,     0,     0,
       0,    14,     0,     0,     0,     0,     0,     0,     0,    16,
      17,    18,     0,    19,     0,    20
};

static const yytype_int16 yycheck[] =
{
       0,    89,    85,    72,    58,    22,    34,   154,    14,    73,
      73,   172,   110,    51,    73,    76,    23,   105,    25,    80,
      77,    73,   235,   139,    59,    42,    26,    27,    59,   123,
      73,    31,   118,     0,    73,    35,    73,    75,    76,    77,
     126,   121,    80,   122,   105,   125,   129,    82,    55,    82,
     118,    82,   120,   123,   267,    97,   108,   121,    58,    90,
     123,   125,   121,    70,    70,    96,    97,   105,    35,   121,
     186,   108,    79,   125,   116,    47,   105,   118,   114,   110,
     123,    53,   119,   124,   121,   154,   174,   170,    32,   177,
      57,   179,   180,   118,   182,   256,   257,   119,   181,   124,
      73,   158,   108,    47,    52,   193,   118,    74,    73,   207,
     208,   209,   124,    57,   118,   150,   177,   150,   122,   150,
     158,   108,   139,   192,   119,    73,    74,   162,    76,   162,
      74,   162,   139,   121,   121,   108,   205,   225,   125,   177,
     118,   121,    73,   108,   122,   125,   229,   120,   121,   118,
      98,    99,   120,   122,   315,   121,   121,   226,   106,   107,
     108,   128,   309,   121,   112,   113,   121,   115,   118,   186,
     253,   269,   122,   121,   120,   123,   207,   208,   209,   210,
     211,   212,   213,   214,   215,   216,   217,   218,   219,   220,
     221,   222,   223,   224,   111,    98,    99,   100,   233,   118,
     233,   113,   233,   122,    22,   172,   121,   235,   118,   118,
     125,    96,   122,   122,   117,   232,   118,   252,   121,   252,
     122,   252,   125,   118,    42,   232,   314,   122,   316,   108,
     109,   110,   232,    51,   317,   105,   319,   320,   269,   239,
     309,   118,   119,   250,   214,   215,   216,   217,   336,   266,
     304,   106,   107,   322,   337,     0,   122,    75,    76,    77,
     118,     6,    80,   126,   347,    10,   266,   350,   351,    14,
     305,   354,   305,   120,   305,    80,    81,    22,    92,    93,
      25,   118,   119,    28,   120,    30,    72,   105,    94,    95,
     325,    36,    37,   119,   325,   118,   119,   103,   104,   118,
     119,   122,    47,    73,   304,    50,    51,    73,    53,   210,
     211,    56,   212,   213,   218,   219,    73,    62,   121,    64,
      65,    66,   122,    68,   122,    70,   122,     6,    73,   126,
     122,    10,   126,   220,   119,    14,   222,   221,    70,    75,
     158,   223,   250,    22,   224,    63,    25,   151,   239,    28,
     177,    30,   128,    35,    -1,    -1,    -1,    36,    37,   177,
      -1,    -1,    -1,   108,    -1,    -1,    -1,    -1,    47,    -1,
      -1,    50,    51,    -1,    53,    -1,   121,    56,    -1,    -1,
      -1,    -1,    -1,    62,    -1,    64,    65,    66,    -1,    68,
      -1,    70,    -1,    -1,    73,    -1,    -1,    -1,    -1,    -1,
       6,    -1,    -1,    -1,    10,    -1,    -1,    -1,    14,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    22,    -1,    -1,    25,
      -1,    -1,    28,    -1,    30,    -1,    -1,    -1,    -1,   108,
      36,    37,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    47,   121,   122,    50,    51,   125,    53,    -1,    -1,
      56,    -1,    -1,    -1,    -1,    -1,    62,    -1,    64,    65,
      66,    -1,    68,    -1,    70,    -1,    -1,     6,    -1,     8,
       9,    10,    -1,    -1,    -1,    14,    -1,    -1,    17,    -1,
      19,    -1,    21,    22,    -1,    -1,    25,    -1,    -1,    28,
      -1,    30,    31,    -1,    33,    34,    -1,    36,    37,    -1,
      -1,    -1,   108,    -1,    -1,    -1,    -1,    -1,    47,    -1,
      49,    50,    51,    52,    53,   121,   122,    56,    57,   125,
      -1,    -1,    -1,    62,    -1,    64,    65,    66,    -1,    68,
      -1,    70,    -1,    72,    73,    74,    -1,    76,    82,    83,
      84,    85,    86,    87,    88,    89,    90,    91,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    98,
      99,   105,    -1,    -1,    -1,    -1,    -1,   106,   107,   108,
      -1,    -1,    -1,   112,   113,     6,   115,     8,     9,    10,
     119,    -1,   121,    14,   123,   124,    17,    -1,    19,    -1,
      21,    22,    -1,    -1,    25,    -1,    -1,    28,    -1,    30,
      31,    -1,    33,    34,    -1,    36,    37,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    47,    -1,    49,    50,
      51,    52,    53,    -1,    -1,    56,    57,    -1,    -1,    -1,
      -1,    62,    -1,    64,    65,    66,    -1,    68,    -1,    70,
      -1,    72,    73,    74,    -1,    76,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    98,    99,    -1,
      -1,    -1,    -1,    -1,    -1,   106,   107,   108,    -1,     6,
      -1,   112,   113,    10,   115,    -1,    -1,    14,   119,    -1,
     121,    -1,   123,   124,    -1,    22,    -1,    -1,    25,    -1,
      -1,    28,    -1,    30,    -1,    -1,    -1,    -1,    -1,    36,
      37,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      47,    -1,    -1,    50,    51,    -1,    53,    -1,    -1,    56,
      -1,    -1,    -1,    -1,    -1,    62,    -1,    64,    65,    66,
      -1,    68,     6,    70,    -1,    -1,    10,    -1,    -1,    -1,
      14,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    22,    -1,
      -1,    25,    -1,    -1,    28,    -1,    30,    -1,    -1,    -1,
      -1,    -1,    36,    37,    -1,    -1,    -1,    -1,   105,    -1,
      -1,    -1,    -1,    47,     8,     9,    50,    51,    -1,    53,
      -1,    -1,    56,    17,    -1,    19,   123,    21,    62,    -1,
      64,    65,    66,    -1,    68,    -1,    70,    31,    -1,    33,
      34,    -1,    -1,     8,     9,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    17,    -1,    19,    49,    21,    -1,    52,    -1,
      -1,    -1,    -1,    57,    -1,    -1,    31,    -1,    33,    34,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    76,    -1,    49,    -1,    -1,    52,    -1,   123,
      -1,    -1,    57,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    98,    99,    -1,    72,    73,    74,
      -1,    76,   106,   107,   108,    -1,    -1,    -1,   112,   113,
      -1,   115,    -1,    -1,    -1,   119,    -1,   121,    -1,   123,
     124,    -1,    -1,    98,    99,    -1,    -1,    -1,    -1,    -1,
      -1,   106,   107,   108,    -1,     6,    -1,   112,   113,    10,
     115,    -1,    -1,    14,   119,    -1,   121,    -1,   123,   124,
      -1,    22,    -1,    -1,    25,    -1,    -1,    28,    -1,    30,
      -1,    -1,    -1,    -1,    -1,    36,    37,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    47,    -1,    -1,    50,
      51,    -1,    53,    -1,     6,    56,    -1,    -1,    10,    -1,
      -1,    62,    14,    64,    65,    66,    -1,    68,    -1,    70,
      22,    -1,    73,    25,    -1,    -1,    28,    -1,    30,    -1,
      -1,    -1,    -1,    -1,    36,    37,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    47,    -1,    -1,    50,    51,
      -1,    53,    -1,    -1,    56,    -1,    -1,     6,    -1,    -1,
      62,    10,    64,    65,    66,    14,    68,    -1,    70,    -1,
      -1,   122,    -1,    22,    -1,    -1,    25,    -1,    -1,    28,
      -1,    30,    -1,    -1,    -1,    -1,    -1,    36,    37,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,    -1,
      -1,    50,    51,    52,    53,    -1,    -1,    56,    -1,    -1,
      -1,    -1,    -1,    62,    -1,    64,    65,    66,    -1,    68,
     122,    70,    -1,    -1,    73,    74,    -1,    76,    -1,    -1,
       8,     9,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    17,
      -1,    19,    -1,    21,    -1,    -1,    -1,    -1,    -1,    98,
      99,    -1,    -1,    31,    52,    33,    34,   106,   107,   108,
      -1,    -1,    -1,   112,   113,    -1,   115,    -1,    -1,    -1,
     119,    49,   121,    -1,    52,    73,    74,    -1,    76,    57,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    72,    73,    74,    -1,    76,    -1,
      98,    99,    -1,    -1,    -1,    -1,    -1,    -1,   106,   107,
     108,    -1,    -1,    -1,   112,   113,    -1,   115,    -1,    -1,
      98,    99,    -1,   121,    -1,   123,   124,    -1,   106,   107,
     108,    -1,     6,    -1,   112,   113,    10,   115,    -1,    -1,
      14,   119,    -1,   121,    -1,   123,    -1,    -1,    22,    -1,
      -1,    25,    -1,    -1,    28,    -1,    30,    -1,    -1,    -1,
      10,    -1,    36,    37,    14,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    22,    47,    -1,    25,    50,    51,    -1,    53,
      30,    -1,    56,    -1,    -1,    -1,    36,    37,    62,    -1,
      64,    65,    66,    -1,    68,    -1,    70,    -1,    -1,    73,
      50,    51,    -1,    -1,    -1,    -1,    56,    -1,    -1,    10,
      -1,    -1,    -1,    14,    64,    65,    66,    -1,    68,    -1,
      70,    22,    -1,    -1,    25,    -1,    -1,    -1,    -1,    30,
      -1,    -1,    -1,    -1,   108,    36,    37,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   121,    -1,    50,
      51,    -1,    -1,    -1,    -1,    56,    10,    -1,    -1,    -1,
      14,    -1,    -1,    64,    65,    66,    -1,    68,    22,    70,
      -1,    25,    -1,    -1,   124,    -1,    30,    -1,    -1,    -1,
      -1,    -1,    36,    37,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    50,    51,    52,    -1,
      -1,    -1,    56,    -1,    -1,    -1,    -1,    -1,    -1,    52,
      64,    65,    66,    -1,    68,    -1,    70,    -1,    -1,    73,
      74,    -1,    76,   124,    -1,    -1,    -1,    -1,    -1,    -1,
      73,    74,    -1,    76,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    98,    99,    -1,    -1,    -1,    -1,
      -1,    -1,   106,   107,   108,    98,    99,    -1,   112,   113,
      52,   115,    -1,   106,   107,   108,    -1,   121,    -1,   112,
     113,    -1,   115,    -1,    -1,    -1,    -1,    -1,   121,    -1,
      -1,    73,    74,   126,    76,    -1,    -1,    -1,    -1,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    98,    99,    -1,    -1,
      73,    74,    -1,    76,   106,   107,   108,    -1,    -1,    -1,
     112,   113,    -1,   115,    -1,    -1,    -1,    -1,    -1,   121,
      -1,    -1,    -1,    -1,   126,    98,    99,    -1,     6,    -1,
      -1,    -1,    10,   106,   107,   108,    14,    -1,    -1,   112,
     113,    -1,   115,    -1,    22,    -1,    -1,    25,   121,    -1,
      28,    -1,    30,   126,    -1,    52,    -1,    -1,    36,    37,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,
      -1,    -1,    50,    51,    -1,    53,    73,    74,    56,    76,
      -1,    -1,    52,    -1,    62,    -1,    64,    65,    66,    -1,
      68,    -1,    70,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      78,    98,    99,    73,    74,    -1,    76,    -1,    -1,   106,
     107,   108,    -1,    -1,    -1,   112,   113,    -1,   115,    -1,
      -1,    -1,    -1,    -1,   121,   122,    52,    -1,    98,    99,
      -1,    -1,    -1,    -1,    -1,    -1,   106,   107,   108,    -1,
      -1,    -1,   112,   113,    52,   115,    -1,    73,    74,    -1,
      76,   121,   122,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    73,    74,    -1,    76,    -1,
      -1,    -1,    98,    99,    -1,    -1,    -1,    -1,    -1,    -1,
     106,   107,   108,    -1,    -1,    -1,   112,   113,    52,   115,
      98,    99,    -1,    -1,    -1,   121,   122,    -1,   106,   107,
     108,    -1,    -1,    -1,   112,   113,    52,   115,    -1,    73,
      74,   119,    76,   121,    -1,    -1,    -1,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    73,    74,    -1,
      76,    -1,    -1,    -1,    98,    99,    -1,    -1,    73,    74,
      -1,    76,   106,   107,   108,    -1,    -1,    -1,   112,   113,
      -1,   115,    98,    99,    -1,   119,    -1,   121,    -1,    -1,
     106,   107,   108,    98,    99,    -1,   112,   113,    52,   115,
      -1,   106,   107,   108,    -1,   121,    -1,   112,   113,    -1,
     115,    -1,    -1,    -1,    -1,    -1,   121,    -1,    -1,    73,
      74,    -1,    76,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    98,    99,    -1,     6,    -1,    -1,
      -1,    10,   106,   107,   108,    14,    -1,    -1,   112,   113,
      -1,   115,    -1,    22,    -1,    -1,    25,   121,    -1,    28,
      -1,    30,    -1,    -1,    -1,    10,    -1,    36,    37,    14,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    22,    47,    -1,
      25,    50,    51,    -1,    53,    30,    -1,    56,    -1,    -1,
      -1,    36,    37,    62,    -1,    64,    65,    66,    -1,    68,
      -1,    70,    -1,    -1,    -1,    50,    51,    -1,    -1,    -1,
      -1,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    64,
      65,    66,    -1,    68,    -1,    70
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     6,    10,    14,    22,    25,    28,    30,    36,    37,
      47,    50,    51,    53,    56,    62,    64,    65,    66,    68,
      70,    73,   108,   121,   150,   151,   154,   155,   156,   157,
     163,   166,   167,   168,   169,   189,   190,   191,    73,   123,
     166,   169,   170,   167,   119,   152,   153,   167,   151,   151,
      73,   123,   151,   123,   150,   151,   182,   183,   121,   125,
     168,     0,   190,   123,    73,   164,   165,   166,   169,   122,
     118,   119,   105,   182,   183,   123,   155,   158,   159,   160,
     166,     8,     9,    17,    19,    21,    31,    33,    34,    49,
      52,    57,    72,    73,    74,    76,    98,    99,   106,   107,
     108,   112,   113,   115,   119,   121,   124,   129,   130,   132,
     133,   134,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   148,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   167,   150,   182,    73,   122,   151,
     171,   172,   173,   174,    73,   126,   132,   145,   149,   164,
     105,   118,   124,   153,   123,   146,   178,   182,   158,   160,
     124,   159,   120,   161,   162,   167,   160,   119,   149,   119,
     120,   180,   121,    73,   121,   119,   148,   121,   132,   121,
     121,   120,   121,   132,   132,   148,   160,   175,    98,    99,
     100,   117,   121,   125,    82,    83,    84,    85,    86,    87,
      88,    89,    90,    91,   105,   147,   134,   108,   109,   110,
     106,   107,    80,    81,    94,    95,   103,   104,    92,    93,
     113,   111,   114,    96,    97,   116,   118,   119,   124,   184,
     124,   180,   121,   125,   167,   169,   176,   177,   122,   118,
     118,   122,   126,   124,   149,   165,   178,   179,   124,   149,
     118,   119,   120,   120,   180,    72,   150,   185,   119,   148,
     119,   175,   148,   148,   180,   122,   121,   169,   176,   122,
      73,    73,   122,   131,   146,   148,   146,   134,   134,   134,
     135,   135,   136,   136,   137,   137,   137,   137,   138,   138,
     139,   140,   141,   142,   143,   148,   146,   124,   122,   171,
     176,   126,   149,   177,   121,   125,    78,   173,    73,   118,
     124,   162,   149,   180,   121,   185,   185,   122,   122,   122,
     122,   134,   118,   122,   126,   120,   122,   122,   126,   122,
     171,   126,   149,   124,   178,   148,   185,   122,   148,   180,
     180,   180,   146,   145,   122,   126,   122,   122,   148,   180,
     122,    24,   119,   180,   122,   180,   180,   180
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *bottom, yytype_int16 *top)
#else
static void
yy_stack_print (bottom, top)
    yytype_int16 *bottom;
    yytype_int16 *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      fprintf (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      fprintf (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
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



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */



/* The look-ahead symbol.  */
int yychar;

/* The semantic value of the look-ahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{
  
  int yystate;
  int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Look-ahead token as an internal (translated) token number.  */
  int yytoken = 0;
#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  yytype_int16 yyssa[YYINITDEPTH];
  yytype_int16 *yyss = yyssa;
  yytype_int16 *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  YYSTYPE *yyvsp;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     look-ahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to look-ahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a look-ahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid look-ahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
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
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the look-ahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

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
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
      
/* Line 1267 of yacc.c.  */
#line 2206 "parser.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse look-ahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse look-ahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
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
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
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
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEOF && yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}


#line 438 "parser.y"


void yyerror(const char *s) {
    cerr << "Syntax Error: " << s << endl;
}

int main() {
    printf("------------------------------------------------------\n");
    printf("%-25s %-25s\n" , "Token","Token_type");
    printf("------------------------------------------------------\n");
    yyparse();
    printf("------------------------------------------------------\n");
    return 0;
}
