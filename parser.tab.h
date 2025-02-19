/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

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
     CONTINUE = 270,
     DEFAULT = 271,
     DELETE = 272,
     DO = 273,
     DOUBLE = 274,
     ELSE = 275,
     ENUM = 276,
     EXPLICIT = 277,
     EXPORT = 278,
     FALSE = 279,
     FLOAT = 280,
     FOR = 281,
     GOTO = 282,
     IF = 283,
     INT = 284,
     LONG = 285,
     NAMESPACE = 286,
     NEW = 287,
     NULLPTR = 288,
     PRIVATE = 289,
     PROTECTED = 290,
     PUBLIC = 291,
     RETURN = 292,
     SHORT = 293,
     SIGNED = 294,
     SIZEOF = 295,
     STATIC = 296,
     STATIC_ASSERT = 297,
     STATIC_CAST = 298,
     STRUCT = 299,
     SWITCH = 300,
     THIS = 301,
     TRUE = 302,
     TYPEDEF = 303,
     UNION = 304,
     UNSIGNED = 305,
     USING = 306,
     VOID = 307,
     VOLATILE = 308,
     WHILE = 309,
     IDENTIFIER = 310,
     NUMBER = 311,
     LITERAL = 312,
     DECIMAL = 313,
     ELLIPSIS = 314,
     OPERATOR = 315,
     LEFT_OP = 316,
     RIGHT_OP = 317,
     ADD_ASSIGN = 318,
     SUB_ASSIGN = 319,
     MUL_ASSIGN = 320,
     DIV_ASSIGN = 321,
     MOD_ASSIGN = 322,
     XOR_ASSIGN = 323,
     AND_ASSIGN = 324,
     OR_ASSIGN = 325,
     LEFT_ASSIGN = 326,
     RIGHT_ASSIGN = 327,
     EQ_OP = 328,
     NE_OP = 329,
     LE_OP = 330,
     GE_OP = 331,
     AND_OP = 332,
     OR_OP = 333,
     INC_OP = 334,
     DEC_OP = 335,
     PTR_OP = 336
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
#define CONTINUE 270
#define DEFAULT 271
#define DELETE 272
#define DO 273
#define DOUBLE 274
#define ELSE 275
#define ENUM 276
#define EXPLICIT 277
#define EXPORT 278
#define FALSE 279
#define FLOAT 280
#define FOR 281
#define GOTO 282
#define IF 283
#define INT 284
#define LONG 285
#define NAMESPACE 286
#define NEW 287
#define NULLPTR 288
#define PRIVATE 289
#define PROTECTED 290
#define PUBLIC 291
#define RETURN 292
#define SHORT 293
#define SIGNED 294
#define SIZEOF 295
#define STATIC 296
#define STATIC_ASSERT 297
#define STATIC_CAST 298
#define STRUCT 299
#define SWITCH 300
#define THIS 301
#define TRUE 302
#define TYPEDEF 303
#define UNION 304
#define UNSIGNED 305
#define USING 306
#define VOID 307
#define VOLATILE 308
#define WHILE 309
#define IDENTIFIER 310
#define NUMBER 311
#define LITERAL 312
#define DECIMAL 313
#define ELLIPSIS 314
#define OPERATOR 315
#define LEFT_OP 316
#define RIGHT_OP 317
#define ADD_ASSIGN 318
#define SUB_ASSIGN 319
#define MUL_ASSIGN 320
#define DIV_ASSIGN 321
#define MOD_ASSIGN 322
#define XOR_ASSIGN 323
#define AND_ASSIGN 324
#define OR_ASSIGN 325
#define LEFT_ASSIGN 326
#define RIGHT_ASSIGN 327
#define EQ_OP 328
#define NE_OP 329
#define LE_OP 330
#define GE_OP 331
#define AND_OP 332
#define OR_OP 333
#define INC_OP 334
#define DEC_OP 335
#define PTR_OP 336




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

