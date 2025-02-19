%{
#include "parser.tab.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int lineno=1;
void print_token(const string &token, const string &lexeme) {
    printf("%-25s %-25s\n",token.c_str(),lexeme.c_str());
}

void inc_liineno(){
    int i=0;
    while(yytext[i]!='\0'){
        if(yytext[i]=='\n'){
            lineno++;
        }
        i++;
    }
}
%}


D			[0-9]
L			[a-zA-Z_]
H			[a-fA-F0-9]
E			[Ee][+-]?{D}+
FS			(f|F|l|L)
IS			(u|U|l|L)*
WS          [ \t\r]+

%%

[\n]                      {lineno++;}
{WS}                      {;}
"alignas"                 { print_token("keyword", yytext); return(ALIGNAS); }     
"alignof"                 { print_token("keyword", yytext); return(ALIGNOF); }
"asm"                     { print_token("keyword", yytext); return(ASM); }
"auto"                    { print_token("keyword", yytext); return(AUTO); }
"bool"                    { print_token("keyword", yytext); return(BOOL); }
"break"                   { print_token("keyword", yytext); return(BREAK); }
"case"                    { print_token("keyword", yytext); return(CASE); }
"char"                    { print_token("keyword", yytext); return(CHAR); }
"char16_t"                { print_token("keyword", yytext); return(CHAR16_T); }
"char32_t"                { print_token("keyword", yytext); return(CHAR32_T); }
"class"                   { print_token("keyword", yytext); return(CLASS); }
"const"                   { print_token("keyword", yytext); return(CONST); }
"constexpr"               { print_token("keyword", yytext); return(CONSTEXPR); } 
"const_cast"              { print_token("keyword", yytext); return(CONST_CAST); } 
"continue"                { print_token("keyword", yytext); return(CONTINUE); }
"decltype"                { print_token("keyword", yytext); return(DECLTYPE); }
"default"                 { print_token("keyword", yytext); return(DEFAULT); }
"delete"                  { print_token("keyword", yytext); return(DELETE); }
"do"                      { print_token("keyword", yytext); return(DO); }
"double"                  { print_token("keyword", yytext); return(DOUBLE); }
"dynamic_cast"            { print_token("keyword", yytext); return(DYNAMIC_CAST); }
"else"                    { print_token("keyword", yytext); return(ELSE); }
"enum"                    { print_token("keyword", yytext); return(ENUM); }
"explicit"                { print_token("keyword", yytext); return(EXPLICIT); }
"export"                  { print_token("keyword", yytext); return(EXPORT); }
"extern"                  { print_token("keyword", yytext); return(EXTERN); }
"false"                   { print_token("keyword", yytext); return(FALSE); }
"float"                   { print_token("keyword", yytext); return(FLOAT); }
"for"                     { print_token("keyword", yytext); return(FOR); }
"friend"                  { print_token("keyword", yytext); return(FRIEND); }
"goto"                    { print_token("keyword", yytext); return(GOTO); }
"if"                      { print_token("keyword", yytext); return(IF); }
"inline"                  { print_token("keyword", yytext); return(INLINE); }
"int"                     { print_token("keyword", yytext); return(INT); }
"long"                    { print_token("keyword", yytext); return(LONG); }
"mutable"                 { print_token("keyword", yytext); return(MUTABLE); }
"namespace"               { print_token("keyword", yytext); return(NAMESPACE); }
"new"                     { print_token("keyword", yytext); return(NEW); }
"noexcept"                { print_token("keyword", yytext); return(NOEXCEPT); }
"nullptr"                 { print_token("keyword", yytext); return(NULLPTR); }
"operator"                { print_token("keyword", yytext); return(OPERATOR); }
"private"                 { print_token("keyword", yytext); return(PRIVATE); }
"protected"               { print_token("keyword", yytext); return(PROTECTED); }
"public"                  { print_token("keyword", yytext); return(PUBLIC); }
"register"                { print_token("keyword", yytext); return(REGISTER); }
"reinterpret_cast"        { print_token("keyword", yytext); return(REINTERPRET_CAST); }
"return"                  { print_token("keyword", yytext); return(RETURN); }
"short"                   { print_token("keyword", yytext); return(SHORT); }
"signed"                  { print_token("keyword", yytext); return(SIGNED); }
"sizeof"                  { print_token("keyword", yytext); return(SIZEOF); }
"static"                  { print_token("keyword", yytext); return(STATIC); }
"static_assert"           { print_token("keyword", yytext); return(STATIC_ASSERT); }
"static_cast"             { print_token("keyword", yytext); return(STATIC_CAST); }
"struct"                  { print_token("keyword", yytext); return(STRUCT); }
"switch"                  { print_token("keyword", yytext); return(SWITCH); }
"template"                { print_token("keyword", yytext); return(TEMPLATE); }
"this"                    { print_token("keyword", yytext); return(THIS); }
"thread_local"            { print_token("keyword", yytext); return(THREAD_LOCAL); }
"true"                    { print_token("keyword", yytext); return(TRUE); }
"typedef"                 { print_token("keyword", yytext); return(TYPEDEF); }
typeid                    { print_token("keyword", yytext); return(TYPEID); }
"typename"                { print_token("keyword", yytext); return(TYPE_NAME); }
"union"                   { print_token("keyword", yytext); return(UNION); }
"unsigned"                { print_token("keyword", yytext); return(UNSIGNED); }
"using"                   { print_token("keyword", yytext); return(USING); }
"void"                    { print_token("keyword", yytext); return(VOID); }
"virtual"                 { print_token("keyword", yytext); return(VIRTUAL); }
"volatile"                { print_token("keyword", yytext); return(VOLATILE); }
"wchar_t"                 { print_token("keyword", yytext); return(WCHAR_T); }
"while"                   { print_token("keyword", yytext); return(WHILE); }

{L}({L}|{D})*             { print_token("Identifier", yytext); return(IDENTIFIER); }

0[xX]{H}+{IS}?            { print_token("Literal", yytext); return(CONSTANT); }
0[oO][0-7]+{IS}?          { print_token("Literal", yytext); return(CONSTANT); }
0[bB][0-1]+{IS}?          { print_token("Literal", yytext); return(CONSTANT); }
{D}+{IS}?                 { print_token("Literal", yytext); return(CONSTANT); }
L?'(\\.|[^\\'])+'         { print_token("Literal", yytext); return(CHAR_LITERAL); }
{D}+{E}{FS}?              { print_token("Literal", yytext); return(DECIMAL); }
{D}*"."{D}+({E})?{FS}?    { print_token("Literal", yytext); return(DECIMAL); }
{D}+"."{D}*({E})?{FS}?    { print_token("Literal", yytext); return(DECIMAL); }
L?\"(\\.|[^\\"\n])*\"     { print_token("Literal", yytext); return(STRING_LITERAL); }

"..."                     { print_token("ELLIPSIS", yytext); return(ELLIPSIS); }
"::"                      { print_token("SCOPE_RESOLUTION", yytext); return(SCOPE_RESOLUTION); }
"?"                       { print_token("TERNARY_OPERATOR", yytext); return('?'); }
"+"                       { print_token("ADD_OPERATOR", yytext); return('+'); }
"-"                       { print_token("SUB_OPERATOR", yytext); return('-'); }
"*"                       { print_token("MUL_OPERATOR", yytext); return('*'); }
"/"                       { print_token("DIV_OPERATOR", yytext); return('/'); }
"%"                       { print_token("MOD_OPERATOR", yytext); return('%'); }
"^"                       { print_token("BITWISE_XOR", yytext); return('^'); }
"~"                       { print_token("BITWISE_NOT", yytext); return('~'); }
"&"                       { print_token("BITWISE_AND", yytext); return('&'); }
"|"                       { print_token("BITWISE_OR", yytext); return('|'); }
"!"                       { print_token("LOGICAL_NOT", yytext); return('!'); }
"<<"                      { print_token("BITWISE_LEFT_SHIFT", yytext); return(LEFT_OP); }
">>"                      { print_token("BITWISE_RIGHT_SHIFT", yytext); return(RIGHT_OP); }
"="                       { print_token("ASSIGNMENT_OPERATOR", yytext); return('='); }
"+="                      { print_token("ADD_ASSIGN", yytext); return(ADD_ASSIGN); }
"-="                      { print_token("SUB_ASSIGN", yytext); return(SUB_ASSIGN); }
"*="                      { print_token("MUL_ASSIGN", yytext); return(MUL_ASSIGN); }
"/="                      { print_token("DIV_ASSIGN", yytext); return(DIV_ASSIGN); }
"%="                      { print_token("MOD_ASSIGN", yytext); return(MOD_ASSIGN); }
"^="                      { print_token("BITWISE_XOR_ASSIGN", yytext); return(XOR_ASSIGN); }
"&="                      { print_token("BITWISE_AND_ASSIGN", yytext); return(AND_ASSIGN); }
"|="                      { print_token("BITWISE_OR_ASSIGN", yytext); return(OR_ASSIGN); }
"<<="                     { print_token("BITWISE_LEFT_SHIFT_ASSIGN", yytext); return(LEFT_ASSIGN); }
">>="                     { print_token("BITWISE_RIGHT_SHIFT_ASSIGN", yytext); return(RIGHT_ASSIGN); }
"<"                       { print_token("LESS_THAN", yytext); return('<'); }
">"                       { print_token("GREATER_THAN", yytext); return('>'); }
"=="                      { print_token("EQUALITY_OPERATOR", yytext); return(EQ_OP); }
"!="                      { print_token("INEQUALITY_OPERATOR", yytext); return(NE_OP); }
"<="                      { print_token("LESS_THAN_OR_EQUAL", yytext); return(LE_OP); }
">="                      { print_token("GREATER_THAN_OR_EQUAL", yytext); return(GE_OP); }
"&&"                      { print_token("LOGICAL_AND", yytext); return(AND_OP); }
"||"                      { print_token("LOGICAL_OR", yytext); return(OR_OP); }
"++"                      { print_token("INCREMENT_OPERATOR", yytext); return(INC_OP); }
"--"                      { print_token("DECREMENT_OPERATOR", yytext); return(DEC_OP); }
"->"                      { print_token("POINTER_ACCESS", yytext); return(PTR_OP); }
"->*"                     { print_token("POINTER_MEMBER_ACCESS", yytext); return(POINTER_MEMBER_ACCESS); }
"."                       { print_token("DOT_OPERATOR", yytext); return('.'); }
".*"                      { print_token("MEMBER_POINTER_ACCESS", yytext); return(MEMBER_POINTER_ACCESS); }

("{"|"<%")                { print_token("LEFT_BRACE", yytext); return('{'); }
("}"|"%>")                { print_token("RIGHT_BRACE", yytext); return('}'); }
("["|"<:")                { print_token("LEFT_BRACKET", yytext); return('['); }
("]"|":>")                { print_token("RIGHT_BRACKET", yytext); return(']'); }
"("                       { print_token("LEFT_PARENTHESIS", yytext); return('('); }
")"                       { print_token("RIGHT_PARENTHESIS", yytext); return(')'); }                                       
";"                       { print_token("SEMICOLON", yytext); return(';'); }
","                       { print_token("COMMA", yytext); return(','); }
":"                       { print_token("COLON", yytext); return(':'); }


"/*"([^*]|\*+[^*/])*\*+"/"    {inc_liineno();}
"//".*                        {}
  
.                          { }

%%

int yywrap(){
    return 1;
}