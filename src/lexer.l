%{
#include "parser.tab.h"
#include "ast.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// int lineno=1;
void print_token(const string &token, const string &lexeme) {
   // printf("%-25s %-25s\n",token.c_str(),lexeme.c_str());
}

// void inc_liineno(){
//     int i=0;
//     while(yytext[i]!='\0'){
//         if(yytext[i]=='\n'){
//             lineno++;
//         }
//         i++;
//     }
// }
%}


D			[0-9]
L			[a-zA-Z_]
H			[a-fA-F0-9]
E			[Ee][+-]?{D}+
FS			(f|F|l|L)
IS			(u|U|l|L)*
WS          [ \t\r]+

%option yylineno

%%

[\n]                      {}
{WS}                      {;}
"alignas"                 { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(ALIGNAS); }     
"alignof"                 { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(ALIGNOF); }
"asm"                     { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(ASM); }
"auto"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(AUTO); }
"bool"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(BOOL); }
"break"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(BREAK); }
"case"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(CASE); }
"char"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(CHAR); }
"char16_t"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(CHAR16_T); }
"char32_t"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(CHAR32_T); }
"class"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(CLASS); }
"const"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(CONST); }
"constexpr"               { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(CONSTEXPR); } 
"const_cast"              { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(CONST_CAST); } 
"continue"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(CONTINUE); }
"decltype"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(DECLTYPE); }
"default"                 { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(DEFAULT); }
"delete"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(DELETE); }
"do"                      { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(DO); }
"double"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(DOUBLE); }
"dynamic_cast"            { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(DYNAMIC_CAST); }
"else"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(ELSE); }
"enum"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(ENUM); }
"explicit"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(EXPLICIT); }
"export"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(EXPORT); }
"extern"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(EXTERN); }
"false"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(FALSE); }
"float"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(FLOAT); }
"for"                     { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(FOR); }
"friend"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(FRIEND); }
"goto"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(GOTO); }
"if"                      { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(IF); }
"inline"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(INLINE); }
"int"                     { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(INT); }
"long"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(LONG); }
"mutable"                 { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(MUTABLE); }
"namespace"               { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(NAMESPACE); }
"new"                     { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(NEW); }
"noexcept"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(NOEXCEPT); }
"nullptr"                 { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(NULLPTR); }
"operator"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(OPERATOR); }
"private"                 { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(PRIVATE); }
"protected"               { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(PROTECTED); }
"public"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(PUBLIC); }
"register"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(REGISTER); }
"reinterpret_cast"        { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(REINTERPRET_CAST); }
"return"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(RETURN); }
"short"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(SHORT); }
"signed"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(SIGNED); }
"sizeof"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(SIZEOF); }
"static"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(STATIC); }
"static_assert"           { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(STATIC_ASSERT); }
"static_cast"             { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(STATIC_CAST); }
"struct"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(STRUCT); }
"switch"                  { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(SWITCH); }
"template"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(TEMPLATE); }
"this"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(THIS); }
"thread_local"            { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(THREAD_LOCAL); }
"true"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(TRUE); }
"typedef"                 { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(TYPEDEF); }
"typeid"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(TYPEID); }
"typename"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(TYPE_NAME); }
"union"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(UNION); }
"unsigned"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(UNSIGNED); }
"until"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(UNTIL); }
"using"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(USING); }
"void"                    { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(VOID); }
"virtual"                 { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(VIRTUAL); }
"volatile"                { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(VOLATILE); }
"wchar_t"                 { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(WCHAR_T); }
"while"                   { print_token("keyword", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(WHILE); }

{L}({L}|{D})*             { print_token("Identifier", yytext); yylval.node = new Node("IDENTIFIER",yytext,yylineno); return(IDENTIFIER); }

0[xX]{H}+{IS}?            { print_token("Literal", yytext); yylval.node = new Node("CONSTANT",yytext,yylineno); return(CONSTANT); }
0[oO][0-7]+{IS}?          { print_token("Literal", yytext); yylval.node = new Node("CONSTANT",yytext,yylineno); return(CONSTANT); }
0[bB][0-1]+{IS}?          { print_token("Literal", yytext); yylval.node = new Node("CONSTANT",yytext,yylineno); return(CONSTANT); }
{D}+{IS}?                 { print_token("Literal", yytext); yylval.node = new Node("CONSTANT",yytext,yylineno); return(CONSTANT); }
L?'(\\.|[^\\'])+'         { print_token("Literal", yytext); yylval.node = new Node("CHAR",yytext,yylineno); return(CHAR_LITERAL); }
{D}+{E}{FS}?              { print_token("Literal", yytext); yylval.node = new Node("DECIMAL",yytext,yylineno); return(DECIMAL); }
{D}*"."{D}+({E})?{FS}?    { print_token("Literal", yytext); yylval.node = new Node("DECIMAL",yytext,yylineno); return(DECIMAL); }
{D}+"."{D}*({E})?{FS}?    { print_token("Literal", yytext); yylval.node = new Node("DECIMAL",yytext,yylineno); return(DECIMAL); }
L?\"(\\.|[^\\"\n])*\"     { print_token("Literal", yytext); yylval.node = new Node("STRING",yytext,yylineno); return(STRING_LITERAL); }

"..."                     { print_token("ELLIPSIS", yytext); yylval.node = new Node("ELLIPIS",yytext,yylineno); return(ELLIPSIS); }
"::"                      { print_token("SCOPE_RESOLUTION", yytext); yylval.node = new Node("RESOLUTION",yytext,yylineno); return(SCOPE_RESOLUTION); }
"?"                       { print_token("TERNARY_OPERATOR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('?'); }
"+"                       { print_token("ADD_OPERATOR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('+'); }
"-"                       { print_token("SUB_OPERATOR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('-'); }
"*"                       { print_token("MUL_OPERATOR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('*'); }
"/"                       { print_token("DIV_OPERATOR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('/'); }
"%"                       { print_token("MOD_OPERATOR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('%'); }
"^"                       { print_token("BITWISE_XOR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('^'); }
"~"                       { print_token("BITWISE_NOT", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('~'); }
"&"                       { print_token("BITWISE_AND", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('&'); }
"|"                       { print_token("BITWISE_OR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('|'); }
"!"                       { print_token("LOGICAL_NOT", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('!'); }
"<<"                      { print_token("BITWISE_LEFT_SHIFT", yytext); yylval.node = new Node("LEFT_OP",yytext,yylineno); return(LEFT_OP); }
">>"                      { print_token("BITWISE_RIGHT_SHIFT", yytext); yylval.node = new Node("RIGHT_OP",yytext,yylineno); return(RIGHT_OP); }
"="                       { print_token("ASSIGNMENT_OPERATOR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('='); }
"+="                      { print_token("ADD_ASSIGN", yytext); yylval.node = new Node("ADD_ASSIGN",yytext,yylineno); return(ADD_ASSIGN); }
"-="                      { print_token("SUB_ASSIGN", yytext); yylval.node = new Node("SUB_ASSIGN",yytext,yylineno); return(SUB_ASSIGN); }
"*="                      { print_token("MUL_ASSIGN", yytext); yylval.node = new Node("MUL_ASSIGN",yytext,yylineno); return(MUL_ASSIGN); }
"/="                      { print_token("DIV_ASSIGN", yytext); yylval.node = new Node("DIV_ASSIGN",yytext,yylineno); return(DIV_ASSIGN); }
"%="                      { print_token("MOD_ASSIGN", yytext); yylval.node = new Node("MOD_ASSIGN",yytext,yylineno); return(MOD_ASSIGN); }
"^="                      { print_token("BITWISE_XOR_ASSIGN", yytext); yylval.node = new Node("XOR_ASSIGN",yytext,yylineno); return(XOR_ASSIGN); }
"&="                      { print_token("BITWISE_AND_ASSIGN", yytext); yylval.node = new Node("AND_ASSIGN",yytext,yylineno); return(AND_ASSIGN); }
"|="                      { print_token("BITWISE_OR_ASSIGN", yytext); yylval.node = new Node("OR_ASSIGN",yytext,yylineno); return(OR_ASSIGN); }
"<<="                     { print_token("BITWISE_LEFT_SHIFT_ASSIGN", yytext); yylval.node = new Node("LEFT_ASSIGN",yytext,yylineno); return(LEFT_ASSIGN); }
">>="                     { print_token("BITWISE_RIGHT_SHIFT_ASSIGN", yytext); yylval.node = new Node("RIGHT_ASSIGN",yytext,yylineno); return(RIGHT_ASSIGN); }
"<"                       { print_token("LESS_THAN", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('<'); }
">"                       { print_token("GREATER_THAN", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('>'); }
"=="                      { print_token("EQUALITY_OPERATOR", yytext); yylval.node = new Node("EQ_OP",yytext,yylineno); return(EQ_OP); }
"!="                      { print_token("INEQUALITY_OPERATOR", yytext); yylval.node = new Node("NE_OP",yytext,yylineno); return(NE_OP); }
"<="                      { print_token("LESS_THAN_OR_EQUAL", yytext); yylval.node = new Node("LE_OP",yytext,yylineno); return(LE_OP); }
">="                      { print_token("GREATER_THAN_OR_EQUAL", yytext); yylval.node = new Node("GE_OP",yytext,yylineno); return(GE_OP); }
"&&"                      { print_token("LOGICAL_AND", yytext); yylval.node = new Node("AND_OP",yytext,yylineno); return(AND_OP); }
"||"                      { print_token("LOGICAL_OR", yytext); yylval.node = new Node("OR_OP",yytext,yylineno); return(OR_OP); }
"++"                      { print_token("INCREMENT_OPERATOR", yytext); yylval.node = new Node("INC_OP",yytext,yylineno); return(INC_OP); }
"--"                      { print_token("DECREMENT_OPERATOR", yytext); yylval.node = new Node("DEC_OP",yytext,yylineno); return(DEC_OP); }
"->"                      { print_token("POINTER_ACCESS", yytext); yylval.node = new Node("PTR_OP",yytext,yylineno); return(PTR_OP); }
"->*"                     { print_token("POINTER_MEMBER_ACCESS", yytext); yylval.node = new Node("POINTER_MEMBER_ACCESS",yytext,yylineno); return(POINTER_MEMBER_ACCESS); }
"."                       { print_token("DOT_OPERATOR", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('.'); }
".*"                      { print_token("MEMBER_POINTER_ACCESS", yytext); yylval.node = new Node("MEMBER_POINTER_ACCESS",yytext,yylineno); return(MEMBER_POINTER_ACCESS); }

("{"|"<%")                { print_token("LEFT_BRACE", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('{'); }
("}"|"%>")                { print_token("RIGHT_BRACE", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('}'); }
("["|"<:")                { print_token("LEFT_BRACKET", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('['); }
("]"|":>")                { print_token("RIGHT_BRACKET", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(']'); }
"("                       { print_token("LEFT_PARENTHESIS", yytext); yylval.node = new Node(yytext,yytext,yylineno); return('('); }
")"                       { print_token("RIGHT_PARENTHESIS", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(')'); }                                       
";"                       { print_token("SEMICOLON", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(';'); }
","                       { print_token("COMMA", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(','); }
":"                       { print_token("COLON", yytext); yylval.node = new Node(yytext,yytext,yylineno); return(':'); }


"/*"([^*]|\*+[^*/])*\*+"/"    {}
"//".*                        {}
  
.                          { }

%%

int yywrap(){
    return 1;
}