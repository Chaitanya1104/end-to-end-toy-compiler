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




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

