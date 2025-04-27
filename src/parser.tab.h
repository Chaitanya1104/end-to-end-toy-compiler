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

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 1 "parser.y"

    
    #include "ast.h"  // Make sure Node* is known before %union
    #include "symtab.h"
    #include "3ac.h"
    #include "generate_3ac.h"
    #include "code_gen.h"
    //#include "type.h"

#line 59 "parser.tab.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    ALIGNAS = 258,                 /* ALIGNAS  */
    ALIGNOF = 259,                 /* ALIGNOF  */
    ASM = 260,                     /* ASM  */
    AUTO = 261,                    /* AUTO  */
    BOOL = 262,                    /* BOOL  */
    BREAK = 263,                   /* BREAK  */
    CASE = 264,                    /* CASE  */
    CHAR = 265,                    /* CHAR  */
    CHAR16_T = 266,                /* CHAR16_T  */
    CHAR32_T = 267,                /* CHAR32_T  */
    CLASS = 268,                   /* CLASS  */
    CONST = 269,                   /* CONST  */
    CONST_CAST = 270,              /* CONST_CAST  */
    CONSTEXPR = 271,               /* CONSTEXPR  */
    CONTINUE = 272,                /* CONTINUE  */
    DECLTYPE = 273,                /* DECLTYPE  */
    DEFAULT = 274,                 /* DEFAULT  */
    DELETE = 275,                  /* DELETE  */
    DO = 276,                      /* DO  */
    DOUBLE = 277,                  /* DOUBLE  */
    DYNAMIC_CAST = 278,            /* DYNAMIC_CAST  */
    ELSE = 279,                    /* ELSE  */
    ENUM = 280,                    /* ENUM  */
    EXPLICIT = 281,                /* EXPLICIT  */
    EXPORT = 282,                  /* EXPORT  */
    EXTERN = 283,                  /* EXTERN  */
    FALSE = 284,                   /* FALSE  */
    FLOAT = 285,                   /* FLOAT  */
    FOR = 286,                     /* FOR  */
    FRIEND = 287,                  /* FRIEND  */
    GOTO = 288,                    /* GOTO  */
    IF = 289,                      /* IF  */
    INLINE = 290,                  /* INLINE  */
    INT = 291,                     /* INT  */
    LONG = 292,                    /* LONG  */
    MUTABLE = 293,                 /* MUTABLE  */
    NAMESPACE = 294,               /* NAMESPACE  */
    NEW = 295,                     /* NEW  */
    NOEXCEPT = 296,                /* NOEXCEPT  */
    NULLPTR = 297,                 /* NULLPTR  */
    OPERATOR = 298,                /* OPERATOR  */
    PRIVATE = 299,                 /* PRIVATE  */
    PROTECTED = 300,               /* PROTECTED  */
    PUBLIC = 301,                  /* PUBLIC  */
    REGISTER = 302,                /* REGISTER  */
    REINTERPRET_CAST = 303,        /* REINTERPRET_CAST  */
    RETURN = 304,                  /* RETURN  */
    SHORT = 305,                   /* SHORT  */
    SIGNED = 306,                  /* SIGNED  */
    SIZEOF = 307,                  /* SIZEOF  */
    STATIC = 308,                  /* STATIC  */
    STATIC_ASSERT = 309,           /* STATIC_ASSERT  */
    STATIC_CAST = 310,             /* STATIC_CAST  */
    STRUCT = 311,                  /* STRUCT  */
    SWITCH = 312,                  /* SWITCH  */
    TEMPLATE = 313,                /* TEMPLATE  */
    THIS = 314,                    /* THIS  */
    THREAD_LOCAL = 315,            /* THREAD_LOCAL  */
    TRUE = 316,                    /* TRUE  */
    TYPEDEF = 317,                 /* TYPEDEF  */
    TYPEID = 318,                  /* TYPEID  */
    TYPE_NAME = 319,               /* TYPE_NAME  */
    UNION = 320,                   /* UNION  */
    UNSIGNED = 321,                /* UNSIGNED  */
    USING = 322,                   /* USING  */
    VOID = 323,                    /* VOID  */
    VIRTUAL = 324,                 /* VIRTUAL  */
    VOLATILE = 325,                /* VOLATILE  */
    WCHAR_T = 326,                 /* WCHAR_T  */
    WHILE = 327,                   /* WHILE  */
    UNTIL = 328,                   /* UNTIL  */
    CONSTANT = 329,                /* CONSTANT  */
    CHAR_LITERAL = 330,            /* CHAR_LITERAL  */
    STRING_LITERAL = 331,          /* STRING_LITERAL  */
    DECIMAL = 332,                 /* DECIMAL  */
    ELLIPSIS = 333,                /* ELLIPSIS  */
    SCOPE_RESOLUTION = 334,        /* SCOPE_RESOLUTION  */
    LEFT_OP = 335,                 /* LEFT_OP  */
    RIGHT_OP = 336,                /* RIGHT_OP  */
    ADD_ASSIGN = 337,              /* ADD_ASSIGN  */
    SUB_ASSIGN = 338,              /* SUB_ASSIGN  */
    MUL_ASSIGN = 339,              /* MUL_ASSIGN  */
    DIV_ASSIGN = 340,              /* DIV_ASSIGN  */
    MOD_ASSIGN = 341,              /* MOD_ASSIGN  */
    XOR_ASSIGN = 342,              /* XOR_ASSIGN  */
    AND_ASSIGN = 343,              /* AND_ASSIGN  */
    OR_ASSIGN = 344,               /* OR_ASSIGN  */
    LEFT_ASSIGN = 345,             /* LEFT_ASSIGN  */
    RIGHT_ASSIGN = 346,            /* RIGHT_ASSIGN  */
    EQ_OP = 347,                   /* EQ_OP  */
    NE_OP = 348,                   /* NE_OP  */
    LE_OP = 349,                   /* LE_OP  */
    GE_OP = 350,                   /* GE_OP  */
    AND_OP = 351,                  /* AND_OP  */
    OR_OP = 352,                   /* OR_OP  */
    INC_OP = 353,                  /* INC_OP  */
    DEC_OP = 354,                  /* DEC_OP  */
    PTR_OP = 355,                  /* PTR_OP  */
    POINTER_MEMBER_ACCESS = 356,   /* POINTER_MEMBER_ACCESS  */
    MEMBER_POINTER_ACCESS = 357,   /* MEMBER_POINTER_ACCESS  */
    IDENTIFIER = 358,              /* IDENTIFIER  */
    THEN = 359                     /* THEN  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 115 "parser.y"

    Node* node;
    long long int line_no;
    GOTO_* goto_;

#line 186 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
