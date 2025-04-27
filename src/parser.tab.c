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




/* First part of user prologue.  */
#line 11 "parser.y"

#include "ast.h"
#include "symtab.h"
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <vector>
#include <string>


using namespace std;

extern int yylex();
extern int yyparse();
extern int yylineno;
void yyerror(const char *s);
FILE* errorfile;

void semanticError(const char *s, int line_no) {
    fprintf(errorfile, "Semantic error at line_no:%d %s\n", line_no, s);
}

void printAllErrors() {
    if (errorfile) {
        rewind(errorfile);
        printf("\nError Report: \n");
        printf("------------------------------------------------------\n");
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), errorfile)) {
            printf("%s", buffer);
        }
        fclose(errorfile); // close and delete temp file
    }
}

void print_tac() {
    if (tacfile) {
        rewind(tacfile);
        printf("\n3AC code: \n");
        printf("------------------------------------------------------\n");
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), tacfile)) {
            printf("%s", buffer);
        }
        freopen(NULL, "w+", tacfile);// close and delete temp file
    }
}

void printblocks() {
    if (tacfile) {
        rewind(tacfile);
        printf("\nBlock code: \n");
        printf("------------------------------------------------------\n");
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), tacfile)) {
            printf("%s", buffer);
        }
        fclose(tacfile); // close and delete temp file
    }
}


// void insertFuncSymbol(const string &name, const string &type) {
// 	if(!type.empty())symbolTable.push_back(make_pair(name,"function/procedure with return type " +type));
// }

// void insertEnumSymbol(const string &name) {
// 	symbolTable.push_back(make_pair(name,"enum"));
// }

// string ptr = "";


SymbolTable* currentScope = new SymbolTable(nullptr);
SymbolTable* globalScope = new SymbolTable(nullptr);

//Predefined types
Type* intType = new Type(TypeKind::Primitive, "int", 4);
Type* charType = new Type(TypeKind::Primitive, "char", 1);
Type* floatType = new Type(TypeKind::Primitive, "float", 4);
Type* doubleType = new Type(TypeKind::Primitive, "double", 8);
Type* shortType = new Type(TypeKind::Primitive, "short", 2);
Type* longType = new Type(TypeKind::Primitive, "long", 8);
Type* voidType = new Type(TypeKind::Primitive, "void", 0);
Type* boolType = new Type(TypeKind::Primitive, "bool", 1);

bool isFor = false;
int default_cnt = 0;
bool inloop = false;
bool inSwitch = false;
bool inFunction = false;
Type* returnType = nullptr;
//map<string, vector<int>> labelMap;
int argCount = 0;
long long int instr_cnt = 0;
long long int goto_break = 0;
int defaultLabel = -1;
GOTO_* parser_switch_jump = nullptr;


#line 173 "parser.tab.c"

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

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ALIGNAS = 3,                    /* ALIGNAS  */
  YYSYMBOL_ALIGNOF = 4,                    /* ALIGNOF  */
  YYSYMBOL_ASM = 5,                        /* ASM  */
  YYSYMBOL_AUTO = 6,                       /* AUTO  */
  YYSYMBOL_BOOL = 7,                       /* BOOL  */
  YYSYMBOL_BREAK = 8,                      /* BREAK  */
  YYSYMBOL_CASE = 9,                       /* CASE  */
  YYSYMBOL_CHAR = 10,                      /* CHAR  */
  YYSYMBOL_CHAR16_T = 11,                  /* CHAR16_T  */
  YYSYMBOL_CHAR32_T = 12,                  /* CHAR32_T  */
  YYSYMBOL_CLASS = 13,                     /* CLASS  */
  YYSYMBOL_CONST = 14,                     /* CONST  */
  YYSYMBOL_CONST_CAST = 15,                /* CONST_CAST  */
  YYSYMBOL_CONSTEXPR = 16,                 /* CONSTEXPR  */
  YYSYMBOL_CONTINUE = 17,                  /* CONTINUE  */
  YYSYMBOL_DECLTYPE = 18,                  /* DECLTYPE  */
  YYSYMBOL_DEFAULT = 19,                   /* DEFAULT  */
  YYSYMBOL_DELETE = 20,                    /* DELETE  */
  YYSYMBOL_DO = 21,                        /* DO  */
  YYSYMBOL_DOUBLE = 22,                    /* DOUBLE  */
  YYSYMBOL_DYNAMIC_CAST = 23,              /* DYNAMIC_CAST  */
  YYSYMBOL_ELSE = 24,                      /* ELSE  */
  YYSYMBOL_ENUM = 25,                      /* ENUM  */
  YYSYMBOL_EXPLICIT = 26,                  /* EXPLICIT  */
  YYSYMBOL_EXPORT = 27,                    /* EXPORT  */
  YYSYMBOL_EXTERN = 28,                    /* EXTERN  */
  YYSYMBOL_FALSE = 29,                     /* FALSE  */
  YYSYMBOL_FLOAT = 30,                     /* FLOAT  */
  YYSYMBOL_FOR = 31,                       /* FOR  */
  YYSYMBOL_FRIEND = 32,                    /* FRIEND  */
  YYSYMBOL_GOTO = 33,                      /* GOTO  */
  YYSYMBOL_IF = 34,                        /* IF  */
  YYSYMBOL_INLINE = 35,                    /* INLINE  */
  YYSYMBOL_INT = 36,                       /* INT  */
  YYSYMBOL_LONG = 37,                      /* LONG  */
  YYSYMBOL_MUTABLE = 38,                   /* MUTABLE  */
  YYSYMBOL_NAMESPACE = 39,                 /* NAMESPACE  */
  YYSYMBOL_NEW = 40,                       /* NEW  */
  YYSYMBOL_NOEXCEPT = 41,                  /* NOEXCEPT  */
  YYSYMBOL_NULLPTR = 42,                   /* NULLPTR  */
  YYSYMBOL_OPERATOR = 43,                  /* OPERATOR  */
  YYSYMBOL_PRIVATE = 44,                   /* PRIVATE  */
  YYSYMBOL_PROTECTED = 45,                 /* PROTECTED  */
  YYSYMBOL_PUBLIC = 46,                    /* PUBLIC  */
  YYSYMBOL_REGISTER = 47,                  /* REGISTER  */
  YYSYMBOL_REINTERPRET_CAST = 48,          /* REINTERPRET_CAST  */
  YYSYMBOL_RETURN = 49,                    /* RETURN  */
  YYSYMBOL_SHORT = 50,                     /* SHORT  */
  YYSYMBOL_SIGNED = 51,                    /* SIGNED  */
  YYSYMBOL_SIZEOF = 52,                    /* SIZEOF  */
  YYSYMBOL_STATIC = 53,                    /* STATIC  */
  YYSYMBOL_STATIC_ASSERT = 54,             /* STATIC_ASSERT  */
  YYSYMBOL_STATIC_CAST = 55,               /* STATIC_CAST  */
  YYSYMBOL_STRUCT = 56,                    /* STRUCT  */
  YYSYMBOL_SWITCH = 57,                    /* SWITCH  */
  YYSYMBOL_TEMPLATE = 58,                  /* TEMPLATE  */
  YYSYMBOL_THIS = 59,                      /* THIS  */
  YYSYMBOL_THREAD_LOCAL = 60,              /* THREAD_LOCAL  */
  YYSYMBOL_TRUE = 61,                      /* TRUE  */
  YYSYMBOL_TYPEDEF = 62,                   /* TYPEDEF  */
  YYSYMBOL_TYPEID = 63,                    /* TYPEID  */
  YYSYMBOL_TYPE_NAME = 64,                 /* TYPE_NAME  */
  YYSYMBOL_UNION = 65,                     /* UNION  */
  YYSYMBOL_UNSIGNED = 66,                  /* UNSIGNED  */
  YYSYMBOL_USING = 67,                     /* USING  */
  YYSYMBOL_VOID = 68,                      /* VOID  */
  YYSYMBOL_VIRTUAL = 69,                   /* VIRTUAL  */
  YYSYMBOL_VOLATILE = 70,                  /* VOLATILE  */
  YYSYMBOL_WCHAR_T = 71,                   /* WCHAR_T  */
  YYSYMBOL_WHILE = 72,                     /* WHILE  */
  YYSYMBOL_UNTIL = 73,                     /* UNTIL  */
  YYSYMBOL_CONSTANT = 74,                  /* CONSTANT  */
  YYSYMBOL_CHAR_LITERAL = 75,              /* CHAR_LITERAL  */
  YYSYMBOL_STRING_LITERAL = 76,            /* STRING_LITERAL  */
  YYSYMBOL_DECIMAL = 77,                   /* DECIMAL  */
  YYSYMBOL_ELLIPSIS = 78,                  /* ELLIPSIS  */
  YYSYMBOL_SCOPE_RESOLUTION = 79,          /* SCOPE_RESOLUTION  */
  YYSYMBOL_LEFT_OP = 80,                   /* LEFT_OP  */
  YYSYMBOL_RIGHT_OP = 81,                  /* RIGHT_OP  */
  YYSYMBOL_ADD_ASSIGN = 82,                /* ADD_ASSIGN  */
  YYSYMBOL_SUB_ASSIGN = 83,                /* SUB_ASSIGN  */
  YYSYMBOL_MUL_ASSIGN = 84,                /* MUL_ASSIGN  */
  YYSYMBOL_DIV_ASSIGN = 85,                /* DIV_ASSIGN  */
  YYSYMBOL_MOD_ASSIGN = 86,                /* MOD_ASSIGN  */
  YYSYMBOL_XOR_ASSIGN = 87,                /* XOR_ASSIGN  */
  YYSYMBOL_AND_ASSIGN = 88,                /* AND_ASSIGN  */
  YYSYMBOL_OR_ASSIGN = 89,                 /* OR_ASSIGN  */
  YYSYMBOL_LEFT_ASSIGN = 90,               /* LEFT_ASSIGN  */
  YYSYMBOL_RIGHT_ASSIGN = 91,              /* RIGHT_ASSIGN  */
  YYSYMBOL_EQ_OP = 92,                     /* EQ_OP  */
  YYSYMBOL_NE_OP = 93,                     /* NE_OP  */
  YYSYMBOL_LE_OP = 94,                     /* LE_OP  */
  YYSYMBOL_GE_OP = 95,                     /* GE_OP  */
  YYSYMBOL_AND_OP = 96,                    /* AND_OP  */
  YYSYMBOL_OR_OP = 97,                     /* OR_OP  */
  YYSYMBOL_INC_OP = 98,                    /* INC_OP  */
  YYSYMBOL_DEC_OP = 99,                    /* DEC_OP  */
  YYSYMBOL_PTR_OP = 100,                   /* PTR_OP  */
  YYSYMBOL_POINTER_MEMBER_ACCESS = 101,    /* POINTER_MEMBER_ACCESS  */
  YYSYMBOL_MEMBER_POINTER_ACCESS = 102,    /* MEMBER_POINTER_ACCESS  */
  YYSYMBOL_103_ = 103,                     /* '<'  */
  YYSYMBOL_104_ = 104,                     /* '>'  */
  YYSYMBOL_105_ = 105,                     /* '='  */
  YYSYMBOL_106_ = 106,                     /* '+'  */
  YYSYMBOL_107_ = 107,                     /* '-'  */
  YYSYMBOL_108_ = 108,                     /* '*'  */
  YYSYMBOL_109_ = 109,                     /* '/'  */
  YYSYMBOL_110_ = 110,                     /* '%'  */
  YYSYMBOL_111_ = 111,                     /* '^'  */
  YYSYMBOL_112_ = 112,                     /* '~'  */
  YYSYMBOL_113_ = 113,                     /* '&'  */
  YYSYMBOL_114_ = 114,                     /* '|'  */
  YYSYMBOL_115_ = 115,                     /* '!'  */
  YYSYMBOL_116_ = 116,                     /* '?'  */
  YYSYMBOL_117_ = 117,                     /* '.'  */
  YYSYMBOL_118_ = 118,                     /* ','  */
  YYSYMBOL_119_ = 119,                     /* ';'  */
  YYSYMBOL_120_ = 120,                     /* ':'  */
  YYSYMBOL_121_ = 121,                     /* '('  */
  YYSYMBOL_122_ = 122,                     /* ')'  */
  YYSYMBOL_123_ = 123,                     /* '{'  */
  YYSYMBOL_124_ = 124,                     /* '}'  */
  YYSYMBOL_125_ = 125,                     /* '['  */
  YYSYMBOL_126_ = 126,                     /* ']'  */
  YYSYMBOL_IDENTIFIER = 127,               /* IDENTIFIER  */
  YYSYMBOL_THEN = 128,                     /* THEN  */
  YYSYMBOL_YYACCEPT = 129,                 /* $accept  */
  YYSYMBOL_primary_expression = 130,       /* primary_expression  */
  YYSYMBOL_postfix_expression = 131,       /* postfix_expression  */
  YYSYMBOL_argument_expression_list = 132, /* argument_expression_list  */
  YYSYMBOL_unary_expression = 133,         /* unary_expression  */
  YYSYMBOL_unary_operator = 134,           /* unary_operator  */
  YYSYMBOL_cast_expression = 135,          /* cast_expression  */
  YYSYMBOL_multiplicative_expression = 136, /* multiplicative_expression  */
  YYSYMBOL_additive_expression = 137,      /* additive_expression  */
  YYSYMBOL_shift_expression = 138,         /* shift_expression  */
  YYSYMBOL_relational_expression = 139,    /* relational_expression  */
  YYSYMBOL_equality_expression = 140,      /* equality_expression  */
  YYSYMBOL_and_expression = 141,           /* and_expression  */
  YYSYMBOL_exclusive_or_expression = 142,  /* exclusive_or_expression  */
  YYSYMBOL_inclusive_or_expression = 143,  /* inclusive_or_expression  */
  YYSYMBOL_logical_and_expression = 144,   /* logical_and_expression  */
  YYSYMBOL_145_1 = 145,                    /* $@1  */
  YYSYMBOL_logical_or_expression = 146,    /* logical_or_expression  */
  YYSYMBOL_147_2 = 147,                    /* $@2  */
  YYSYMBOL_conditional_expression = 148,   /* conditional_expression  */
  YYSYMBOL_assignment_expression = 149,    /* assignment_expression  */
  YYSYMBOL_assignment_operator = 150,      /* assignment_operator  */
  YYSYMBOL_expression = 151,               /* expression  */
  YYSYMBOL_constant_expression = 152,      /* constant_expression  */
  YYSYMBOL_declaration = 153,              /* declaration  */
  YYSYMBOL_declaration_specifiers = 154,   /* declaration_specifiers  */
  YYSYMBOL_init_declarator_list = 155,     /* init_declarator_list  */
  YYSYMBOL_init_declarator = 156,          /* init_declarator  */
  YYSYMBOL_storage_class_specifier = 157,  /* storage_class_specifier  */
  YYSYMBOL_type_specifier = 158,           /* type_specifier  */
  YYSYMBOL_struct_or_union_specifier = 159, /* struct_or_union_specifier  */
  YYSYMBOL_160_3 = 160,                    /* $@3  */
  YYSYMBOL_161_4 = 161,                    /* $@4  */
  YYSYMBOL_struct_or_union = 162,          /* struct_or_union  */
  YYSYMBOL_struct_declaration_list = 163,  /* struct_declaration_list  */
  YYSYMBOL_struct_declaration = 164,       /* struct_declaration  */
  YYSYMBOL_specifier_qualifier_list = 165, /* specifier_qualifier_list  */
  YYSYMBOL_struct_declarator_list = 166,   /* struct_declarator_list  */
  YYSYMBOL_struct_declarator = 167,        /* struct_declarator  */
  YYSYMBOL_enum_specifier = 168,           /* enum_specifier  */
  YYSYMBOL_enumerator_list = 169,          /* enumerator_list  */
  YYSYMBOL_enumerator = 170,               /* enumerator  */
  YYSYMBOL_type_qualifier = 171,           /* type_qualifier  */
  YYSYMBOL_declarator = 172,               /* declarator  */
  YYSYMBOL_direct_declarator = 173,        /* direct_declarator  */
  YYSYMBOL_174_5 = 174,                    /* $@5  */
  YYSYMBOL_175_6 = 175,                    /* $@6  */
  YYSYMBOL_pointer = 176,                  /* pointer  */
  YYSYMBOL_type_qualifier_list = 177,      /* type_qualifier_list  */
  YYSYMBOL_parameter_type_list = 178,      /* parameter_type_list  */
  YYSYMBOL_parameter_list = 179,           /* parameter_list  */
  YYSYMBOL_parameter_declaration = 180,    /* parameter_declaration  */
  YYSYMBOL_identifier_list = 181,          /* identifier_list  */
  YYSYMBOL_type_name = 182,                /* type_name  */
  YYSYMBOL_abstract_declarator = 183,      /* abstract_declarator  */
  YYSYMBOL_direct_abstract_declarator = 184, /* direct_abstract_declarator  */
  YYSYMBOL_initializer = 185,              /* initializer  */
  YYSYMBOL_initializer_list = 186,         /* initializer_list  */
  YYSYMBOL_statement = 187,                /* statement  */
  YYSYMBOL_labeled_statement = 188,        /* labeled_statement  */
  YYSYMBOL_compound_statement = 189,       /* compound_statement  */
  YYSYMBOL_190_7 = 190,                    /* $@7  */
  YYSYMBOL_191_8 = 191,                    /* $@8  */
  YYSYMBOL_compound_statement_no_scope = 192, /* compound_statement_no_scope  */
  YYSYMBOL_block_item_list = 193,          /* block_item_list  */
  YYSYMBOL_194_9 = 194,                    /* $@9  */
  YYSYMBOL_block_item = 195,               /* block_item  */
  YYSYMBOL_expression_statement = 196,     /* expression_statement  */
  YYSYMBOL_selection_statement = 197,      /* selection_statement  */
  YYSYMBOL_198_10 = 198,                   /* $@10  */
  YYSYMBOL_iteration_statement = 199,      /* iteration_statement  */
  YYSYMBOL_200_11 = 200,                   /* $@11  */
  YYSYMBOL_201_12 = 201,                   /* $@12  */
  YYSYMBOL_202_13 = 202,                   /* $@13  */
  YYSYMBOL_203_14 = 203,                   /* $@14  */
  YYSYMBOL_204_15 = 204,                   /* $@15  */
  YYSYMBOL_205_16 = 205,                   /* $@16  */
  YYSYMBOL_for_nonterm = 206,              /* for_nonterm  */
  YYSYMBOL_jump_statement = 207,           /* jump_statement  */
  YYSYMBOL_translation_unit = 208,         /* translation_unit  */
  YYSYMBOL_external_declaration = 209,     /* external_declaration  */
  YYSYMBOL_function_definition = 210,      /* function_definition  */
  YYSYMBOL_M_label = 211,                  /* M_label  */
  YYSYMBOL_M_GOTO = 212,                   /* M_GOTO  */
  YYSYMBOL_M_FALSE = 213                   /* M_FALSE  */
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
typedef yytype_int16 yy_state_t;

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

#if 1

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
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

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
#define YYFINAL  49
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1701

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  129
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  85
/* YYNRULES -- Number of rules.  */
#define YYNRULES  235
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  397

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   359


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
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
      95,    96,    97,    98,    99,   100,   101,   102,   127,   128
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   232,   232,   253,   261,   269,   277,   286,   290,   293,
     312,   325,   342,   355,   356,   369,   384,   389,   395,   396,
     410,   424,   437,   438,   442,   443,   444,   445,   446,   447,
     451,   452,   458,   459,   488,   516,   547,   548,   577,   609,
     610,   638,   669,   670,   698,   726,   753,   784,   785,   809,
     836,   837,   867,   868,   898,   899,   929,   930,   930,   960,
     961,   961,   991,   992,  1000,  1004,  1035,  1036,  1037,  1038,
    1039,  1040,  1041,  1042,  1043,  1044,  1045,  1049,  1050,  1056,
    1060,  1061,  1072,  1075,  1076,  1080,  1081,  1082,  1086,  1092,
    1101,  1106,  1118,  1119,  1120,  1121,  1122,  1126,  1127,  1128,
    1129,  1130,  1131,  1132,  1133,  1134,  1135,  1136,  1137,  1141,
    1141,  1159,  1159,  1167,  1176,  1177,  1181,  1185,  1198,  1217,
    1218,  1219,  1220,  1224,  1227,  1233,  1235,  1236,  1241,  1248,
    1256,  1264,  1268,  1276,  1280,  1289,  1290,  1294,  1301,  1307,
    1312,  1313,  1318,  1324,  1324,  1331,  1335,  1335,  1343,  1344,
    1345,  1346,  1350,  1351,  1355,  1359,  1368,  1373,  1381,  1388,
    1389,  1393,  1394,  1398,  1399,  1403,  1404,  1405,  1409,  1410,
    1411,  1412,  1413,  1414,  1415,  1416,  1417,  1421,  1425,  1426,
    1430,  1434,  1438,  1439,  1440,  1445,  1446,  1447,  1451,  1461,
    1471,  1484,  1483,  1493,  1493,  1508,  1513,  1522,  1526,  1526,
    1533,  1534,  1537,  1541,  1542,  1546,  1557,  1569,  1569,  1622,
    1621,  1635,  1635,  1647,  1647,  1658,  1658,  1669,  1669,  1681,
    1681,  1704,  1708,  1712,  1721,  1729,  1745,  1766,  1767,  1771,
    1772,  1773,  1777,  1790,  1791,  1792
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "ALIGNAS", "ALIGNOF",
  "ASM", "AUTO", "BOOL", "BREAK", "CASE", "CHAR", "CHAR16_T", "CHAR32_T",
  "CLASS", "CONST", "CONST_CAST", "CONSTEXPR", "CONTINUE", "DECLTYPE",
  "DEFAULT", "DELETE", "DO", "DOUBLE", "DYNAMIC_CAST", "ELSE", "ENUM",
  "EXPLICIT", "EXPORT", "EXTERN", "FALSE", "FLOAT", "FOR", "FRIEND",
  "GOTO", "IF", "INLINE", "INT", "LONG", "MUTABLE", "NAMESPACE", "NEW",
  "NOEXCEPT", "NULLPTR", "OPERATOR", "PRIVATE", "PROTECTED", "PUBLIC",
  "REGISTER", "REINTERPRET_CAST", "RETURN", "SHORT", "SIGNED", "SIZEOF",
  "STATIC", "STATIC_ASSERT", "STATIC_CAST", "STRUCT", "SWITCH", "TEMPLATE",
  "THIS", "THREAD_LOCAL", "TRUE", "TYPEDEF", "TYPEID", "TYPE_NAME",
  "UNION", "UNSIGNED", "USING", "VOID", "VIRTUAL", "VOLATILE", "WCHAR_T",
  "WHILE", "UNTIL", "CONSTANT", "CHAR_LITERAL", "STRING_LITERAL",
  "DECIMAL", "ELLIPSIS", "SCOPE_RESOLUTION", "LEFT_OP", "RIGHT_OP",
  "ADD_ASSIGN", "SUB_ASSIGN", "MUL_ASSIGN", "DIV_ASSIGN", "MOD_ASSIGN",
  "XOR_ASSIGN", "AND_ASSIGN", "OR_ASSIGN", "LEFT_ASSIGN", "RIGHT_ASSIGN",
  "EQ_OP", "NE_OP", "LE_OP", "GE_OP", "AND_OP", "OR_OP", "INC_OP",
  "DEC_OP", "PTR_OP", "POINTER_MEMBER_ACCESS", "MEMBER_POINTER_ACCESS",
  "'<'", "'>'", "'='", "'+'", "'-'", "'*'", "'/'", "'%'", "'^'", "'~'",
  "'&'", "'|'", "'!'", "'?'", "'.'", "','", "';'", "':'", "'('", "')'",
  "'{'", "'}'", "'['", "']'", "IDENTIFIER", "THEN", "$accept",
  "primary_expression", "postfix_expression", "argument_expression_list",
  "unary_expression", "unary_operator", "cast_expression",
  "multiplicative_expression", "additive_expression", "shift_expression",
  "relational_expression", "equality_expression", "and_expression",
  "exclusive_or_expression", "inclusive_or_expression",
  "logical_and_expression", "$@1", "logical_or_expression", "$@2",
  "conditional_expression", "assignment_expression", "assignment_operator",
  "expression", "constant_expression", "declaration",
  "declaration_specifiers", "init_declarator_list", "init_declarator",
  "storage_class_specifier", "type_specifier", "struct_or_union_specifier",
  "$@3", "$@4", "struct_or_union", "struct_declaration_list",
  "struct_declaration", "specifier_qualifier_list",
  "struct_declarator_list", "struct_declarator", "enum_specifier",
  "enumerator_list", "enumerator", "type_qualifier", "declarator",
  "direct_declarator", "$@5", "$@6", "pointer", "type_qualifier_list",
  "parameter_type_list", "parameter_list", "parameter_declaration",
  "identifier_list", "type_name", "abstract_declarator",
  "direct_abstract_declarator", "initializer", "initializer_list",
  "statement", "labeled_statement", "compound_statement", "$@7", "$@8",
  "compound_statement_no_scope", "block_item_list", "$@9", "block_item",
  "expression_statement", "selection_statement", "$@10",
  "iteration_statement", "$@11", "$@12", "$@13", "$@14", "$@15", "$@16",
  "for_nonterm", "jump_statement", "translation_unit",
  "external_declaration", "function_definition", "M_label", "M_GOTO",
  "M_FALSE", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-333)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-218)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    1554,  -333,  -333,  -333,  -333,  -333,  -333,    15,  -333,  -333,
    -333,  -333,  -333,  -333,  -333,  -333,  -333,  -333,  -333,  -333,
    -333,  -333,  -333,   -33,  1607,  1607,  -333,    27,  -333,  1607,
    1501,  -333,  -333,  -105,   -89,    -5,  -333,    -7,  -333,   -83,
    -333,   -60,   -43,   -84,  -333,  -333,  -333,   -72,  -333,  -333,
    -333,   -15,   -45,  -333,  -105,  -333,  -333,    -5,   -29,    -7,
    -333,  1025,   313,  -333,   -18,  1052,   -43,  1631,  -333,  1290,
    -105,  -333,   -37,  -333,  -333,  -333,  -333,    17,  1301,  -333,
    -333,  -333,  -333,  1349,  1349,  -333,  -333,  -333,  -333,  -333,
    -333,   700,  1025,  -333,  -333,   -51,   309,  1290,  -333,    84,
      21,    80,    41,   104,    36,    19,    71,    44,   -70,  -333,
    -333,  -333,  -333,    85,  1290,    87,    35,  -333,  -333,    83,
      92,  1095,    94,  -333,  -333,    98,  -333,   117,  -333,    82,
    -333,   -33,  -333,  -333,  -333,   100,  -333,  -333,  -333,  -333,
     119,  -333,  -333,  1607,   116,   -54,  -333,  -333,  -333,   115,
    1631,   899,  -333,   -66,  1631,  1631,  -333,  -333,  -333,   700,
    -333,  1290,  -333,  -333,   -11,    16,   120,  -333,   -16,  -333,
    -333,   121,   122,  1122,  1290,  -333,  -333,  -333,  -333,  -333,
    -333,  -333,  -333,  -333,  -333,  -333,  1290,  -333,  1290,  1290,
    1290,  1290,  1290,  1290,  1290,  1290,  1290,  1290,  1290,  1290,
    1290,  1290,  1290,  1290,  -333,  -333,  1290,  -333,   123,  -333,
    -333,  -333,   125,  1290,  -333,    90,  1290,   129,   130,   437,
    -333,  1290,  -333,  -333,   437,   541,     4,   131,   137,  -333,
    -333,   132,  -333,  -333,  -333,  -333,  -333,  1290,   108,  -333,
     140,  -333,   952,   139,  -333,   875,  1165,    31,  -333,    37,
    1290,   982,  -333,  -333,  -333,  -333,    68,  -333,   -98,  -333,
    -333,  -333,  -333,    84,    84,    21,    21,    80,    80,    80,
      80,    41,    41,   104,    36,    19,  1290,  1290,     1,  -333,
     771,   771,  -333,   144,  -333,    69,  -333,  -333,   142,   771,
    -333,  -333,  -333,  -333,   636,  -333,    26,  -333,  -333,  1444,
    -333,  -333,   -66,  -333,  1290,  -333,  -333,  -333,   145,   146,
    -333,   138,    37,   999,  1207,  -333,  -333,  -333,  1290,  -333,
    -333,    71,    44,  1290,   437,  -333,   197,   148,  -333,  1290,
    -333,  -333,  1233,  1233,  -333,  -333,  -333,  -333,  -333,  -333,
    -333,  -333,   149,  -333,   147,  -333,  -333,  -333,   151,  -333,
     771,   144,   153,   154,  -333,  -333,  -333,   771,  -333,   155,
     158,  -333,   160,  -333,  1290,   259,  -333,  -333,  -333,  -333,
    -333,   144,  -333,   771,   771,  1290,   771,  1290,   162,  -333,
    -333,  -333,   144,  -333,   144,   169,   771,   170,   173,  -333,
    -333,  -333,  -333,   771,   771,  -333,  -333
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,   231,    95,   106,    98,   135,   103,     0,    93,   102,
     100,   101,    96,    99,   104,    94,   114,    92,   115,   105,
      97,   136,   230,     0,    83,    84,   107,     0,   108,    86,
       0,   227,   229,     0,   130,   148,    80,     0,   139,     0,
      88,    90,   138,     0,    82,    85,   111,   113,    87,     1,
     228,   133,     0,   131,     0,   152,   150,   149,     0,     0,
      81,     0,     0,   232,   143,     0,   137,     0,   109,     0,
       0,   128,     0,   153,   151,   140,    89,    90,     0,     3,
       5,     6,     4,     0,     0,    26,    27,    25,    28,    24,
      29,     0,     0,     2,     8,    18,    30,     0,    32,    36,
      39,    42,    47,    50,    52,    54,    56,    59,    62,    64,
     177,    91,   202,     0,     0,     0,     0,   211,   221,     0,
       0,     0,     0,   209,   203,   193,   195,     2,    77,     0,
     200,     0,   201,   182,   183,   198,   197,   184,   185,   186,
       0,   187,   161,     0,     0,     0,   142,    30,    79,     0,
     120,     0,   116,     0,   122,     0,   134,   132,   129,     0,
      22,     0,    19,    20,     0,   163,     0,   180,     0,    14,
      15,     0,     0,     0,     0,    70,    71,    67,    68,    69,
      75,    74,    76,    72,    73,    66,     0,    21,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    57,    60,     0,   224,     0,   223,
     233,   233,     0,     0,   225,     0,     0,     0,     0,     0,
     233,     0,   204,   196,     0,     0,   160,     0,   154,   156,
     147,     0,   145,   141,   119,   112,   117,     0,     0,   123,
     125,   121,     0,     0,     7,     0,     0,   165,   164,   166,
       0,     0,   178,    13,    12,    10,     0,    16,     0,    65,
      33,    34,    35,    37,    38,    40,    41,    45,    46,    43,
      44,    48,    49,    51,    53,    55,     0,     0,     0,   233,
       0,     0,   222,   235,   226,     0,   233,   192,   198,     0,
      78,   199,   233,   233,     0,   158,   165,   159,   144,     0,
     162,   126,     0,   118,     0,   110,    23,   173,     0,     0,
     169,     0,   167,     0,     0,    31,   179,   181,     0,    11,
       9,    58,    61,     0,     0,   190,     0,     0,   207,     0,
     194,   188,     0,     0,   155,   157,   124,   127,   174,   168,
     170,   175,     0,   171,     0,    17,    63,   189,     0,   233,
       0,   235,   219,   215,   176,   172,   233,     0,   208,     0,
       0,   234,     0,   234,     0,   205,   233,   233,   233,   233,
     233,   235,   234,     0,     0,     0,     0,     0,     0,   233,
     210,   218,   234,   214,   234,     0,     0,     0,     0,   212,
     206,   233,   233,     0,     0,   220,   216
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -333,  -333,  -333,  -333,   -25,  -333,   -91,    40,    42,    22,
      34,    95,    89,    97,    25,    20,  -333,  -333,  -333,   -58,
     -40,  -333,   -90,   -57,     3,     0,  -333,   243,  -333,   -59,
    -333,  -333,  -333,  -333,   156,  -136,   -74,  -333,     6,  -333,
     255,   240,    48,   -21,   -38,  -333,  -333,   -31,  -333,  -129,
    -333,    13,  -333,   159,  -149,  -229,   -69,  -333,   251,  -333,
    -333,  -333,  -333,  -333,    96,  -333,  -211,  -215,  -333,  -333,
    -333,  -333,  -333,  -333,  -333,  -333,  -333,  -333,  -333,  -333,
     287,  -333,   -63,  -322,  -332
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,    94,    95,   256,    96,    97,    98,    99,   100,   101,
     102,   103,   104,   105,   106,   107,   276,   108,   277,   109,
     128,   186,   129,   149,   130,   131,    39,    40,    24,    25,
      26,   155,    67,    27,   151,   152,   153,   238,   239,    28,
      52,    53,    29,    58,    42,   143,   144,    43,    57,   308,
     228,   229,   145,   166,   309,   249,   111,   168,   132,   133,
     134,   218,   219,    63,   135,   224,   136,   137,   138,   350,
     139,   217,   211,   362,   363,   360,   361,   140,   141,    30,
      31,    32,   280,   368,   327
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      23,   164,    41,    22,    56,    66,   187,   148,   150,     5,
     293,   148,   156,   291,   227,   236,   248,   165,   312,   359,
     221,   110,    51,   167,    44,    45,    74,   205,   320,    48,
      23,   215,   150,    22,    54,    59,    60,    37,    77,   378,
     147,   370,    35,    38,   147,    61,   206,   169,   170,   171,
     379,    68,   110,   160,   237,    37,   148,   208,   162,   163,
     387,    38,   388,    62,   231,    21,   172,   312,   232,   164,
     173,   164,   147,    70,   174,    35,   234,   297,    64,    71,
     241,    70,    65,    55,   258,   165,    36,   158,    37,   147,
      69,   150,   150,    75,    38,   150,   150,   260,   261,   262,
     150,    35,   251,    35,  -146,    73,   236,   221,   252,   142,
      77,   244,    35,   347,    37,   154,   278,   352,   353,   221,
      38,   323,    61,   283,    35,   294,   285,   191,   192,   246,
     202,    38,   240,   257,   247,   195,   196,   245,    33,   154,
     204,   246,    34,   226,   197,   198,   259,   294,   281,   201,
      46,   246,   245,    38,    47,   210,   246,   289,   313,   315,
     193,   194,   314,   147,   147,   147,   147,   147,   147,   147,
     147,   147,   147,   147,   147,   147,   147,   147,   147,   148,
     301,   290,   317,   150,   342,   203,   318,   221,   148,   311,
     319,   328,   188,   189,   190,   296,   199,   200,   154,   154,
     221,   222,   154,   154,   207,   295,   209,   154,   221,   284,
     212,   110,   147,   213,   247,   216,   324,   267,   268,   269,
     270,   147,  -191,   329,   223,   147,   302,   303,   292,   332,
     333,   263,   264,   271,   272,   265,   266,   220,   230,   351,
     225,   233,   250,   279,   282,   226,   148,   337,   253,   254,
     286,   147,   147,   298,   287,   299,   148,   344,    66,   300,
     304,   306,   221,   296,   340,   346,   330,   338,   339,   348,
     349,   354,   356,   355,   371,  -217,  -213,   366,   345,   147,
     367,   240,   369,   372,   385,   382,   357,   384,   389,   147,
     154,   274,   391,   364,   226,   392,   273,   322,   147,   226,
     275,   321,    76,   373,   374,   375,   376,   377,   336,    72,
     157,   242,   335,   226,   112,   288,   386,    50,   243,     2,
       3,   113,   114,     4,     0,     0,     0,     5,   393,   394,
     115,     0,   116,     0,   117,     6,     0,     0,     7,     0,
       0,     8,     0,     9,   118,     0,   119,   120,     0,    10,
      11,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      12,     0,   121,    13,    14,    78,    15,     0,     0,    16,
     122,     0,     0,     0,     0,    17,     0,     0,    18,    19,
       0,    20,     0,    21,     0,   123,     0,    79,    80,    81,
      82,   175,   176,   177,   178,   179,   180,   181,   182,   183,
     184,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    83,    84,     0,   185,     0,     0,     0,     0,    85,
      86,    87,     0,     0,     0,    88,    89,     0,    90,     0,
       0,     0,   124,     0,    91,     0,   125,   126,   112,     0,
     127,     0,     0,     2,     3,   113,   114,     4,     0,     0,
       0,     5,     0,     0,   115,     0,   116,     0,   117,     6,
       0,     0,     7,     0,     0,     8,     0,     9,   118,     0,
     119,   120,     0,    10,    11,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    12,     0,   121,    13,    14,    78,
      15,     0,     0,    16,   122,     0,     0,     0,     0,    17,
       0,     0,    18,    19,     0,    20,     0,    21,     0,   123,
       0,    79,    80,    81,    82,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   325,   326,     0,     0,    83,    84,     0,     0,     0,
     331,     0,     0,    85,    86,    87,     0,     2,     3,    88,
      89,     4,    90,     0,     0,     5,   124,     0,    91,     0,
     125,     0,     0,     6,   127,     0,     7,     0,     0,     8,
       0,     9,     0,     0,     0,     0,     0,    10,    11,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    12,     0,
       0,    13,    14,    78,    15,     0,     0,    16,     0,     0,
       0,   358,     0,    17,     0,     0,    18,    19,   365,    20,
       0,    21,     0,     0,     0,    79,    80,    81,    82,     0,
       0,     0,     0,     0,   380,   381,     0,   383,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   390,     0,    83,
      84,     0,     2,     3,   395,   396,     4,    85,    86,    87,
       5,     0,     0,    88,    89,     0,    90,     0,     6,     0,
     124,     7,    91,     0,     8,     0,     9,     0,    93,     0,
       0,     0,    10,    11,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    12,     0,     0,    13,    14,     0,    15,
       0,     0,    16,     0,     0,     0,     0,     0,    17,     0,
       0,    18,    19,     0,    20,     0,    21,     3,     0,     0,
       4,     0,     0,     0,     5,     0,     0,     0,     0,     0,
       0,     0,     6,     0,     0,     7,     0,     0,     0,     0,
       9,     0,     0,     0,     0,     0,    10,    11,     0,     0,
       0,     0,     0,     0,    35,     0,     0,     0,     0,     0,
      13,    14,    78,     0,     0,     0,    16,   294,   307,     0,
       0,   246,     0,    38,     0,    18,    19,     0,    20,     0,
      21,     0,     0,     0,    79,    80,    81,    82,     0,   113,
     114,     0,     0,     0,     0,     0,     0,     0,   115,     0,
     116,     0,   117,     0,     0,     0,     0,     0,    83,    84,
       0,     0,   118,     0,   119,   120,    85,    86,    87,     0,
       0,     0,    88,    89,     0,    90,     0,     0,     0,     0,
     121,    91,     0,    78,     0,     0,     0,    93,   122,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   123,     0,    79,    80,    81,    82,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    83,
      84,     0,     0,     0,     0,     0,     0,    85,    86,    87,
       0,     2,     3,    88,    89,     4,    90,     0,     0,     5,
     124,     0,    91,     0,   125,     0,     0,     6,   127,     0,
       7,     0,     0,     8,     0,     9,     3,     0,     0,     4,
       0,    10,    11,     5,     0,     0,     0,     0,     0,     0,
       0,     6,    12,     0,     7,    13,    14,     0,    15,     9,
       0,    16,     0,     0,     0,    10,    11,    17,     0,     0,
      18,    19,     0,    20,     0,    21,     0,     0,     0,    13,
      14,     0,     0,     0,     0,    16,     0,     0,     0,     3,
       0,     0,     4,     0,    18,    19,     5,    20,     0,    21,
       0,     0,     0,     0,     6,     0,     0,     7,     0,     0,
       0,     0,     9,    35,     0,     0,     0,     0,    10,    11,
       0,     0,     0,     0,     0,     0,   245,   307,     0,     0,
     246,     0,    13,    14,     0,     2,     3,     0,    16,     4,
       0,     0,     0,     5,     0,     0,     0,    18,    19,     0,
      20,     6,    21,   235,     7,     0,     0,     8,     0,     9,
       0,     0,     0,     0,    78,    10,    11,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    12,     0,     0,    13,
      14,     0,    15,     0,     0,    16,    79,    80,    81,    82,
       0,    17,     0,     0,    18,    19,     0,    20,     0,    21,
       0,     0,     0,     0,     0,     0,   305,    78,     0,     0,
      83,    84,     0,     0,     0,     0,     0,     0,    85,    86,
      87,     0,     0,     0,    88,    89,     0,    90,     0,    79,
      80,    81,    82,    91,    78,    92,   316,     0,     0,    93,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   341,     0,    83,    84,     0,    79,    80,    81,    82,
       0,    85,    86,    87,     0,     0,     0,    88,    89,     0,
      90,     0,     0,     0,     0,     0,    91,    78,    92,     0,
      83,    84,    93,     0,     0,     0,     0,     0,    85,    86,
      87,     0,     0,     0,    88,    89,     0,    90,     0,    79,
      80,    81,    82,    91,    78,     0,     0,     0,   146,    93,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    83,    84,     0,    79,    80,    81,    82,
       0,    85,    86,    87,     0,     0,     0,    88,    89,     0,
      90,     0,     0,     0,   214,     0,    91,    78,     0,     0,
      83,    84,    93,     0,     0,     0,     0,     0,    85,    86,
      87,     0,     0,     0,    88,    89,     0,    90,     0,    79,
      80,    81,    82,    91,   255,     0,     0,     0,     0,    93,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    78,
       0,     0,     0,    83,    84,     0,     0,     0,     0,     0,
       0,    85,    86,    87,     0,     0,     0,    88,    89,     0,
      90,    79,    80,    81,    82,    78,    91,     0,     0,     0,
       0,   310,    93,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    83,    84,    79,    80,    81,
      82,     0,     0,    85,    86,    87,     0,     0,     0,    88,
      89,     0,    90,     0,     0,     0,     0,     0,    91,     0,
       0,    83,    84,   343,    93,     0,     0,     0,     0,    85,
      86,    87,    78,     0,     0,    88,    89,     0,    90,     0,
       0,     0,   124,    78,    91,     0,     0,     0,     0,     0,
      93,     0,     0,     0,    79,    80,    81,    82,     0,     0,
       0,     0,     0,     0,     0,    79,    80,    81,    82,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    83,    84,
       0,     0,     0,     0,     0,     0,    85,    86,    87,    83,
      84,    78,    88,    89,     0,    90,     0,    85,    86,    87,
       0,    91,     0,    88,    89,     0,    90,    93,     0,     0,
       0,     0,   159,    79,    80,    81,    82,     0,    93,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    83,    84,     0,
       2,     3,     0,     0,     4,    85,    86,    87,     5,     0,
       0,    88,    89,     0,    90,     0,     6,     0,     0,     7,
     161,     0,     8,     0,     9,     0,    93,     0,     0,     0,
      10,    11,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    12,     0,     0,    13,    14,     0,    15,     0,     0,
      16,    49,     1,     0,     0,     0,    17,     2,     3,    18,
      19,     4,    20,     0,    21,     5,     0,     0,     0,     0,
       0,     0,   334,     6,     0,     0,     7,     0,     0,     8,
       0,     9,     0,     0,     0,     0,     0,    10,    11,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    12,     0,
       0,    13,    14,     0,    15,     1,     0,    16,     0,     0,
       2,     3,     0,    17,     4,     0,    18,    19,     5,    20,
       0,    21,     0,     0,     0,     0,     6,     0,     0,     7,
       0,     0,     8,     0,     9,     0,     0,     0,     0,     0,
      10,    11,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    12,     0,     0,    13,    14,     0,    15,     0,     0,
      16,     0,     0,     2,     3,     0,    17,     4,     0,    18,
      19,     5,    20,     0,    21,     0,     0,     0,     0,     6,
       0,     0,     7,     0,     0,     8,     0,     9,     3,     0,
       0,     4,     0,    10,    11,     5,     0,     0,     0,     0,
       0,     0,     0,     6,    12,     0,     7,    13,    14,     0,
      15,     9,     0,    16,     0,     0,     0,    10,    11,    17,
       0,     0,    18,    19,     0,    20,     0,    21,     0,     0,
       0,    13,    14,     0,     0,     0,     0,    16,     0,     0,
       0,     0,     0,     0,     0,     0,    18,    19,     0,    20,
       0,    21
};

static const yytype_int16 yycheck[] =
{
       0,    91,    23,     0,    35,    43,    97,    65,    67,    14,
     225,    69,    69,   224,   143,   151,   165,    91,   247,   351,
     118,    61,   127,    92,    24,    25,    57,    97,   126,    29,
      30,   121,    91,    30,   123,   118,   119,   121,    59,   371,
      65,   363,   108,   127,    69,   105,   116,    98,    99,   100,
     372,   123,    92,    78,   120,   121,   114,   114,    83,    84,
     382,   127,   384,   123,   118,    70,   117,   296,   122,   159,
     121,   161,    97,   118,   125,   108,   150,   226,   121,   124,
     154,   118,   125,    35,   174,   159,   119,   124,   121,   114,
     105,   150,   151,   122,   127,   154,   155,   188,   189,   190,
     159,   108,   118,   108,   122,    57,   242,   118,   124,   127,
     131,   122,   108,   324,   121,    67,   206,   332,   333,   118,
     127,   120,   105,   213,   108,   121,   216,   106,   107,   125,
     111,   127,   153,   173,   165,    94,    95,   121,   123,    91,
      96,   125,   127,   143,   103,   104,   186,   121,   211,   113,
     123,   125,   121,   127,   127,   120,   125,   220,   121,   250,
      80,    81,   125,   188,   189,   190,   191,   192,   193,   194,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   237,
     237,   221,   251,   242,   313,   114,   118,   118,   246,   246,
     122,   122,   108,   109,   110,   226,    92,    93,   150,   151,
     118,   119,   154,   155,   119,   226,   119,   159,   118,   119,
     127,   251,   237,   121,   245,   121,   279,   195,   196,   197,
     198,   246,   124,   286,   124,   250,   118,   119,   225,   292,
     293,   191,   192,   199,   200,   193,   194,   120,   122,   329,
     121,   126,   122,   120,   119,   245,   304,   304,   127,   127,
     121,   276,   277,   122,   124,   118,   314,   314,   296,   127,
     120,   122,   118,   294,   126,   323,   124,   122,   122,    72,
     122,   122,   121,   126,   364,   122,   122,   122,   318,   304,
     122,   302,   122,    24,   122,   375,   349,   377,   119,   314,
     242,   202,   122,   356,   294,   122,   201,   277,   323,   299,
     203,   276,    59,   366,   367,   368,   369,   370,   302,    54,
      70,   155,   299,   313,     1,   219,   379,    30,   159,     6,
       7,     8,     9,    10,    -1,    -1,    -1,    14,   391,   392,
      17,    -1,    19,    -1,    21,    22,    -1,    -1,    25,    -1,
      -1,    28,    -1,    30,    31,    -1,    33,    34,    -1,    36,
      37,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      47,    -1,    49,    50,    51,    52,    53,    -1,    -1,    56,
      57,    -1,    -1,    -1,    -1,    62,    -1,    -1,    65,    66,
      -1,    68,    -1,    70,    -1,    72,    -1,    74,    75,    76,
      77,    82,    83,    84,    85,    86,    87,    88,    89,    90,
      91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    98,    99,    -1,   105,    -1,    -1,    -1,    -1,   106,
     107,   108,    -1,    -1,    -1,   112,   113,    -1,   115,    -1,
      -1,    -1,   119,    -1,   121,    -1,   123,   124,     1,    -1,
     127,    -1,    -1,     6,     7,     8,     9,    10,    -1,    -1,
      -1,    14,    -1,    -1,    17,    -1,    19,    -1,    21,    22,
      -1,    -1,    25,    -1,    -1,    28,    -1,    30,    31,    -1,
      33,    34,    -1,    36,    37,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    47,    -1,    49,    50,    51,    52,
      53,    -1,    -1,    56,    57,    -1,    -1,    -1,    -1,    62,
      -1,    -1,    65,    66,    -1,    68,    -1,    70,    -1,    72,
      -1,    74,    75,    76,    77,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   280,   281,    -1,    -1,    98,    99,    -1,    -1,    -1,
     289,    -1,    -1,   106,   107,   108,    -1,     6,     7,   112,
     113,    10,   115,    -1,    -1,    14,   119,    -1,   121,    -1,
     123,    -1,    -1,    22,   127,    -1,    25,    -1,    -1,    28,
      -1,    30,    -1,    -1,    -1,    -1,    -1,    36,    37,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,    -1,
      -1,    50,    51,    52,    53,    -1,    -1,    56,    -1,    -1,
      -1,   350,    -1,    62,    -1,    -1,    65,    66,   357,    68,
      -1,    70,    -1,    -1,    -1,    74,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,   373,   374,    -1,   376,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   386,    -1,    98,
      99,    -1,     6,     7,   393,   394,    10,   106,   107,   108,
      14,    -1,    -1,   112,   113,    -1,   115,    -1,    22,    -1,
     119,    25,   121,    -1,    28,    -1,    30,    -1,   127,    -1,
      -1,    -1,    36,    37,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    47,    -1,    -1,    50,    51,    -1,    53,
      -1,    -1,    56,    -1,    -1,    -1,    -1,    -1,    62,    -1,
      -1,    65,    66,    -1,    68,    -1,    70,     7,    -1,    -1,
      10,    -1,    -1,    -1,    14,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    22,    -1,    -1,    25,    -1,    -1,    -1,    -1,
      30,    -1,    -1,    -1,    -1,    -1,    36,    37,    -1,    -1,
      -1,    -1,    -1,    -1,   108,    -1,    -1,    -1,    -1,    -1,
      50,    51,    52,    -1,    -1,    -1,    56,   121,   122,    -1,
      -1,   125,    -1,   127,    -1,    65,    66,    -1,    68,    -1,
      70,    -1,    -1,    -1,    74,    75,    76,    77,    -1,     8,
       9,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    17,    -1,
      19,    -1,    21,    -1,    -1,    -1,    -1,    -1,    98,    99,
      -1,    -1,    31,    -1,    33,    34,   106,   107,   108,    -1,
      -1,    -1,   112,   113,    -1,   115,    -1,    -1,    -1,    -1,
      49,   121,    -1,    52,    -1,    -1,    -1,   127,    57,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    -1,    74,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    98,
      99,    -1,    -1,    -1,    -1,    -1,    -1,   106,   107,   108,
      -1,     6,     7,   112,   113,    10,   115,    -1,    -1,    14,
     119,    -1,   121,    -1,   123,    -1,    -1,    22,   127,    -1,
      25,    -1,    -1,    28,    -1,    30,     7,    -1,    -1,    10,
      -1,    36,    37,    14,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    22,    47,    -1,    25,    50,    51,    -1,    53,    30,
      -1,    56,    -1,    -1,    -1,    36,    37,    62,    -1,    -1,
      65,    66,    -1,    68,    -1,    70,    -1,    -1,    -1,    50,
      51,    -1,    -1,    -1,    -1,    56,    -1,    -1,    -1,     7,
      -1,    -1,    10,    -1,    65,    66,    14,    68,    -1,    70,
      -1,    -1,    -1,    -1,    22,    -1,    -1,    25,    -1,    -1,
      -1,    -1,    30,   108,    -1,    -1,    -1,    -1,    36,    37,
      -1,    -1,    -1,    -1,    -1,    -1,   121,   122,    -1,    -1,
     125,    -1,    50,    51,    -1,     6,     7,    -1,    56,    10,
      -1,    -1,    -1,    14,    -1,    -1,    -1,    65,    66,    -1,
      68,    22,    70,   124,    25,    -1,    -1,    28,    -1,    30,
      -1,    -1,    -1,    -1,    52,    36,    37,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    47,    -1,    -1,    50,
      51,    -1,    53,    -1,    -1,    56,    74,    75,    76,    77,
      -1,    62,    -1,    -1,    65,    66,    -1,    68,    -1,    70,
      -1,    -1,    -1,    -1,    -1,    -1,   124,    52,    -1,    -1,
      98,    99,    -1,    -1,    -1,    -1,    -1,    -1,   106,   107,
     108,    -1,    -1,    -1,   112,   113,    -1,   115,    -1,    74,
      75,    76,    77,   121,    52,   123,   124,    -1,    -1,   127,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   122,    -1,    98,    99,    -1,    74,    75,    76,    77,
      -1,   106,   107,   108,    -1,    -1,    -1,   112,   113,    -1,
     115,    -1,    -1,    -1,    -1,    -1,   121,    52,   123,    -1,
      98,    99,   127,    -1,    -1,    -1,    -1,    -1,   106,   107,
     108,    -1,    -1,    -1,   112,   113,    -1,   115,    -1,    74,
      75,    76,    77,   121,    52,    -1,    -1,    -1,   126,   127,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    98,    99,    -1,    74,    75,    76,    77,
      -1,   106,   107,   108,    -1,    -1,    -1,   112,   113,    -1,
     115,    -1,    -1,    -1,   119,    -1,   121,    52,    -1,    -1,
      98,    99,   127,    -1,    -1,    -1,    -1,    -1,   106,   107,
     108,    -1,    -1,    -1,   112,   113,    -1,   115,    -1,    74,
      75,    76,    77,   121,   122,    -1,    -1,    -1,    -1,   127,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,
      -1,    -1,    -1,    98,    99,    -1,    -1,    -1,    -1,    -1,
      -1,   106,   107,   108,    -1,    -1,    -1,   112,   113,    -1,
     115,    74,    75,    76,    77,    52,   121,    -1,    -1,    -1,
      -1,   126,   127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    98,    99,    74,    75,    76,
      77,    -1,    -1,   106,   107,   108,    -1,    -1,    -1,   112,
     113,    -1,   115,    -1,    -1,    -1,    -1,    -1,   121,    -1,
      -1,    98,    99,   126,   127,    -1,    -1,    -1,    -1,   106,
     107,   108,    52,    -1,    -1,   112,   113,    -1,   115,    -1,
      -1,    -1,   119,    52,   121,    -1,    -1,    -1,    -1,    -1,
     127,    -1,    -1,    -1,    74,    75,    76,    77,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    74,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    98,    99,
      -1,    -1,    -1,    -1,    -1,    -1,   106,   107,   108,    98,
      99,    52,   112,   113,    -1,   115,    -1,   106,   107,   108,
      -1,   121,    -1,   112,   113,    -1,   115,   127,    -1,    -1,
      -1,    -1,   121,    74,    75,    76,    77,    -1,   127,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    98,    99,    -1,
       6,     7,    -1,    -1,    10,   106,   107,   108,    14,    -1,
      -1,   112,   113,    -1,   115,    -1,    22,    -1,    -1,    25,
     121,    -1,    28,    -1,    30,    -1,   127,    -1,    -1,    -1,
      36,    37,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    47,    -1,    -1,    50,    51,    -1,    53,    -1,    -1,
      56,     0,     1,    -1,    -1,    -1,    62,     6,     7,    65,
      66,    10,    68,    -1,    70,    14,    -1,    -1,    -1,    -1,
      -1,    -1,    78,    22,    -1,    -1,    25,    -1,    -1,    28,
      -1,    30,    -1,    -1,    -1,    -1,    -1,    36,    37,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,    -1,
      -1,    50,    51,    -1,    53,     1,    -1,    56,    -1,    -1,
       6,     7,    -1,    62,    10,    -1,    65,    66,    14,    68,
      -1,    70,    -1,    -1,    -1,    -1,    22,    -1,    -1,    25,
      -1,    -1,    28,    -1,    30,    -1,    -1,    -1,    -1,    -1,
      36,    37,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    47,    -1,    -1,    50,    51,    -1,    53,    -1,    -1,
      56,    -1,    -1,     6,     7,    -1,    62,    10,    -1,    65,
      66,    14,    68,    -1,    70,    -1,    -1,    -1,    -1,    22,
      -1,    -1,    25,    -1,    -1,    28,    -1,    30,     7,    -1,
      -1,    10,    -1,    36,    37,    14,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    22,    47,    -1,    25,    50,    51,    -1,
      53,    30,    -1,    56,    -1,    -1,    -1,    36,    37,    62,
      -1,    -1,    65,    66,    -1,    68,    -1,    70,    -1,    -1,
      -1,    50,    51,    -1,    -1,    -1,    -1,    56,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    65,    66,    -1,    68,
      -1,    70
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     1,     6,     7,    10,    14,    22,    25,    28,    30,
      36,    37,    47,    50,    51,    53,    56,    62,    65,    66,
      68,    70,   153,   154,   157,   158,   159,   162,   168,   171,
     208,   209,   210,   123,   127,   108,   119,   121,   127,   155,
     156,   172,   173,   176,   154,   154,   123,   127,   154,     0,
     209,   127,   169,   170,   123,   171,   176,   177,   172,   118,
     119,   105,   123,   192,   121,   125,   173,   161,   123,   105,
     118,   124,   169,   171,   176,   122,   156,   172,    52,    74,
      75,    76,    77,    98,    99,   106,   107,   108,   112,   113,
     115,   121,   123,   127,   130,   131,   133,   134,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   146,   148,
     149,   185,     1,     8,     9,    17,    19,    21,    31,    33,
      34,    49,    57,    72,   119,   123,   124,   127,   149,   151,
     153,   154,   187,   188,   189,   193,   195,   196,   197,   199,
     206,   207,   127,   174,   175,   181,   126,   133,   148,   152,
     158,   163,   164,   165,   171,   160,   152,   170,   124,   121,
     133,   121,   133,   133,   151,   165,   182,   185,   186,    98,
      99,   100,   117,   121,   125,    82,    83,    84,    85,    86,
      87,    88,    89,    90,    91,   105,   150,   135,   108,   109,
     110,   106,   107,    80,    81,    94,    95,   103,   104,    92,
      93,   113,   111,   114,    96,    97,   116,   119,   152,   119,
     120,   201,   127,   121,   119,   151,   121,   200,   190,   191,
     120,   118,   119,   124,   194,   121,   154,   178,   179,   180,
     122,   118,   122,   126,   165,   124,   164,   120,   166,   167,
     172,   165,   163,   182,   122,   121,   125,   176,   183,   184,
     122,   118,   124,   127,   127,   122,   132,   149,   151,   149,
     135,   135,   135,   136,   136,   137,   137,   138,   138,   138,
     138,   139,   139,   140,   141,   142,   145,   147,   151,   120,
     211,   211,   119,   151,   119,   151,   121,   124,   193,   211,
     149,   195,   153,   196,   121,   172,   176,   183,   122,   118,
     127,   152,   118,   119,   120,   124,   122,   122,   178,   183,
     126,   152,   184,   121,   125,   135,   124,   185,   118,   122,
     126,   143,   144,   120,   211,   187,   187,   213,   122,   211,
     124,   187,   211,   211,    78,   180,   167,   152,   122,   122,
     126,   122,   178,   126,   152,   149,   148,   195,    72,   122,
     198,   151,   196,   196,   122,   126,   121,   211,   187,   213,
     204,   205,   202,   203,   211,   187,   122,   122,   212,   122,
     212,   151,    24,   211,   211,   211,   211,   211,   213,   212,
     187,   187,   151,   187,   151,   122,   211,   212,   212,   119,
     187,   122,   122,   211,   211,   187,   187
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,   129,   130,   130,   130,   130,   130,   130,   131,   131,
     131,   131,   131,   131,   131,   131,   132,   132,   133,   133,
     133,   133,   133,   133,   134,   134,   134,   134,   134,   134,
     135,   135,   136,   136,   136,   136,   137,   137,   137,   138,
     138,   138,   139,   139,   139,   139,   139,   140,   140,   140,
     141,   141,   142,   142,   143,   143,   144,   145,   144,   146,
     147,   146,   148,   148,   149,   149,   150,   150,   150,   150,
     150,   150,   150,   150,   150,   150,   150,   151,   151,   152,
     153,   153,   154,   154,   154,   154,   154,   154,   155,   155,
     156,   156,   157,   157,   157,   157,   157,   158,   158,   158,
     158,   158,   158,   158,   158,   158,   158,   158,   158,   160,
     159,   161,   159,   159,   162,   162,   163,   163,   164,   165,
     165,   165,   165,   166,   166,   167,   167,   167,   168,   168,
     168,   169,   169,   170,   170,   171,   171,   172,   172,   173,
     173,   173,   173,   174,   173,   173,   175,   173,   176,   176,
     176,   176,   177,   177,   178,   178,   179,   179,   180,   180,
     180,   181,   181,   182,   182,   183,   183,   183,   184,   184,
     184,   184,   184,   184,   184,   184,   184,   185,   185,   185,
     186,   186,   187,   187,   187,   187,   187,   187,   188,   188,
     188,   190,   189,   191,   189,   192,   192,   193,   194,   193,
     195,   195,   195,   196,   196,   197,   197,   198,   197,   200,
     199,   201,   199,   202,   199,   203,   199,   204,   199,   205,
     199,   206,   207,   207,   207,   207,   207,   208,   208,   209,
     209,   209,   210,   211,   212,   213
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     1,     1,     1,     3,     1,     4,
       3,     4,     3,     3,     2,     2,     1,     3,     1,     2,
       2,     2,     2,     4,     1,     1,     1,     1,     1,     1,
       1,     4,     1,     3,     3,     3,     1,     3,     3,     1,
       3,     3,     1,     3,     3,     3,     3,     1,     3,     3,
       1,     3,     1,     3,     1,     3,     1,     0,     4,     1,
       0,     4,     1,     5,     1,     3,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     3,     1,
       2,     3,     2,     1,     1,     2,     1,     2,     1,     3,
       1,     3,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       6,     0,     5,     2,     1,     1,     1,     2,     3,     2,
       1,     2,     1,     1,     3,     1,     2,     3,     4,     5,
       2,     1,     3,     1,     3,     1,     1,     2,     1,     1,
       3,     4,     3,     0,     5,     4,     0,     4,     1,     2,
       2,     3,     1,     2,     1,     3,     1,     3,     2,     2,
       1,     1,     3,     1,     2,     1,     1,     2,     3,     2,
       3,     3,     4,     2,     3,     3,     4,     1,     3,     4,
       1,     3,     1,     1,     1,     1,     1,     1,     4,     5,
       4,     0,     3,     0,     4,     2,     3,     1,     0,     3,
       1,     1,     1,     1,     2,     7,    11,     0,     6,     0,
       9,     0,    11,     0,     9,     0,    13,     0,     9,     0,
      13,     1,     3,     2,     2,     2,     3,     1,     2,     1,
       1,     1,     3,     0,     0,     0
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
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
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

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
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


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


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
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
            else
              goto append;

          append:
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

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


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

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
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
  yychar = YYEMPTY;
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
  case 2: /* primary_expression: IDENTIFIER  */
#line 232 "parser.y"
                                { (yyval.node) = (yyvsp[0].node);
                        if((yyvsp[0].node)->value == "printf" || (yyvsp[0].node)->value == "scanf"){
                              (yyval.node)->res=new Address((yyvsp[0].node)->value,VAR);
                        }

                        else if(currentScope->lookup((yyvsp[0].node)->value) == nullptr ) {
                            if(globalScope->lookup((yyvsp[0].node)->value) == nullptr){
                              semanticError(("Variable " + (yyvsp[0].node)->value + " not declared").c_str(), yylineno);
                              (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
                              (yyval.node)->res=new Address((yyvsp[0].node)->value,VAR);  
                            }
                            else {
                              (yyval.node)->dataType = globalScope->lookup((yyvsp[0].node)->value)->type;
                              (yyval.node)->res=new Address((yyvsp[0].node)->value,VAR);
                            }
                          }
                          else {
                            (yyval.node)->dataType = currentScope->lookup((yyvsp[0].node)->value)->type;
                            (yyval.node)->res=new Address((yyvsp[0].node)->value,VAR);
                          }
                           }
#line 2244 "parser.tab.c"
    break;

  case 3: /* primary_expression: CONSTANT  */
#line 253 "parser.y"
                                { 
        (yyval.node) = (yyvsp[0].node); (yyval.node)->dataType = new Type(TypeKind::Primitive, "int", 4); 
        // Address* temp =create_new_temp_variable();
        // $1->res=new Address($1->value,constant);
        // emit("=", $1->res, nullptr, temp);
        // $$->res=temp;
        (yyval.node)->res=new Address((yyvsp[0].node)->value,constant);
        }
#line 2257 "parser.tab.c"
    break;

  case 4: /* primary_expression: DECIMAL  */
#line 261 "parser.y"
                                { 
        (yyval.node) = (yyvsp[0].node); (yyval.node)->dataType = new Type(TypeKind::Primitive, "float", 4);
        // Address* temp =create_new_temp_variable();
        // $1->res=new Address($1->value,constant);
        // emit("=", $1->res, nullptr, temp);
        // $$->res=temp;
       (yyval.node)->res=new Address((yyvsp[0].node)->value,constant);
         }
#line 2270 "parser.tab.c"
    break;

  case 5: /* primary_expression: CHAR_LITERAL  */
#line 269 "parser.y"
                                {
         (yyval.node) = (yyvsp[0].node); (yyval.node)->dataType = new Type(TypeKind::Primitive, "char", 1);
        //  Address* temp =create_new_temp_variable();
        //  $1->res=new Address($1->value,constant);
        //  emit("=", $1->res, nullptr, temp);
        //  $$->res=temp;
         (yyval.node)->res=new Address((yyvsp[0].node)->value,constant);
         }
#line 2283 "parser.tab.c"
    break;

  case 6: /* primary_expression: STRING_LITERAL  */
#line 277 "parser.y"
                        {
         (yyval.node) = (yyvsp[0].node); (yyval.node)->dataType = new Type(TypeKind::Primitive, charType, 1); (yyval.node)->isArray = true; 
        //  Address* temp =create_new_temp_variable();
        //  $1->res=new Address($1->value,constant);
        //   emit("=", $1->res, nullptr, temp);
        //   $$->res=temp;
           (yyval.node)->res=new Address((yyvsp[0].node)->value,constant);
            
    }
#line 2297 "parser.tab.c"
    break;

  case 7: /* primary_expression: '(' expression ')'  */
#line 286 "parser.y"
                        { (yyval.node) = (yyvsp[-1].node); (yyval.node)->dataType = (yyvsp[-1].node)->dataType; }
#line 2303 "parser.tab.c"
    break;

  case 8: /* postfix_expression: primary_expression  */
#line 290 "parser.y"
                         {
        (yyval.node) = (yyvsp[0].node);
        }
#line 2311 "parser.tab.c"
    break;

  case 9: /* postfix_expression: postfix_expression '[' expression ']'  */
#line 293 "parser.y"
                                            {
        (yyval.node) = new Node("postfix_epression","",0);
        (yyval.node)->addChild((yyvsp[-3].node));
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
        if((yyvsp[-1].node)->dataType->name != "int" && (yyvsp[-1].node)->dataType != shortType && (yyvsp[-1].node)->dataType != longType) {
            semanticError("Array index must be an constant", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else if(!(yyvsp[-3].node)->dataType->isArray){
            semanticError("Attempting to index a non-array variable", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else{
            (yyval.node)->dataType = (yyvsp[-3].node)->dataType;
            (yyval.node) = performArrayAccess((yyvsp[-3].node),(yyvsp[-1].node),(yyval.node));
        } 
    }
#line 2335 "parser.tab.c"
    break;

  case 10: /* postfix_expression: postfix_expression '(' ')'  */
#line 312 "parser.y"
                                   {
        (yyval.node) = new Node("postfix_epression","",0);
        (yyval.node)->addChild((yyvsp[-2].node));
        if(globalScope->lookup((yyvsp[-2].node)->value) != nullptr) {
            if(!globalScope->lookup((yyvsp[-2].node)->value)->paramTypes.empty()){
                semanticError("Function called with wrong arguments", yylineno);
            }
        }
        (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
        (yyval.node) = perform_func_call_((yyvsp[-2].node),(yyval.node));
        argCount = 0;
        // $3->paramTypes.clear();
        }
#line 2353 "parser.tab.c"
    break;

  case 11: /* postfix_expression: postfix_expression '(' argument_expression_list ')'  */
#line 325 "parser.y"
                                                          {(yyval.node) = new Node("postfix_epression","",0);(yyval.node)->addChild((yyvsp[-3].node));(yyval.node)->addChild((yyvsp[-1].node));

        if(globalScope->lookup((yyvsp[-3].node)->value) != nullptr) {
            if(globalScope->lookup((yyvsp[-3].node)->value)->paramTypes.size()!=(yyvsp[-1].node)->argCount){
            semanticError("Function called with wrong arguments", yylineno);
        }
        }
        (yyval.node)->dataType = (yyvsp[-3].node)->dataType;
        // $$ = 
        argCount = 0;
       // cout<<"hello\n";
        perform_func_call((yyvsp[-3].node),(yyvsp[-1].node)->paramTypes,(yyval.node));

         (yyvsp[-1].node)->paramTypes.clear();
        // cout<<$$->dataType->name<<endl; 
     //   $$=perform_print_func($1,$2,$$);
    	}
#line 2375 "parser.tab.c"
    break;

  case 12: /* postfix_expression: postfix_expression '.' IDENTIFIER  */
#line 342 "parser.y"
                                          {(yyval.node) = new Node("postfix_epression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        if((yyvsp[-2].node)->dataType->isPointer){
            semanticError("Attempting to access member of a pointer variable", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else if(currentScope->lookup((yyvsp[0].node)->value) == nullptr) {
            semanticError(("Variable " + (yyvsp[0].node)->value + " not declared").c_str(), yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else (yyval.node)->dataType = (yyvsp[0].node)->dataType;

    }
#line 2392 "parser.tab.c"
    break;

  case 13: /* postfix_expression: postfix_expression PTR_OP IDENTIFIER  */
#line 355 "parser.y"
                                           {(yyval.node) = new Node("postfix_epression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));}
#line 2398 "parser.tab.c"
    break;

  case 14: /* postfix_expression: postfix_expression INC_OP  */
#line 356 "parser.y"
                                                   {
        (yyval.node) = new Node("postfix_epression","",0);(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
        
        if ((yyvsp[-1].node)->dataType->name != "int" && (yyvsp[-1].node)->dataType->name != "float" && (yyvsp[-1].node)->dataType->name != "double" && (yyvsp[-1].node)->dataType->name != "short" && (yyvsp[-1].node)->dataType->name != "long") {
            semanticError("Increment operator requires numeric type", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);

        } else {
            (yyval.node)->dataType = (yyvsp[-1].node)->dataType;
            (yyval.node) = performpostfixop((yyvsp[0].node),(yyvsp[-1].node),(yyval.node));
        }
    }
#line 2416 "parser.tab.c"
    break;

  case 15: /* postfix_expression: postfix_expression DEC_OP  */
#line 369 "parser.y"
                                                   {
        (yyval.node) = new Node("postfix_epression","",0);(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
        if ((yyvsp[-1].node)->dataType->name != "int" && (yyvsp[-1].node)->dataType->name != "float" && (yyvsp[-1].node)->dataType->name != "double" && (yyvsp[-1].node)->dataType->name != "short" && (yyvsp[-1].node)->dataType->name != "long") {
            semanticError("Decrement operator requires numeric type", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);

        } else {
            (yyval.node)->dataType = (yyvsp[-1].node)->dataType;
            (yyval.node)=performpostfixop((yyvsp[0].node),(yyvsp[-1].node),(yyval.node));
        }
    }
#line 2433 "parser.tab.c"
    break;

  case 16: /* argument_expression_list: assignment_expression  */
#line 384 "parser.y"
                                                                                         {(yyval.node) = new Node("argument_expression_list","",0);(yyval.node)->addChild((yyvsp[0].node));
      (yyval.node)->argCount=1;
    //   if(!$1->paramTypes.empty())$$->paramTypes.push_back({$1->paramTypes[0].first,$1->paramTypes[0].second});
      if((yyvsp[0].node) != nullptr)(yyval.node)->paramTypes.push_back({(yyvsp[0].node)->value,(yyvsp[0].node)->dataType});
    }
#line 2443 "parser.tab.c"
    break;

  case 17: /* argument_expression_list: argument_expression_list ',' assignment_expression  */
#line 389 "parser.y"
                                                          {(yyvsp[-2].node)->addChild((yyvsp[0].node));(yyval.node)=(yyvsp[-2].node);
      (yyval.node)->argCount++;
      if((yyvsp[0].node) != nullptr)(yyval.node)->paramTypes.push_back({(yyvsp[0].node)->value,(yyvsp[0].node)->dataType});
    }
#line 2452 "parser.tab.c"
    break;

  case 18: /* unary_expression: postfix_expression  */
#line 395 "parser.y"
                         {(yyval.node)=(yyvsp[0].node);}
#line 2458 "parser.tab.c"
    break;

  case 19: /* unary_expression: INC_OP unary_expression  */
#line 396 "parser.y"
                              {
        
        (yyval.node) = new Node("unary_expression",(yyvsp[-1].node)->value,0);(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
        
        if ((yyvsp[0].node)->dataType->name != "int" && (yyvsp[0].node)->dataType->name != "float" && (yyvsp[0].node)->dataType->name != "double" && (yyvsp[0].node)->dataType->name != "short" && (yyvsp[0].node)->dataType->name != "long") {
            semanticError("Increment operator requires numeric type", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);

        } else {
            (yyval.node)->dataType = (yyvsp[0].node)->dataType;
            (yyval.node) = performprefixop((yyvsp[-1].node),(yyvsp[0].node),(yyval.node));
        }
        }
#line 2477 "parser.tab.c"
    break;

  case 20: /* unary_expression: DEC_OP unary_expression  */
#line 410 "parser.y"
                              {
        
        (yyval.node) = new Node("unary_expression",(yyvsp[-1].node)->value,0);(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
        
        if ((yyvsp[0].node)->dataType->name != "int" && (yyvsp[0].node)->dataType->name != "float" && (yyvsp[0].node)->dataType->name != "double" && (yyvsp[0].node)->dataType->name != "short" && (yyvsp[0].node)->dataType->name != "long") {
            semanticError("Decrement operator requires numeric type", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);

        } else {
            (yyval.node)->dataType = (yyvsp[0].node)->dataType;
            (yyval.node) = performprefixop((yyvsp[-1].node),(yyvsp[0].node),(yyval.node));
        }
    }
#line 2496 "parser.tab.c"
    break;

  case 21: /* unary_expression: unary_operator cast_expression  */
#line 424 "parser.y"
                                     {
        (yyval.node) = new Node("unary_expression",(yyvsp[-1].node)->value,0);(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
        
            (yyval.node)->dataType = getResultType((yyvsp[0].node)->dataType, (yyvsp[-1].node)->value);
            if((yyval.node)->dataType->name == "type_error"){
                semanticError(("Invalid unary operator '" + (yyvsp[-1].node)->value + "' for type " + (yyvsp[0].node)->dataType->name).c_str(), yylineno);
            }
            else{
                (yyval.node) = performPointerOp((yyvsp[-1].node),(yyvsp[0].node),(yyval.node));
            }
        }
#line 2513 "parser.tab.c"
    break;

  case 22: /* unary_expression: SIZEOF unary_expression  */
#line 437 "parser.y"
                              {(yyval.node) = new Node("unary_expression",(yyvsp[-1].node)->value,0);(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));}
#line 2519 "parser.tab.c"
    break;

  case 23: /* unary_expression: SIZEOF '(' type_name ')'  */
#line 438 "parser.y"
                               {(yyval.node) = new Node("unary_expression",(yyvsp[-3].node)->value,0);(yyval.node)->addChild((yyvsp[-3].node));(yyval.node)->addChild((yyvsp[-1].node));}
#line 2525 "parser.tab.c"
    break;

  case 24: /* unary_operator: '&'  */
#line 442 "parser.y"
            { (yyval.node) = (yyvsp[0].node);}
#line 2531 "parser.tab.c"
    break;

  case 25: /* unary_operator: '*'  */
#line 443 "parser.y"
                { (yyval.node) = (yyvsp[0].node);}
#line 2537 "parser.tab.c"
    break;

  case 26: /* unary_operator: '+'  */
#line 444 "parser.y"
                { (yyval.node) = (yyvsp[0].node);}
#line 2543 "parser.tab.c"
    break;

  case 27: /* unary_operator: '-'  */
#line 445 "parser.y"
                { (yyval.node) = (yyvsp[0].node);}
#line 2549 "parser.tab.c"
    break;

  case 28: /* unary_operator: '~'  */
#line 446 "parser.y"
                { (yyval.node) = (yyvsp[0].node);}
#line 2555 "parser.tab.c"
    break;

  case 29: /* unary_operator: '!'  */
#line 447 "parser.y"
                { (yyval.node) = (yyvsp[0].node);}
#line 2561 "parser.tab.c"
    break;

  case 30: /* cast_expression: unary_expression  */
#line 451 "parser.y"
                       {(yyval.node) = (yyvsp[0].node);}
#line 2567 "parser.tab.c"
    break;

  case 31: /* cast_expression: '(' type_name ')' cast_expression  */
#line 452 "parser.y"
                                        {
        (yyval.node) = new Node("cast_expression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[0].node));
        }
#line 2575 "parser.tab.c"
    break;

  case 32: /* multiplicative_expression: cast_expression  */
#line 458 "parser.y"
                      {(yyval.node) = (yyvsp[0].node);}
#line 2581 "parser.tab.c"
    break;

  case 33: /* multiplicative_expression: multiplicative_expression '*' cast_expression  */
#line 459 "parser.y"
                                                     { 
        
        (yyval.node)=new Node("multiplicative_expression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
    
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
#line 2615 "parser.tab.c"
    break;

  case 34: /* multiplicative_expression: multiplicative_expression '/' cast_expression  */
#line 488 "parser.y"
                                                     { 
        (yyval.node)=new Node("multiplicative_expression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
    
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
#line 2648 "parser.tab.c"
    break;

  case 35: /* multiplicative_expression: multiplicative_expression '%' cast_expression  */
#line 516 "parser.y"
                                                     { 
        (yyval.node)=new Node("multiplicative_expression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
        
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
#line 2681 "parser.tab.c"
    break;

  case 36: /* additive_expression: multiplicative_expression  */
#line 547 "parser.y"
                                {(yyval.node) = (yyvsp[0].node); }
#line 2687 "parser.tab.c"
    break;

  case 37: /* additive_expression: additive_expression '+' multiplicative_expression  */
#line 548 "parser.y"
                                                        {
        (yyval.node)=new Node("additive_expression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
    
        
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        }
#line 2721 "parser.tab.c"
    break;

  case 38: /* additive_expression: additive_expression '-' multiplicative_expression  */
#line 577 "parser.y"
                                                        {
        
        (yyval.node)=new Node("additive_expression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
        
        
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        }
#line 2755 "parser.tab.c"
    break;

  case 39: /* shift_expression: additive_expression  */
#line 609 "parser.y"
                          {(yyval.node)=(yyvsp[0].node);}
#line 2761 "parser.tab.c"
    break;

  case 40: /* shift_expression: shift_expression LEFT_OP additive_expression  */
#line 610 "parser.y"
                                                   {
        (yyval.node) = new Node("shift_expression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
         
        
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
#line 2794 "parser.tab.c"
    break;

  case 41: /* shift_expression: shift_expression RIGHT_OP additive_expression  */
#line 638 "parser.y"
                                                    {
        (yyval.node) = new Node("shift_expression","",0);(yyval.node)->addChild((yyvsp[-2].node));(yyval.node)->addChild((yyvsp[-1].node));(yyval.node)->addChild((yyvsp[0].node));
         
        
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        }
#line 2827 "parser.tab.c"
    break;

  case 42: /* relational_expression: shift_expression  */
#line 669 "parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 2833 "parser.tab.c"
    break;

  case 43: /* relational_expression: relational_expression '<' shift_expression  */
#line 670 "parser.y"
                                                 { 
        (yyval.node) = new Node("relational_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
        
       
      pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
      if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
     }
#line 2866 "parser.tab.c"
    break;

  case 44: /* relational_expression: relational_expression '>' shift_expression  */
#line 698 "parser.y"
                                                 { 
        (yyval.node) = new Node("relational_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
        
       
      pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
      if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
     }
#line 2899 "parser.tab.c"
    break;

  case 45: /* relational_expression: relational_expression LE_OP shift_expression  */
#line 726 "parser.y"
                                                   { 
        (yyval.node) = new Node("relational_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); 
        
       
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
#line 2931 "parser.tab.c"
    break;

  case 46: /* relational_expression: relational_expression GE_OP shift_expression  */
#line 753 "parser.y"
                                                   { 
        (yyval.node) = new Node("relational_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
        
       
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
#line 2964 "parser.tab.c"
    break;

  case 47: /* equality_expression: relational_expression  */
#line 784 "parser.y"
                            { (yyval.node) = (yyvsp[0].node); }
#line 2970 "parser.tab.c"
    break;

  case 48: /* equality_expression: equality_expression EQ_OP relational_expression  */
#line 785 "parser.y"
                                                      { (yyval.node) = new Node("equality_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
#line 2999 "parser.tab.c"
    break;

  case 49: /* equality_expression: equality_expression NE_OP relational_expression  */
#line 809 "parser.y"
                                                      { (yyval.node) = new Node("equality_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = boolType;
                (yyval.node) = performrelop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
#line 3028 "parser.tab.c"
    break;

  case 50: /* and_expression: equality_expression  */
#line 836 "parser.y"
                          { (yyval.node) = (yyvsp[0].node); }
#line 3034 "parser.tab.c"
    break;

  case 51: /* and_expression: and_expression '&' equality_expression  */
#line 837 "parser.y"
                                             { 
         (yyval.node) = new Node("and_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); 
         
       
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
#line 3066 "parser.tab.c"
    break;

  case 52: /* exclusive_or_expression: and_expression  */
#line 867 "parser.y"
                     { (yyval.node) = (yyvsp[0].node); }
#line 3072 "parser.tab.c"
    break;

  case 53: /* exclusive_or_expression: exclusive_or_expression '^' and_expression  */
#line 868 "parser.y"
                                                 { 
        (yyval.node) = new Node("exclusive_or_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
         
   
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
#line 3104 "parser.tab.c"
    break;

  case 54: /* inclusive_or_expression: exclusive_or_expression  */
#line 898 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 3110 "parser.tab.c"
    break;

  case 55: /* inclusive_or_expression: inclusive_or_expression '|' exclusive_or_expression  */
#line 899 "parser.y"
                                                          { 
        (yyval.node) = new Node("inclusive_or_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); 
         

    pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
    if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = (yyvsp[0].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node)=performarthimaticop((yyvsp[-1].node),(yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
#line 3142 "parser.tab.c"
    break;

  case 56: /* logical_and_expression: inclusive_or_expression  */
#line 929 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 3148 "parser.tab.c"
    break;

  case 57: /* $@1: %empty  */
#line 930 "parser.y"
                                    {(yyvsp[-1].node)->falselist.push_back(makeGOTO3((yyvsp[-1].node)->res,false));if((yyvsp[-1].node)->truelist.size() !=0 ){backpatch( (yyvsp[-1].node)->truelist, instruction_count);}}
#line 3154 "parser.tab.c"
    break;

  case 58: /* logical_and_expression: logical_and_expression AND_OP $@1 inclusive_or_expression  */
#line 930 "parser.y"
                                                                                                                                                                                           {
         (yyval.node) = new Node("logical_and_expression", "", 0); (yyval.node)->addChild((yyvsp[-3].node)); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[0].node)); 
         
        
    pair<bool,int> p = areCompatible((yyvsp[-3].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-2].node)->value);
    if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = boolType;
                (yyval.node) = performlogicalop((yyvsp[-2].node),(yyvsp[-3].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = boolType;
                (yyval.node) = performlogicalop((yyvsp[-2].node),(yyvsp[-3].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = boolType;
                (yyval.node) = performlogicalop((yyvsp[-2].node),(yyvsp[-3].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-2].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-2].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
#line 3186 "parser.tab.c"
    break;

  case 59: /* logical_or_expression: logical_and_expression  */
#line 960 "parser.y"
                             { (yyval.node) = (yyvsp[0].node); }
#line 3192 "parser.tab.c"
    break;

  case 60: /* $@2: %empty  */
#line 961 "parser.y"
                                  {(yyvsp[-1].node)->truelist.push_back(makeGOTO3((yyvsp[-1].node)->res,true)); if((yyvsp[-1].node)->falselist.size() != 0) { backpatch( (yyvsp[-1].node)->falselist, instruction_count ); }}
#line 3198 "parser.tab.c"
    break;

  case 61: /* logical_or_expression: logical_or_expression OR_OP $@2 logical_and_expression  */
#line 961 "parser.y"
                                                                                                                                                                                             {
         (yyval.node) = new Node("logical_or_expression", "", 0); (yyval.node)->addChild((yyvsp[-3].node)); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[0].node)); 
         
        
    pair<bool,int> p = areCompatible((yyvsp[-3].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-2].node)->value);
    if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = boolType;
                (yyval.node)=performlogicalop((yyvsp[-2].node),(yyvsp[-3].node),(yyvsp[0].node),(yyval.node));
            }
            if(p.second == 1){
                //promoting type1

                (yyval.node)->dataType = boolType;
                (yyval.node)=performlogicalop((yyvsp[-2].node),(yyvsp[-3].node),(yyvsp[0].node),(yyval.node));
            }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = boolType;
                (yyval.node)=performlogicalop((yyvsp[-2].node),(yyvsp[-3].node),(yyvsp[0].node),(yyval.node));
            }
        }
        else{
            if(!(yyvsp[-2].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-2].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
#line 3230 "parser.tab.c"
    break;

  case 62: /* conditional_expression: logical_or_expression  */
#line 991 "parser.y"
                            { (yyval.node) = (yyvsp[0].node); }
#line 3236 "parser.tab.c"
    break;

  case 63: /* conditional_expression: logical_or_expression '?' expression ':' conditional_expression  */
#line 992 "parser.y"
                                                                      { 
        (yyval.node) = new Node("conditional_expression", "", 0); (yyval.node)->addChild((yyvsp[-4].node)); (yyval.node)->addChild((yyvsp[-3].node)); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
      //attack
       
        }
#line 3246 "parser.tab.c"
    break;

  case 64: /* assignment_expression: conditional_expression  */
#line 1000 "parser.y"
                             { 
        (yyval.node) = (yyvsp[0].node);
        
         }
#line 3255 "parser.tab.c"
    break;

  case 65: /* assignment_expression: unary_expression assignment_operator assignment_expression  */
#line 1004 "parser.y"
                                                                 { 
        (yyval.node) = new Node("assignment_expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
        
   
        pair<bool,int> p = areCompatible((yyvsp[-2].node)->dataType,(yyvsp[0].node)->dataType,(yyvsp[-1].node)->value);
        if(p.first){
            if(p.second == 0){
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node) = performassignment((yyvsp[-1].node), (yyvsp[-2].node), (yyvsp[0].node));
                // cout<<$2->value<<endl;
            }
            // if(p.second == 1){
            //     //promoting type1

            //     $$->dataType = $3->dataType;
            //     $$ = performassignment($2, $1, $3);  no type promotion
            // }
            else if(p.second == 2){
                //promoting type2
                (yyval.node)->dataType = (yyvsp[-2].node)->dataType;
                (yyval.node) = performassignment((yyvsp[-1].node), (yyvsp[-2].node), (yyvsp[0].node));
            }
        }
        else{
            if(!(yyvsp[-1].node)->value.empty())cout << "Error: incompatible types for operation " << (yyvsp[-1].node)->value << endl;
            semanticError("Incompatible types", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
#line 3288 "parser.tab.c"
    break;

  case 66: /* assignment_operator: '='  */
#line 1035 "parser.y"
          { (yyval.node) = (yyvsp[0].node); }
#line 3294 "parser.tab.c"
    break;

  case 67: /* assignment_operator: MUL_ASSIGN  */
#line 1036 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 3300 "parser.tab.c"
    break;

  case 68: /* assignment_operator: DIV_ASSIGN  */
#line 1037 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 3306 "parser.tab.c"
    break;

  case 69: /* assignment_operator: MOD_ASSIGN  */
#line 1038 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 3312 "parser.tab.c"
    break;

  case 70: /* assignment_operator: ADD_ASSIGN  */
#line 1039 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 3318 "parser.tab.c"
    break;

  case 71: /* assignment_operator: SUB_ASSIGN  */
#line 1040 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 3324 "parser.tab.c"
    break;

  case 72: /* assignment_operator: LEFT_ASSIGN  */
#line 1041 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 3330 "parser.tab.c"
    break;

  case 73: /* assignment_operator: RIGHT_ASSIGN  */
#line 1042 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 3336 "parser.tab.c"
    break;

  case 74: /* assignment_operator: AND_ASSIGN  */
#line 1043 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 3342 "parser.tab.c"
    break;

  case 75: /* assignment_operator: XOR_ASSIGN  */
#line 1044 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 3348 "parser.tab.c"
    break;

  case 76: /* assignment_operator: OR_ASSIGN  */
#line 1045 "parser.y"
                { (yyval.node) = (yyvsp[0].node); }
#line 3354 "parser.tab.c"
    break;

  case 77: /* expression: assignment_expression  */
#line 1049 "parser.y"
                            { (yyval.node) = (yyvsp[0].node); }
#line 3360 "parser.tab.c"
    break;

  case 78: /* expression: expression ',' assignment_expression  */
#line 1050 "parser.y"
                                           { (yyval.node) = new Node("expression", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));(yyval.node)->dataType = (yyvsp[0].node)->dataType;

      }
#line 3368 "parser.tab.c"
    break;

  case 79: /* constant_expression: conditional_expression  */
#line 1056 "parser.y"
                             { (yyval.node) = (yyvsp[0].node); }
#line 3374 "parser.tab.c"
    break;

  case 80: /* declaration: declaration_specifiers ';'  */
#line 1060 "parser.y"
                                 { (yyval.node) = new Node("declaration", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3380 "parser.tab.c"
    break;

  case 81: /* declaration: declaration_specifiers init_declarator_list ';'  */
#line 1061 "parser.y"
                                                      {
        (yyval.node) = new Node("declaration", "", 0);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        currentScope->insertsymbols((yyvsp[-1].node)->identifiers, (yyvsp[-2].node)->dataType, 0, 0, (yyvsp[-2].node)->storageClass);
        if(currentScope->parent==nullptr)globalScope->insertsymbols((yyvsp[-1].node)->identifiers, (yyvsp[-2].node)->dataType, 0, 0, (yyvsp[-2].node)->storageClass);
        (yyvsp[-1].node)->freeIdentifiers();
    }
#line 3393 "parser.tab.c"
    break;

  case 82: /* declaration_specifiers: storage_class_specifier declaration_specifiers  */
#line 1072 "parser.y"
                                                     { (yyval.node) = new Node("declaration_specifiers", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); (yyval.node)->dataType = (yyvsp[0].node)->dataType; (yyval.node)->storageClass = (yyvsp[-1].node)->storageClass;
        if(!inFunction)returnType = (yyval.node)->dataType;
    }
#line 3401 "parser.tab.c"
    break;

  case 83: /* declaration_specifiers: storage_class_specifier  */
#line 1075 "parser.y"
                              { (yyval.node) = new Node("declaration_specifiers", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3407 "parser.tab.c"
    break;

  case 84: /* declaration_specifiers: type_specifier  */
#line 1076 "parser.y"
                     { 
        (yyval.node) = (yyvsp[0].node);
        if(!inFunction)returnType = (yyval.node)->dataType;
         }
#line 3416 "parser.tab.c"
    break;

  case 85: /* declaration_specifiers: type_specifier declaration_specifiers  */
#line 1080 "parser.y"
                                            { (yyval.node) = new Node("declaration_specifiers", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3422 "parser.tab.c"
    break;

  case 86: /* declaration_specifiers: type_qualifier  */
#line 1081 "parser.y"
                     { (yyval.node) = new Node("declaration_specifiers", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3428 "parser.tab.c"
    break;

  case 87: /* declaration_specifiers: type_qualifier declaration_specifiers  */
#line 1082 "parser.y"
                                            { (yyval.node) = new Node("declaration_specifiers", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3434 "parser.tab.c"
    break;

  case 88: /* init_declarator_list: init_declarator  */
#line 1086 "parser.y"
                      {
        (yyval.node) = new Node("init_declarator_list", "", 0);
        (yyval.node)->addChild((yyvsp[0].node));
        (yyval.node)->addIdentifiers((yyvsp[0].node)->identifiers);
        (yyvsp[0].node)->freeIdentifiers();
    }
#line 3445 "parser.tab.c"
    break;

  case 89: /* init_declarator_list: init_declarator_list ',' init_declarator  */
#line 1092 "parser.y"
                                               {
        (yyvsp[-2].node)->addChild((yyvsp[0].node));
        (yyval.node) = (yyvsp[-2].node);
        (yyval.node)->addIdentifiers((yyvsp[0].node)->identifiers);
        (yyvsp[0].node)->freeIdentifiers();
    }
#line 3456 "parser.tab.c"
    break;

  case 90: /* init_declarator: declarator  */
#line 1101 "parser.y"
                 {
        (yyval.node) = new Node("init_declarator", "", 0);
        (yyval.node)->addChild((yyvsp[0].node));
        (yyval.node)->identifiers.push_back({(yyvsp[0].node)->value, {(yyvsp[0].node)->isArray, (yyvsp[0].node)->isPointer}});
    }
#line 3466 "parser.tab.c"
    break;

  case 91: /* init_declarator: declarator '=' initializer  */
#line 1106 "parser.y"
                                 {
        (yyval.node) = new Node("init_declarator", "", 0);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
        
        (yyval.node) = performassignment((yyvsp[-1].node), (yyvsp[-2].node), (yyvsp[0].node));
        (yyval.node)->identifiers.push_back({(yyvsp[-2].node)->value, {(yyvsp[-2].node)->isArray, (yyvsp[-2].node)->isPointer}});
    }
#line 3480 "parser.tab.c"
    break;

  case 92: /* storage_class_specifier: TYPEDEF  */
#line 1118 "parser.y"
              { (yyval.node) = new Node("storage_class_specifier", "typedef", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3486 "parser.tab.c"
    break;

  case 93: /* storage_class_specifier: EXTERN  */
#line 1119 "parser.y"
             { (yyval.node) = new Node("storage_class_specifier", "extern", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3492 "parser.tab.c"
    break;

  case 94: /* storage_class_specifier: STATIC  */
#line 1120 "parser.y"
             { (yyval.node) = new Node("storage_class_specifier", "static", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyval.node)->storageClass = "static"; }
#line 3498 "parser.tab.c"
    break;

  case 95: /* storage_class_specifier: AUTO  */
#line 1121 "parser.y"
           { (yyval.node) = new Node("storage_class_specifier", "auto", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3504 "parser.tab.c"
    break;

  case 96: /* storage_class_specifier: REGISTER  */
#line 1122 "parser.y"
               { (yyval.node) = new Node("storage_class_specifier", "register", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3510 "parser.tab.c"
    break;

  case 97: /* type_specifier: VOID  */
#line 1126 "parser.y"
           { (yyval.node) = new Node("type_specifier", "void", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyvsp[0].node)->dataType = new Type(TypeKind::Primitive, "void", 0); (yyval.node)->dataType = (yyvsp[0].node)->dataType; }
#line 3516 "parser.tab.c"
    break;

  case 98: /* type_specifier: CHAR  */
#line 1127 "parser.y"
           { (yyval.node) = new Node("type_specifier", "char", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyvsp[0].node)->dataType = new Type(TypeKind::Primitive, "char", 1); (yyval.node)->dataType = (yyvsp[0].node)->dataType; }
#line 3522 "parser.tab.c"
    break;

  case 99: /* type_specifier: SHORT  */
#line 1128 "parser.y"
            { (yyval.node) = new Node("type_specifier", "short", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyvsp[0].node)->dataType = new Type(TypeKind::Primitive, "short", 2); (yyval.node)->dataType = (yyvsp[0].node)->dataType; }
#line 3528 "parser.tab.c"
    break;

  case 100: /* type_specifier: INT  */
#line 1129 "parser.y"
          { (yyval.node) = new Node("type_specifier", "int", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyvsp[0].node)->dataType = new Type(TypeKind::Primitive, "int", 4); (yyval.node)->dataType = (yyvsp[0].node)->dataType; }
#line 3534 "parser.tab.c"
    break;

  case 101: /* type_specifier: LONG  */
#line 1130 "parser.y"
           { (yyval.node) = new Node("type_specifier", "long", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyvsp[0].node)->dataType = new Type(TypeKind::Primitive, "long", 8); (yyval.node)->dataType = (yyvsp[0].node)->dataType; }
#line 3540 "parser.tab.c"
    break;

  case 102: /* type_specifier: FLOAT  */
#line 1131 "parser.y"
            { (yyval.node) = new Node("type_specifier", "float", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyvsp[0].node)->dataType = new Type(TypeKind::Primitive, "float", 4); (yyval.node)->dataType = (yyvsp[0].node)->dataType; }
#line 3546 "parser.tab.c"
    break;

  case 103: /* type_specifier: DOUBLE  */
#line 1132 "parser.y"
             { (yyval.node) = new Node("type_specifier", "double", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyvsp[0].node)->dataType = new Type(TypeKind::Primitive, "double", 8); (yyval.node)->dataType = (yyvsp[0].node)->dataType; }
#line 3552 "parser.tab.c"
    break;

  case 104: /* type_specifier: SIGNED  */
#line 1133 "parser.y"
             { (yyval.node) = new Node("type_specifier", "signed", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3558 "parser.tab.c"
    break;

  case 105: /* type_specifier: UNSIGNED  */
#line 1134 "parser.y"
               { (yyval.node) = new Node("type_specifier", "unsigned", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3564 "parser.tab.c"
    break;

  case 106: /* type_specifier: BOOL  */
#line 1135 "parser.y"
           { (yyval.node) = new Node("type_specifier", "bool", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyvsp[0].node)->dataType = new Type(TypeKind::Primitive, "bool", 1); (yyval.node)->dataType = (yyvsp[0].node)->dataType; }
#line 3570 "parser.tab.c"
    break;

  case 107: /* type_specifier: struct_or_union_specifier  */
#line 1136 "parser.y"
                                { (yyval.node) = new Node("type_specifier", "struct_or_union_specifier", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyval.node)->dataType = (yyvsp[0].node)->dataType; }
#line 3576 "parser.tab.c"
    break;

  case 108: /* type_specifier: enum_specifier  */
#line 1137 "parser.y"
                     { (yyval.node) = new Node("type_specifier", "enum_specifier", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3582 "parser.tab.c"
    break;

  case 109: /* $@3: %empty  */
#line 1141 "parser.y"
                                     { currentScope = currentScope->enterScope(); }
#line 3588 "parser.tab.c"
    break;

  case 110: /* struct_or_union_specifier: struct_or_union IDENTIFIER '{' $@3 struct_declaration_list '}'  */
#line 1141 "parser.y"
                                                                                                                 {
        (yyval.node) = new Node("struct_or_union_specifier", "", 0);
        (yyval.node)->addChild((yyvsp[-5].node));
        (yyval.node)->addChild((yyvsp[-4].node));
        (yyval.node)->addChild((yyvsp[-3].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
        (yyval.node)->dataType = (yyvsp[-5].node)->dataType;
        currentScope->insertFuncSymbol((yyvsp[-4].node)->value, (yyvsp[-5].node)->dataType, 0, 0, (yyvsp[-1].node)->paramTypes, 0, (yyvsp[-5].node)->storageClass);
        if(currentScope->parent != nullptr) {
            if(currentScope->parent->parent == nullptr) {
                globalScope->insertFuncSymbol((yyvsp[-4].node)->value, (yyvsp[-5].node)->dataType, 0, 0, (yyvsp[-1].node)->paramTypes, 0, (yyvsp[-5].node)->storageClass);
            }
        }
        //currentScope->insertFuncSymbol($2->value, $1->dataType, 0, 0,$2->paramTypes,0,$1->storageClass);
        currentScope = currentScope->exitScope();
        //if(currentScope->parent == nullptr)globalScope->insertFuncSymbol($2->value, $1->dataType, 0, 0, $5->paramTypes, 0, $1->storageClass);
    }
#line 3611 "parser.tab.c"
    break;

  case 111: /* $@4: %empty  */
#line 1159 "parser.y"
                          { currentScope = currentScope->enterScope(); }
#line 3617 "parser.tab.c"
    break;

  case 112: /* struct_or_union_specifier: struct_or_union '{' $@4 struct_declaration_list '}'  */
#line 1159 "parser.y"
                                                                                                      {
        (yyval.node) = new Node("struct_or_union_specifier", "", 0);
        (yyval.node)->addChild((yyvsp[-4].node));
        (yyval.node)->addChild((yyvsp[-3].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
        currentScope = currentScope->exitScope();
    }
#line 3630 "parser.tab.c"
    break;

  case 113: /* struct_or_union_specifier: struct_or_union IDENTIFIER  */
#line 1167 "parser.y"
                                 {
        (yyval.node) = new Node("struct_or_union_specifier",(yyvsp[-1].node)->value, 0);
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
        (yyval.node)->dataType = new Type(TypeKind::Struct,(yyvsp[0].node)->value, 0);
    }
#line 3641 "parser.tab.c"
    break;

  case 114: /* struct_or_union: STRUCT  */
#line 1176 "parser.y"
             { (yyval.node) = new Node("struct_or_union", "struct", 0); (yyval.node)->addChild((yyvsp[0].node));(yyval.node)->dataType = new Type(TypeKind::Struct, (yyvsp[0].node)->value, 0); }
#line 3647 "parser.tab.c"
    break;

  case 115: /* struct_or_union: UNION  */
#line 1177 "parser.y"
            { (yyval.node) = new Node("struct_or_union", "union", 0); (yyval.node)->addChild((yyvsp[0].node));(yyval.node)->dataType = new Type(TypeKind::Struct, (yyvsp[0].node)->value, 0); }
#line 3653 "parser.tab.c"
    break;

  case 116: /* struct_declaration_list: struct_declaration  */
#line 1181 "parser.y"
                         { (yyval.node) = new Node("struct_declaration_list", "", 0); (yyval.node)->addChild((yyvsp[0].node));
       for(int i = 0; i < (yyvsp[0].node)->paramTypes.size(); i++) {
            if(!(yyvsp[0].node)->paramTypes.empty())(yyval.node)->paramTypes.push_back({(yyvsp[0].node)->paramTypes[i].first,(yyvsp[0].node)->paramTypes[i].second});
       } }
#line 3662 "parser.tab.c"
    break;

  case 117: /* struct_declaration_list: struct_declaration_list struct_declaration  */
#line 1185 "parser.y"
                                                 { (yyval.node) = new Node("struct_declaration_list", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
      for(int i = 0; i < (yyvsp[0].node)->paramTypes.size(); i++) {
            if(!(yyvsp[0].node)->paramTypes.empty())(yyval.node)->paramTypes.push_back({(yyvsp[0].node)->paramTypes[i].first,(yyvsp[0].node)->paramTypes[i].second});

       }
       for(int i = 0; i < (yyvsp[-1].node)->paramTypes.size(); i++) {
            if(!(yyvsp[0].node)->paramTypes.empty())(yyval.node)->paramTypes.push_back({(yyvsp[-1].node)->paramTypes[i].first,(yyvsp[-1].node)->paramTypes[i].second});

       }
        }
#line 3677 "parser.tab.c"
    break;

  case 118: /* struct_declaration: specifier_qualifier_list struct_declarator_list ';'  */
#line 1198 "parser.y"
                                                          { 
        (yyval.node) = new Node("struct_declaration", "", 0);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
        currentScope->insertsymbols((yyvsp[-1].node)->identifiers, (yyvsp[-2].node)->dataType, 0, 0, (yyvsp[-2].node)->storageClass);
        // if(currentScope->parent != nullptr) {
        //     if(currentScope->parent->parent == nullptr) {
        //         globalScope->insertsymbols($2->identifiers, $1->dataType, 0, 0, $1->storageClass);
        //     }
        // }
        for(auto & id : (yyvsp[-1].node)->identifiers) {
            (yyval.node)->paramTypes.push_back({id.first,(yyvsp[-2].node)->dataType});
        }
        (yyvsp[-1].node)->freeIdentifiers();
         }
#line 3698 "parser.tab.c"
    break;

  case 119: /* specifier_qualifier_list: type_specifier specifier_qualifier_list  */
#line 1217 "parser.y"
                                              { (yyval.node) = new Node("specifier_qualifier_list", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3704 "parser.tab.c"
    break;

  case 120: /* specifier_qualifier_list: type_specifier  */
#line 1218 "parser.y"
                     { (yyval.node) = (yyvsp[0].node); }
#line 3710 "parser.tab.c"
    break;

  case 121: /* specifier_qualifier_list: type_qualifier specifier_qualifier_list  */
#line 1219 "parser.y"
                                              { (yyval.node) = new Node("specifier_qualifier_list", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3716 "parser.tab.c"
    break;

  case 122: /* specifier_qualifier_list: type_qualifier  */
#line 1220 "parser.y"
                     { (yyval.node) = new Node("specifier_qualifier_list", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3722 "parser.tab.c"
    break;

  case 123: /* struct_declarator_list: struct_declarator  */
#line 1224 "parser.y"
                        { (yyval.node) = new Node("struct_declarator_list", "", 0); (yyval.node)->addChild((yyvsp[0].node));
        (yyval.node)->addIdentifiers((yyvsp[0].node)->identifiers);
        (yyvsp[0].node)->freeIdentifiers();}
#line 3730 "parser.tab.c"
    break;

  case 124: /* struct_declarator_list: struct_declarator_list ',' struct_declarator  */
#line 1227 "parser.y"
                                                   { (yyvsp[-2].node)->addChild((yyvsp[-1].node)); (yyvsp[-2].node)->addChild((yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node);
        (yyval.node)->addIdentifiers((yyvsp[0].node)->identifiers);
        (yyvsp[0].node)->freeIdentifiers(); }
#line 3738 "parser.tab.c"
    break;

  case 125: /* struct_declarator: declarator  */
#line 1233 "parser.y"
                 { (yyval.node) = new Node("struct_declarator", "", 0); (yyval.node)->addChild((yyvsp[0].node));
        (yyval.node)->identifiers.push_back({(yyvsp[0].node)->value, {(yyvsp[0].node)->isArray, (yyvsp[0].node)->isPointer}});}
#line 3745 "parser.tab.c"
    break;

  case 126: /* struct_declarator: ':' constant_expression  */
#line 1235 "parser.y"
                              { (yyval.node) = new Node("struct_declarator", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3751 "parser.tab.c"
    break;

  case 127: /* struct_declarator: declarator ':' constant_expression  */
#line 1236 "parser.y"
                                         { (yyval.node) = new Node("struct_declarator", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node));
        (yyval.node)->identifiers.push_back({(yyvsp[-2].node)->value, {(yyvsp[-2].node)->isArray, (yyvsp[-2].node)->isPointer}}); }
#line 3758 "parser.tab.c"
    break;

  case 128: /* enum_specifier: ENUM '{' enumerator_list '}'  */
#line 1241 "parser.y"
                                   {
        (yyval.node) = new Node("enum_specifier", "", 0);
        (yyval.node)->addChild((yyvsp[-3].node));
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 3770 "parser.tab.c"
    break;

  case 129: /* enum_specifier: ENUM IDENTIFIER '{' enumerator_list '}'  */
#line 1248 "parser.y"
                                              {
        (yyval.node) = new Node("enum_specifier", "", 0);
        (yyval.node)->addChild((yyvsp[-4].node));
        (yyval.node)->addChild((yyvsp[-3].node));
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 3783 "parser.tab.c"
    break;

  case 130: /* enum_specifier: ENUM IDENTIFIER  */
#line 1256 "parser.y"
                      {
        (yyval.node) = new Node("enum_specifier", "", 0);
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 3793 "parser.tab.c"
    break;

  case 131: /* enumerator_list: enumerator  */
#line 1264 "parser.y"
                 {
        (yyval.node) = new Node("enumerator_list", "", 0);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 3802 "parser.tab.c"
    break;

  case 132: /* enumerator_list: enumerator_list ',' enumerator  */
#line 1268 "parser.y"
                                     {
        (yyvsp[-2].node)->addChild((yyvsp[-1].node));
        (yyvsp[-2].node)->addChild((yyvsp[0].node));
        (yyval.node) = (yyvsp[-2].node);
    }
#line 3812 "parser.tab.c"
    break;

  case 133: /* enumerator: IDENTIFIER  */
#line 1276 "parser.y"
                 {
        (yyval.node) = new Node("enumerator", "", 0);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 3821 "parser.tab.c"
    break;

  case 134: /* enumerator: IDENTIFIER '=' constant_expression  */
#line 1280 "parser.y"
                                         {
        (yyval.node) = new Node("enumerator", "", 0);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 3832 "parser.tab.c"
    break;

  case 135: /* type_qualifier: CONST  */
#line 1289 "parser.y"
            { (yyval.node) = new Node("type qualifier", "const", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3838 "parser.tab.c"
    break;

  case 136: /* type_qualifier: VOLATILE  */
#line 1290 "parser.y"
               { (yyval.node) = new Node("type qualifier", "volatile", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3844 "parser.tab.c"
    break;

  case 137: /* declarator: pointer direct_declarator  */
#line 1294 "parser.y"
                                {
        (yyval.node) = new Node("declarator", (yyvsp[0].node)->value, 0);
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
		(yyval.node)->isPointer = true;
        (yyval.node)->res = (yyvsp[0].node)->res;
    }
#line 3856 "parser.tab.c"
    break;

  case 138: /* declarator: direct_declarator  */
#line 1301 "parser.y"
                        {
        (yyval.node) = (yyvsp[0].node);
    }
#line 3864 "parser.tab.c"
    break;

  case 139: /* direct_declarator: IDENTIFIER  */
#line 1307 "parser.y"
                 {
        (yyval.node) = new Node("direct_declarator", (yyvsp[0].node)->value, 0);
        (yyval.node)->addChild((yyvsp[0].node));
        (yyval.node)->res=new Address((yyvsp[0].node)->value,VAR);
    }
#line 3874 "parser.tab.c"
    break;

  case 140: /* direct_declarator: '(' declarator ')'  */
#line 1312 "parser.y"
                         { (yyval.node) = new Node("direct declarator", (yyvsp[-1].node)->value, 0); (yyvsp[-2].node)->addChild((yyvsp[-1].node)); }
#line 3880 "parser.tab.c"
    break;

  case 141: /* direct_declarator: direct_declarator '[' constant_expression ']'  */
#line 1313 "parser.y"
                                                    {
        (yyvsp[-3].node)->addChild((yyvsp[-1].node));
        (yyval.node) = (yyvsp[-3].node);
		(yyval.node)->isArray = true;
    }
#line 3890 "parser.tab.c"
    break;

  case 142: /* direct_declarator: direct_declarator '[' ']'  */
#line 1318 "parser.y"
                                {
        (yyvsp[-2].node)->addChild((yyvsp[-1].node));
        (yyvsp[-2].node)->addChild((yyvsp[0].node));
        (yyval.node) = (yyvsp[-2].node);
		(yyval.node)->isArray = true;
    }
#line 3901 "parser.tab.c"
    break;

  case 143: /* $@5: %empty  */
#line 1324 "parser.y"
                            {currentScope = currentScope->enterScope();inFunction = true;}
#line 3907 "parser.tab.c"
    break;

  case 144: /* direct_declarator: direct_declarator '(' $@5 parameter_type_list ')'  */
#line 1324 "parser.y"
                                                                                                                   {
        (yyvsp[-4].node)->addChild((yyvsp[-1].node));
        (yyval.node) = (yyvsp[-4].node);
		(yyval.node)->value = (yyvsp[-4].node)->value;
		(yyval.node)->paramTypes = (yyvsp[-1].node)->paramTypes;
		(yyval.node)->isFunction = true;
    }
#line 3919 "parser.tab.c"
    break;

  case 145: /* direct_declarator: direct_declarator '(' identifier_list ')'  */
#line 1331 "parser.y"
                                                {
        (yyvsp[-3].node)->addChild((yyvsp[-1].node));
        (yyval.node) = (yyvsp[-3].node);
    }
#line 3928 "parser.tab.c"
    break;

  case 146: /* $@6: %empty  */
#line 1335 "parser.y"
                            {currentScope = currentScope->enterScope();inFunction = true;}
#line 3934 "parser.tab.c"
    break;

  case 147: /* direct_declarator: direct_declarator '(' $@6 ')'  */
#line 1335 "parser.y"
                                                                                               {
        (yyval.node) = (yyvsp[-3].node);
		(yyval.node)->value = (yyvsp[-3].node)->value;
		(yyval.node)->isFunction = true;
    }
#line 3944 "parser.tab.c"
    break;

  case 148: /* pointer: '*'  */
#line 1343 "parser.y"
          { (yyval.node) = new Node("pointer", "", 0); (yyval.node)->addChild((yyvsp[0].node)); (yyval.node)->isPointer = true; }
#line 3950 "parser.tab.c"
    break;

  case 149: /* pointer: '*' type_qualifier_list  */
#line 1344 "parser.y"
                              { (yyval.node) = new Node("pointer", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); (yyval.node)->isPointer = true; }
#line 3956 "parser.tab.c"
    break;

  case 150: /* pointer: '*' pointer  */
#line 1345 "parser.y"
                  { (yyval.node) = new Node("pointer", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); (yyval.node)->isPointer = true; }
#line 3962 "parser.tab.c"
    break;

  case 151: /* pointer: '*' type_qualifier_list pointer  */
#line 1346 "parser.y"
                                      { (yyval.node) = new Node("pointer", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); (yyval.node)->isPointer = true; }
#line 3968 "parser.tab.c"
    break;

  case 152: /* type_qualifier_list: type_qualifier  */
#line 1350 "parser.y"
                     { (yyval.node) = new Node("type qualifier list", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 3974 "parser.tab.c"
    break;

  case 153: /* type_qualifier_list: type_qualifier_list type_qualifier  */
#line 1351 "parser.y"
                                         { (yyvsp[-1].node)->addChild((yyvsp[0].node)); (yyval.node) = (yyvsp[-1].node); }
#line 3980 "parser.tab.c"
    break;

  case 154: /* parameter_type_list: parameter_list  */
#line 1355 "parser.y"
                     { 
		(yyval.node) = (yyvsp[0].node);
		(yyval.node)->paramTypes = (yyvsp[0].node)->paramTypes;
		}
#line 3989 "parser.tab.c"
    break;

  case 155: /* parameter_type_list: parameter_list ',' ELLIPSIS  */
#line 1359 "parser.y"
                                  { 
		(yyval.node) = new Node("Parameter type list", "", 0);
		(yyval.node)->addChild((yyvsp[-2].node));
		(yyval.node)->addChild((yyvsp[0].node));
		(yyval.node)->paramTypes = (yyvsp[-2].node)->paramTypes;
		}
#line 4000 "parser.tab.c"
    break;

  case 156: /* parameter_list: parameter_declaration  */
#line 1368 "parser.y"
                            { 
		(yyval.node) = new Node("Parameter list", "", 0);
		(yyval.node)->addChild((yyvsp[0].node));
		if(!(yyvsp[0].node)->paramTypes.empty())(yyval.node)->paramTypes.push_back({(yyvsp[0].node)->paramTypes[0].first,(yyvsp[0].node)->paramTypes[0].second});
		}
#line 4010 "parser.tab.c"
    break;

  case 157: /* parameter_list: parameter_list ',' parameter_declaration  */
#line 1373 "parser.y"
                                               { 
		(yyvsp[-2].node)->addChild((yyvsp[0].node));
		(yyval.node) = (yyvsp[-2].node);
		if(!(yyvsp[0].node)->paramTypes.empty())(yyval.node)->paramTypes.push_back({(yyvsp[0].node)->paramTypes[0].first,(yyvsp[0].node)->paramTypes[0].second});
		}
#line 4020 "parser.tab.c"
    break;

  case 158: /* parameter_declaration: declaration_specifiers declarator  */
#line 1381 "parser.y"
                                        { 
		(yyval.node) = new Node("parameter declaration", "", 0);
		(yyval.node)->addChild((yyvsp[-1].node));
		(yyval.node)->addChild((yyvsp[0].node));
		(yyval.node)->paramTypes.push_back({(yyvsp[0].node)->value,(yyvsp[-1].node)->dataType});
		currentScope->insertSymbol({(yyvsp[0].node)->value,{(yyvsp[0].node)->isArray,(yyvsp[0].node)->isPointer}}, (yyvsp[-1].node)->dataType, 0, 0, (yyvsp[-1].node)->storageClass);
		 }
#line 4032 "parser.tab.c"
    break;

  case 159: /* parameter_declaration: declaration_specifiers abstract_declarator  */
#line 1388 "parser.y"
                                                 { (yyval.node) = new Node("parameter declaration", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4038 "parser.tab.c"
    break;

  case 160: /* parameter_declaration: declaration_specifiers  */
#line 1389 "parser.y"
                             { (yyval.node) = new Node("parameter declaration", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4044 "parser.tab.c"
    break;

  case 161: /* identifier_list: IDENTIFIER  */
#line 1393 "parser.y"
                 { (yyval.node) = new Node("identifier list", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4050 "parser.tab.c"
    break;

  case 162: /* identifier_list: identifier_list ',' IDENTIFIER  */
#line 1394 "parser.y"
                                     { (yyvsp[-2].node)->addChild((yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node); }
#line 4056 "parser.tab.c"
    break;

  case 163: /* type_name: specifier_qualifier_list  */
#line 1398 "parser.y"
                               { (yyval.node) = new Node("type name", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4062 "parser.tab.c"
    break;

  case 164: /* type_name: specifier_qualifier_list abstract_declarator  */
#line 1399 "parser.y"
                                                   { (yyval.node) = new Node("type name", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4068 "parser.tab.c"
    break;

  case 165: /* abstract_declarator: pointer  */
#line 1403 "parser.y"
              { (yyval.node) = new Node("abstract declarator", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4074 "parser.tab.c"
    break;

  case 166: /* abstract_declarator: direct_abstract_declarator  */
#line 1404 "parser.y"
                                 { (yyval.node) = new Node("abstract declarator", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4080 "parser.tab.c"
    break;

  case 167: /* abstract_declarator: pointer direct_abstract_declarator  */
#line 1405 "parser.y"
                                         { (yyval.node) = new Node("abstract declarator", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4086 "parser.tab.c"
    break;

  case 168: /* direct_abstract_declarator: '(' abstract_declarator ')'  */
#line 1409 "parser.y"
                                  { (yyval.node) = new Node("direct_abstract_declarator", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); }
#line 4092 "parser.tab.c"
    break;

  case 169: /* direct_abstract_declarator: '[' ']'  */
#line 1410 "parser.y"
              { (yyval.node) = new Node("direct_abstract_declarator", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4098 "parser.tab.c"
    break;

  case 170: /* direct_abstract_declarator: '[' constant_expression ']'  */
#line 1411 "parser.y"
                                  { (yyval.node) = new Node("direct_abstract_declarator", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4104 "parser.tab.c"
    break;

  case 171: /* direct_abstract_declarator: direct_abstract_declarator '[' ']'  */
#line 1412 "parser.y"
                                         { (yyvsp[-2].node)->addChild((yyvsp[-1].node)); (yyvsp[-2].node)->addChild((yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node); }
#line 4110 "parser.tab.c"
    break;

  case 172: /* direct_abstract_declarator: direct_abstract_declarator '[' constant_expression ']'  */
#line 1413 "parser.y"
                                                             { (yyvsp[-3].node)->addChild((yyvsp[-2].node)); (yyvsp[-3].node)->addChild((yyvsp[-1].node)); (yyvsp[-3].node)->addChild((yyvsp[0].node)); (yyval.node) = (yyvsp[-3].node); }
#line 4116 "parser.tab.c"
    break;

  case 173: /* direct_abstract_declarator: '(' ')'  */
#line 1414 "parser.y"
              { (yyval.node) = new Node("direct_abstract_declarator", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4122 "parser.tab.c"
    break;

  case 174: /* direct_abstract_declarator: '(' parameter_type_list ')'  */
#line 1415 "parser.y"
                                  { (yyval.node) = new Node("direct_abstract_declarator", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); }
#line 4128 "parser.tab.c"
    break;

  case 175: /* direct_abstract_declarator: direct_abstract_declarator '(' ')'  */
#line 1416 "parser.y"
                                         { (yyval.node) = (yyvsp[-2].node); }
#line 4134 "parser.tab.c"
    break;

  case 176: /* direct_abstract_declarator: direct_abstract_declarator '(' parameter_type_list ')'  */
#line 1417 "parser.y"
                                                             { (yyvsp[-3].node)->addChild((yyvsp[-1].node)); (yyval.node) = (yyvsp[-3].node); }
#line 4140 "parser.tab.c"
    break;

  case 177: /* initializer: assignment_expression  */
#line 1421 "parser.y"
                            { 
        // $$ = new Node("initializer", "", 0); $$->addChild($1);
        (yyval.node)=(yyvsp[0].node);
         }
#line 4149 "parser.tab.c"
    break;

  case 178: /* initializer: '{' initializer_list '}'  */
#line 1425 "parser.y"
                               { (yyval.node) = new Node("initializer", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4155 "parser.tab.c"
    break;

  case 179: /* initializer: '{' initializer_list ',' '}'  */
#line 1426 "parser.y"
                                   { (yyval.node) = new Node("initializer", "", 0); (yyval.node)->addChild((yyvsp[-3].node)); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4161 "parser.tab.c"
    break;

  case 180: /* initializer_list: initializer  */
#line 1430 "parser.y"
                  { 
        // $$ = new Node("initializer list", "", 0); $$->addChild($1); 
        (yyval.node)=(yyvsp[0].node);
        }
#line 4170 "parser.tab.c"
    break;

  case 181: /* initializer_list: initializer_list ',' initializer  */
#line 1434 "parser.y"
                                       { (yyvsp[-2].node)->addChild((yyvsp[-1].node)); (yyvsp[-2].node)->addChild((yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node); (yyval.node)->res = (yyvsp[0].node)->res; }
#line 4176 "parser.tab.c"
    break;

  case 182: /* statement: labeled_statement  */
#line 1438 "parser.y"
                        { (yyval.node) = (yyvsp[0].node);instr_cnt = instruction_count; }
#line 4182 "parser.tab.c"
    break;

  case 183: /* statement: compound_statement  */
#line 1439 "parser.y"
                         { (yyval.node) = (yyvsp[0].node);instr_cnt = instruction_count; }
#line 4188 "parser.tab.c"
    break;

  case 184: /* statement: expression_statement  */
#line 1440 "parser.y"
                           {
        (yyval.node) = (yyvsp[0].node);
        (yyval.node)= perform_expression((yyvsp[0].node),(yyval.node));
        instr_cnt = instruction_count;
        }
#line 4198 "parser.tab.c"
    break;

  case 185: /* statement: selection_statement  */
#line 1445 "parser.y"
                          { (yyval.node) = (yyvsp[0].node);instr_cnt = instruction_count; }
#line 4204 "parser.tab.c"
    break;

  case 186: /* statement: iteration_statement  */
#line 1446 "parser.y"
                          { (yyval.node) = (yyvsp[0].node);instr_cnt = instruction_count; }
#line 4210 "parser.tab.c"
    break;

  case 187: /* statement: jump_statement  */
#line 1447 "parser.y"
                     { (yyval.node) = (yyvsp[0].node);instr_cnt = instruction_count; }
#line 4216 "parser.tab.c"
    break;

  case 188: /* labeled_statement: IDENTIFIER ':' M_label statement  */
#line 1451 "parser.y"
                                       { 
        (yyval.node) = new Node("labeled statement", "", 0); (yyval.node)->addChild((yyvsp[-3].node)); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[0].node));
        (yyval.node)=perform_label_identifier((yyvsp[-3].node),(yyvsp[-1].line_no),(yyvsp[0].node),(yyval.node));
        
        // if(labelMap.find($1->value) != labelMap.end()){
        //     semanticError("Label already defined", yylineno);
        //     $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        // }
        // else labelMap[$1->value].push_back(1);
    }
#line 4231 "parser.tab.c"
    break;

  case 189: /* labeled_statement: CASE constant_expression ':' M_label block_item  */
#line 1461 "parser.y"
                                                      { 
        (yyval.node) = new Node("labeled statement", "", 0); (yyval.node)->addChild((yyvsp[-4].node)); (yyval.node)->addChild((yyvsp[-3].node)); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[0].node)); 
      
        if((yyvsp[-3].node)->dataType->name != "int"){
            semanticError("Case label must be an integer", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        perform_label_case((yyvsp[-3].node),(yyvsp[-1].line_no));
        
    }
#line 4246 "parser.tab.c"
    break;

  case 190: /* labeled_statement: DEFAULT ':' M_label statement  */
#line 1471 "parser.y"
                                    { 
        (yyval.node) = new Node("labeled statement", "", 0); (yyval.node)->addChild((yyvsp[-3].node)); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[0].node));
        // $$=perform_label_default($3,$4,$$); 
             default_cnt++;
        // GOTO_* goto_ =makeGOTO2($3);
            defaultLabel = (yyvsp[-1].line_no);
            GOTO_* g = makeGOTO1();
            switchBreaks.top()->push_back(g);
         }
#line 4260 "parser.tab.c"
    break;

  case 191: /* $@7: %empty  */
#line 1484 "parser.y"
        {if(!isFor){
            currentScope = currentScope->enterScope();
            }
         else isFor=false; }
#line 4269 "parser.tab.c"
    break;

  case 192: /* compound_statement: '{' $@7 '}'  */
#line 1487 "parser.y"
                                 {
        (yyval.node) = new Node("compound_statement", "", 0);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
        currentScope = currentScope->exitScope();
    }
#line 4280 "parser.tab.c"
    break;

  case 193: /* $@8: %empty  */
#line 1493 "parser.y"
          {
        if(!isFor){
            currentScope = currentScope->enterScope();
            }
        else isFor=false;
         }
#line 4291 "parser.tab.c"
    break;

  case 194: /* compound_statement: '{' $@8 block_item_list '}'  */
#line 1498 "parser.y"
                               {
        (yyval.node) = new Node("compound_statement", "", 0);
        (yyval.node)->addChild((yyvsp[-3].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
        currentScope = currentScope->exitScope();
    }
#line 4303 "parser.tab.c"
    break;

  case 195: /* compound_statement_no_scope: '{' '}'  */
#line 1508 "parser.y"
                  {
		(yyval.node) = new Node("compound_statement_no_scope", "", 0);
		(yyval.node)->addChild((yyvsp[-1].node));
		(yyval.node)->addChild((yyvsp[0].node));
	}
#line 4313 "parser.tab.c"
    break;

  case 196: /* compound_statement_no_scope: '{' block_item_list '}'  */
#line 1513 "parser.y"
                                  {
		(yyval.node) = new Node("compound_statement_no_scope", "", 0);
		(yyval.node)->addChild((yyvsp[-2].node));
		(yyval.node)->addChild((yyvsp[-1].node));
		(yyval.node)->addChild((yyvsp[0].node));
	}
#line 4324 "parser.tab.c"
    break;

  case 197: /* block_item_list: block_item  */
#line 1522 "parser.y"
                 { 
        (yyval.node) = new Node("block_item_list", "", 0); (yyval.node)->addChild((yyvsp[0].node)); 
        (yyval.node) = perform_block_item((yyvsp[0].node),(yyval.node));
        }
#line 4333 "parser.tab.c"
    break;

  case 198: /* $@9: %empty  */
#line 1526 "parser.y"
                      { if ( (yyvsp[0].node) != nullptr && (yyvsp[0].node)->nextlist.size() != 0 ) { backpatch((yyvsp[0].node)->nextlist,instruction_count+1); } }
#line 4339 "parser.tab.c"
    break;

  case 199: /* block_item_list: block_item_list $@9 block_item  */
#line 1526 "parser.y"
                                                                                                                                       { 
        (yyvsp[-2].node)->addChild((yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node); 
        (yyval.node) = perform_block_item_list((yyvsp[-2].node),(yyvsp[0].node),(yyval.node));
        }
#line 4348 "parser.tab.c"
    break;

  case 200: /* block_item: declaration  */
#line 1533 "parser.y"
                  { (yyval.node) = new Node("block_item", "", 0); (yyval.node)->addChild((yyvsp[0].node)); }
#line 4354 "parser.tab.c"
    break;

  case 201: /* block_item: statement  */
#line 1534 "parser.y"
                { (yyval.node) = new Node("block_item", "", 0); (yyval.node)->addChild((yyvsp[0].node));
            (yyval.node) =(yyvsp[0].node);
    }
#line 4362 "parser.tab.c"
    break;

  case 202: /* block_item: error  */
#line 1537 "parser.y"
            { yyerrok; }
#line 4368 "parser.tab.c"
    break;

  case 203: /* expression_statement: ';'  */
#line 1541 "parser.y"
          { (yyval.node) = new Node("expression statement", "", 0); }
#line 4374 "parser.tab.c"
    break;

  case 204: /* expression_statement: expression ';'  */
#line 1542 "parser.y"
                     { (yyval.node) = (yyvsp[-1].node); }
#line 4380 "parser.tab.c"
    break;

  case 205: /* selection_statement: IF '(' expression M_FALSE ')' M_label statement  */
#line 1546 "parser.y"
                                                                 { 
        (yyval.node) = new Node("selection_statement", "", 0); (yyval.node)->addChild((yyvsp[-6].node)); (yyval.node)->addChild((yyvsp[-4].node)); (yyval.node)->addChild((yyvsp[0].node));
      if((yyvsp[-4].node)->dataType->name != "bool"){
            semanticError("Condition of if statement should be boolean", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } else {
            //$$->dataType = $5->dataType;
            (yyval.node) =  perform_if((yyvsp[-4].node),(yyvsp[-3].goto_),instr_cnt,(yyvsp[0].node),NULL,0,NULL,(yyval.node));
            // instruction_count--;
            instr_cnt = 0;
      } }
#line 4396 "parser.tab.c"
    break;

  case 206: /* selection_statement: IF '(' expression M_FALSE ')' M_label statement ELSE M_GOTO M_label statement  */
#line 1557 "parser.y"
                                                                                     { 
        (yyval.node) = new Node("selection_statement", "", 0); (yyval.node)->addChild((yyvsp[-10].node)); (yyval.node)->addChild((yyvsp[-8].node)); (yyval.node)->addChild((yyvsp[-4].node)); (yyval.node)->addChild((yyvsp[-3].node)); (yyval.node)->addChild((yyvsp[0].node));
        if((yyvsp[-8].node)->dataType->name != "bool"){
            semanticError("Condition of if statement should be boolean", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } else {
            //$$->dataType = $5->dataType;
            (yyval.node) = perform_if((yyvsp[-8].node),(yyvsp[-7].goto_),instr_cnt,(yyvsp[-4].node),(yyvsp[-2].goto_),(yyvsp[-1].line_no),(yyvsp[0].node),(yyval.node));
            // instruction_count--;
            instr_cnt = 0;
      }
         }
#line 4413 "parser.tab.c"
    break;

  case 207: /* $@10: %empty  */
#line 1569 "parser.y"
                                {
             inSwitch = true;
             switchExprStack.push((yyvsp[-1].node)->res);
             switchCaseStack.push(new std::vector<SwitchCase>());
             switchBreaks.push(new std::vector<GOTO_*>());

        // Save GOTO_* for backpatching later
        // 👇 Declare it outside so it's accessible later
             GOTO_* jumpOverCasesTemp = makeGOTO1();

        // Save it in a helper location manually
        // Can't do $<type>$ in this structure, so we'll carry it down via C++ closure
             parser_switch_jump = jumpOverCasesTemp;
            }
#line 4432 "parser.tab.c"
    break;

  case 208: /* selection_statement: SWITCH '(' expression ')' $@10 statement  */
#line 1583 "parser.y"
        { 
            (yyval.node) = new Node("selection_statement", "", 0); (yyval.node)->addChild((yyvsp[-5].node)); (yyval.node)->addChild((yyvsp[-3].node)); (yyval.node)->addChild((yyvsp[0].node));
            if((yyvsp[-3].node)->dataType->name != "int"){
                semanticError("Condition of switch statement should be integer", yylineno);
                (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
            }
            if(default_cnt > 1){
                semanticError("Multiple default labels in switch statement", yylineno);
                (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
            }


             long long dispatcherLabel = instruction_count;
             std::vector<GOTO_*> jumpToDispatcher;
             jumpToDispatcher.push_back(parser_switch_jump);  // use saved jump
             backpatch(jumpToDispatcher, dispatcherLabel);
            
             Address* switchExpr = switchExprStack.top();

             for (const SwitchCase& sc : *switchCaseStack.top()) {
                Address* temp = create_new_temp_variable();
                emit("==", switchExpr, sc.value, temp);
                GOTO_* g = makeGOTO3(temp, true);
                std::vector<GOTO_*> toPatch = {g};
                backpatch(toPatch, sc.body_label);
             }

             if (defaultLabel != -1) {
                 makeGOTO2(defaultLabel);
             }
             perform_switch(instruction_count);
             default_cnt = 0;
             inSwitch = false;
             defaultLabel = -1;
        }
#line 4472 "parser.tab.c"
    break;

  case 209: /* $@11: %empty  */
#line 1622 "parser.y"
            {inloop = true;breakStack.push(new vector<GOTO_*>());continueStack.push(new vector<GOTO_*>());}
#line 4478 "parser.tab.c"
    break;

  case 210: /* iteration_statement: WHILE $@11 '(' M_label expression M_FALSE ')' M_label statement  */
#line 1623 "parser.y"
                                                                 { 
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-8].node)); (yyval.node)->addChild((yyvsp[-4].node)); (yyval.node)->addChild((yyvsp[0].node));

        if((yyvsp[-4].node)->dataType->name != "bool"){
            semanticError("Condition of while statement should be boolean", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } else {
            //$$->dataType = $5->dataType;
            (yyval.node)=perform_while((yyvsp[-5].line_no),(yyvsp[-4].node),(yyvsp[-3].goto_),(yyvsp[-1].line_no),(yyvsp[0].node),(yyval.node),instr_cnt+1);
      }
              inloop = false; 
      }
#line 4495 "parser.tab.c"
    break;

  case 211: /* $@12: %empty  */
#line 1635 "parser.y"
         {inloop = true;breakStack.push(new vector<GOTO_*>());continueStack.push(new vector<GOTO_*>());}
#line 4501 "parser.tab.c"
    break;

  case 212: /* iteration_statement: DO $@12 M_label statement WHILE '(' M_label expression M_FALSE ')' ';'  */
#line 1635 "parser.y"
                                                                                                                                                                         { 
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-10].node)); (yyval.node)->addChild((yyvsp[-7].node)); (yyval.node)->addChild((yyvsp[-6].node)); (yyval.node)->addChild((yyvsp[-3].node));

        if((yyvsp[-3].node)->dataType->name != "bool"){
            semanticError("Condition of while statement should be boolean", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } else {
            //$$->dataType = $5->dataType;
            (yyval.node)=perform_do_while((yyvsp[-8].line_no),(yyvsp[-7].node),(yyvsp[-4].line_no),(yyvsp[-3].node),(yyvsp[-2].goto_),(yyval.node),instruction_count+1);
      } 
              inloop = false;
      }
#line 4518 "parser.tab.c"
    break;

  case 213: /* $@13: %empty  */
#line 1647 "parser.y"
                                                                        { if ( (yyvsp[0].node) != nullptr ) { (yyvsp[0].node)->falselist.push_back(makeGOTO3((yyvsp[0].node)->res,false)); } }
#line 4524 "parser.tab.c"
    break;

  case 214: /* iteration_statement: for_nonterm '(' expression_statement M_label expression_statement $@13 ')' M_label statement  */
#line 1647 "parser.y"
                                                                                                                                                                               { 
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-8].node)); (yyval.node)->addChild((yyvsp[-6].node)); (yyval.node)->addChild((yyvsp[-4].node)); (yyval.node)->addChild((yyvsp[0].node));
            if((yyvsp[-4].node)->dataType->name != "bool"){
                semanticError("Condition of for statement should be boolean", yylineno);
                (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
             }
             else{
                (yyval.node) = perform_for((yyvsp[-6].node),(yyvsp[-5].line_no),(yyvsp[-4].node),(yyvsp[-1].line_no),(yyvsp[0].node),(yyval.node),instr_cnt+1);
             }
        inloop = false;
    }
#line 4540 "parser.tab.c"
    break;

  case 215: /* $@14: %empty  */
#line 1658 "parser.y"
                                                                        { if ( (yyvsp[0].node) != nullptr ) { (yyvsp[0].node)->falselist.push_back(makeGOTO3((yyvsp[0].node)->res,false)); } }
#line 4546 "parser.tab.c"
    break;

  case 216: /* iteration_statement: for_nonterm '(' expression_statement M_label expression_statement $@14 M_GOTO M_label expression M_GOTO ')' M_label statement  */
#line 1658 "parser.y"
                                                                                                                                                                                                               { 
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-12].node)); (yyval.node)->addChild((yyvsp[-10].node)); (yyval.node)->addChild((yyvsp[-8].node)); (yyval.node)->addChild((yyvsp[-4].node)); (yyval.node)->addChild((yyvsp[0].node)); 
            if((yyvsp[-8].node)->dataType->name != "bool"){
                semanticError("Condition of for statement should be boolean", yylineno);
                (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
             }
             else{
                (yyval.node) = perform_for_((yyvsp[-10].node),(yyvsp[-9].line_no),(yyvsp[-8].node),(yyvsp[-6].goto_),(yyvsp[-5].line_no),(yyvsp[-4].node),(yyvsp[-3].goto_),(yyvsp[-1].line_no),(yyvsp[0].node),(yyval.node),instr_cnt+1);
             }
        inloop = false;
              }
#line 4562 "parser.tab.c"
    break;

  case 217: /* $@15: %empty  */
#line 1669 "parser.y"
                                                                { if ( (yyvsp[0].node) != nullptr ) { (yyvsp[0].node)->falselist.push_back(makeGOTO3((yyvsp[0].node)->res,false)); } }
#line 4568 "parser.tab.c"
    break;

  case 218: /* iteration_statement: for_nonterm '(' declaration M_label expression_statement $@15 ')' M_label statement  */
#line 1669 "parser.y"
                                                                                                                                                                       { 
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-8].node)); (yyval.node)->addChild((yyvsp[-6].node)); (yyval.node)->addChild((yyvsp[-4].node)); (yyval.node)->addChild((yyvsp[0].node)); 

            if((yyvsp[-4].node)->dataType->name != "bool"){
                semanticError("Condition of for statement should be boolean", yylineno);
                (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
             }
             else{
                (yyval.node) = perform_for((yyvsp[-6].node),(yyvsp[-5].line_no),(yyvsp[-4].node),(yyvsp[-1].line_no),(yyvsp[0].node),(yyval.node),instr_cnt+1);
             }
            inloop = false;
              }
#line 4585 "parser.tab.c"
    break;

  case 219: /* $@16: %empty  */
#line 1681 "parser.y"
                                                                { if ( (yyvsp[0].node) != nullptr ) { (yyvsp[0].node)->falselist.push_back(makeGOTO3((yyvsp[0].node)->res,false)); } }
#line 4591 "parser.tab.c"
    break;

  case 220: /* iteration_statement: for_nonterm '(' declaration M_label expression_statement $@16 M_GOTO M_label expression M_GOTO ')' M_label statement  */
#line 1681 "parser.y"
                                                                                                                                                                                                        {
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-12].node)); (yyval.node)->addChild((yyvsp[-10].node)); (yyval.node)->addChild((yyvsp[-8].node)); (yyval.node)->addChild((yyvsp[-4].node)); (yyval.node)->addChild((yyvsp[0].node));

            if((yyvsp[-8].node)->dataType->name != "bool"){
                semanticError("Condition of for statement should be boolean", yylineno);
                (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
             }
             else{
                (yyval.node) = perform_for_((yyvsp[-10].node),(yyvsp[-9].line_no),(yyvsp[-8].node),(yyvsp[-6].goto_),(yyvsp[-5].line_no),(yyvsp[-4].node),(yyvsp[-3].goto_),(yyvsp[-1].line_no),(yyvsp[0].node),(yyval.node),instr_cnt+1);
             }
                inloop = false;
                 // | UNTIL {inloop = true;} '(' expression ')' statement { $$ = new Node("jump_statement", "", 0); $$->addChild($1); $$->addChild($4); $$->addChild($6);
                //     inloop = false;
                //     if($4->dataType->name != "bool"){
                //         semanticError("Condition of until loop statement should be boolean", yylineno);
                //         $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
                //     } else {
                //         //$$->dataType = $5->dataType;
                //   } }
              }
#line 4616 "parser.tab.c"
    break;

  case 221: /* for_nonterm: FOR  */
#line 1704 "parser.y"
          {currentScope = currentScope->enterScope();isFor =true;(yyval.node) = (yyvsp[0].node);inloop = true;breakStack.push(new vector<GOTO_*>());continueStack.push(new vector<GOTO_*>()); }
#line 4622 "parser.tab.c"
    break;

  case 222: /* jump_statement: GOTO IDENTIFIER ';'  */
#line 1708 "parser.y"
                          { 
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); 
        (yyval.node)=perform_goto((yyvsp[-1].node),(yyval.node));
        }
#line 4631 "parser.tab.c"
    break;

  case 223: /* jump_statement: CONTINUE ';'  */
#line 1712 "parser.y"
                   { 
        if(!inloop){
            semanticError("continue statement not in loop", yylineno);
        }
        
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)=perform_jump((yyvsp[-1].node),(yyval.node),instruction_count,inSwitch);
         
         }
#line 4645 "parser.tab.c"
    break;

  case 224: /* jump_statement: BREAK ';'  */
#line 1721 "parser.y"
                { 
        if(!inloop && !inSwitch){
            semanticError("break statement not in loop or switch", yylineno);
        }
        
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-1].node)); 
        (yyval.node)=perform_jump((yyvsp[-1].node),(yyval.node),instruction_count,inSwitch);
        }
#line 4658 "parser.tab.c"
    break;

  case 225: /* jump_statement: RETURN ';'  */
#line 1729 "parser.y"
                 { 
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-1].node));
        
        
        if(!inFunction){
            semanticError("Return statement not in function", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else if(returnType->name != "void"){
            semanticError("Return type mismatch", yylineno);
            (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else {(yyval.node)->dataType = voidType;
            (yyval.node)=perform_jump((yyvsp[-1].node),(yyval.node),0,inSwitch);
        }
    }
#line 4679 "parser.tab.c"
    break;

  case 226: /* jump_statement: RETURN expression ';'  */
#line 1745 "parser.y"
                            { 
        (yyval.node) = new Node("jump_statement", "", 0); (yyval.node)->addChild((yyvsp[-2].node)); (yyval.node)->addChild((yyvsp[-1].node)); 
        
       
            if(!inFunction){
                semanticError("Return statement not in function", yylineno);
                (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
            }
            else if(returnType->name != (yyvsp[-1].node)->dataType->name){
                semanticError("Return type mismatch ", yylineno);
                (yyval.node)->dataType = new Type(TypeKind::Undefined, "type_error", 4);
            }
            else{
                (yyval.node)->dataType = (yyvsp[-1].node)->dataType;
              //  instruction_count--;
                (yyval.node)=perform_return((yyvsp[-1].node),(yyval.node));
            }
         }
#line 4702 "parser.tab.c"
    break;

  case 227: /* translation_unit: external_declaration  */
#line 1766 "parser.y"
                           { root = new Node("translation_unit", "", 0); root->addChild((yyvsp[0].node)); }
#line 4708 "parser.tab.c"
    break;

  case 228: /* translation_unit: translation_unit external_declaration  */
#line 1767 "parser.y"
                                            { (yyvsp[-1].node)->addChild((yyvsp[0].node)); root = (yyvsp[-1].node); }
#line 4714 "parser.tab.c"
    break;

  case 229: /* external_declaration: function_definition  */
#line 1771 "parser.y"
                          { (yyval.node) = new Node("external_declaration", "", 0); (yyval.node)->addChild((yyvsp[0].node));  }
#line 4720 "parser.tab.c"
    break;

  case 230: /* external_declaration: declaration  */
#line 1772 "parser.y"
                  { (yyval.node) = new Node("external_declaration", "", 0); (yyval.node)->addChild((yyvsp[0].node));  }
#line 4726 "parser.tab.c"
    break;

  case 231: /* external_declaration: error  */
#line 1773 "parser.y"
            { yyerrok; }
#line 4732 "parser.tab.c"
    break;

  case 232: /* function_definition: declaration_specifiers declarator compound_statement_no_scope  */
#line 1777 "parser.y"
                                                                    {
        (yyval.node) = new Node("function_definition", "", 0);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));
		currentScope->insertFuncSymbol((yyvsp[-1].node)->value, (yyvsp[-2].node)->dataType, 0, 0,(yyvsp[-1].node)->paramTypes,0,(yyvsp[-2].node)->storageClass);
		currentScope = currentScope->exitScope();
        if(currentScope->parent == nullptr)globalScope->insertFuncSymbol((yyvsp[-1].node)->value, (yyvsp[-2].node)->dataType, 0, 0,(yyvsp[-1].node)->paramTypes,0,(yyvsp[-2].node)->storageClass);
        inFunction = false;
        returnType = nullptr;
    }
#line 4748 "parser.tab.c"
    break;

  case 233: /* M_label: %empty  */
#line 1790 "parser.y"
                 {(yyval.line_no)=instruction_count;}
#line 4754 "parser.tab.c"
    break;

  case 234: /* M_GOTO: %empty  */
#line 1791 "parser.y"
                 {(yyval.goto_)=makeGOTO1();}
#line 4760 "parser.tab.c"
    break;

  case 235: /* M_FALSE: %empty  */
#line 1792 "parser.y"
                 {(yyval.goto_)=makeGOTO3(nullptr,false);}
#line 4766 "parser.tab.c"
    break;


#line 4770 "parser.tab.c"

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
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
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
  if (yychar != YYEMPTY)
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
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 1795 "parser.y"


void yyerror(const char *s) {
    fprintf(errorfile, "At line_no:%d %s\n", yylineno, s);
    yyclearin;
}



int main() {
    errorfile = tmpfile();
    if (!errorfile) {
        perror("Could not open errorfile");
        exit(EXIT_FAILURE);
    }
    tacfile = tmpfile();
    if (!tacfile) {
        perror("Could not open tacfile");
        exit(EXIT_FAILURE);
    }
    // printf("------------------------------------------------------\n");
    // printf("%-25s %-25s\n", "Lexeme", "Token");
    // printf("------------------------------------------------------\n");
    yyparse();
    print_TAC();
    // printf("------------------------------------------------------\n");
    // printf("\n\n\n");
    // printf("Parser output: \n");
    // printf("------------------------------------------------------\n");
    // printf("%-25s %-25s\n", "Lexeme", "Token_type");
    printAllErrors();
    printf("------------------------------------------------------\n");
    printf("------------------------------------------------------\n");
    print_tac();
    printf("------------------------------------------------------\n");
    printf("------------------------------------------------------\n");

    //currentScope->display();
   // printf("global scope:\n");
   // globalScope->display();
    /* if (root) {
        generateGraph(root, "../ast.dot");
    } */

	// delete root;\
    // basicfile = tmpfile();
    //if (!tacfile) {
    //    perror("Could not open tacfile");
    //    exit(EXIT_FAILURE);
    //} 
    build_basic_blocks();
    //print_basic_blocks();
    compute_next_use() ;
    print_next_use_info();
    printblocks();
    return 0;
}
