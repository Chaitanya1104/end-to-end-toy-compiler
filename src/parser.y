%code requires {
    #include "ast.h"  // Make sure Node* is known before %union
	#include "symtab.h"
	//#include "type.h"
}

%{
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

void printAllErrors() {
        if (errorfile) {
            rewind(errorfile);
            printf("\nError Report: \n");
			printf("------------------------------------------------------\n");
			//printf("hi\n");
            char buffer[256];
            while (fgets(buffer, sizeof(buffer), errorfile)) {
                printf("%s", buffer);
            }
            fclose(errorfile); // close and delete temp file

        }
}

// // Symbol table entry
// struct Symbol {
//     string type;
// };

// // Symbol table
// vector<pair<string, string>> symbolTable;

// // Function to insert a symbol into the symbol table
// void insertSymbol(const string &name, const string &type) {
// 	// for(auto &name : identifiers){
//     	symbolTable.push_back(make_pair(name, type));
// 	// }
// 	// identifiers.clear();
// }

// void insertFuncSymbol(const string &name, const string &type) {
// 	if(!type.empty())symbolTable.push_back(make_pair(name,"function/procedure with return type " +type));
// }

// void insertEnumSymbol(const string &name) {
// 	symbolTable.push_back(make_pair(name,"enum"));
// }

// string currentType;
// string ptr = "";
// vector<char*> identifiers;

SymbolTable* currentScope = new SymbolTable(nullptr);
%}

%define parse.error verbose

%union {
	Node* node; 
}
%token <node> ALIGNAS ALIGNOF ASM AUTO BOOL BREAK CASE CHAR CHAR16_T CHAR32_T CLASS CONST CONST_CAST CONSTEXPR CONTINUE DECLTYPE DEFAULT DELETE
%token <node> DO DOUBLE DYNAMIC_CAST ELSE ENUM EXPLICIT EXPORT EXTERN FALSE FLOAT FOR FRIEND GOTO IF INLINE INT LONG MUTABLE NAMESPACE NEW NOEXCEPT NULLPTR OPERATOR
%token <node> PRIVATE PROTECTED PUBLIC REGISTER REINTERPRET_CAST RETURN SHORT SIGNED SIZEOF STATIC STATIC_ASSERT STATIC_CAST STRUCT SWITCH TEMPLATE
%token <node> THIS THREAD_LOCAL TRUE TYPEDEF TYPEID TYPE_NAME UNION UNSIGNED USING VOID VIRTUAL VOLATILE WCHAR_T WHILE UNTIL

%token <node> CONSTANT CHAR_LITERAL STRING_LITERAL DECIMAL 

%token <node> ELLIPSIS SCOPE_RESOLUTION LEFT_OP RIGHT_OP ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN
%token <node> XOR_ASSIGN AND_ASSIGN OR_ASSIGN LEFT_ASSIGN RIGHT_ASSIGN EQ_OP NE_OP LE_OP GE_OP AND_OP OR_OP
%token <node> INC_OP DEC_OP PTR_OP
%token <node> POINTER_MEMBER_ACCESS MEMBER_POINTER_ACCESS 

%token <node> '<' '>' '=' '+' '-' '*' '/' '%' '^' '~' '&' '|' '!' '?' '.' ',' ';' ':' '(' ')' '{' '}' '[' ']'

%token <node> IDENTIFIER


%left ','
%right '=' ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN LEFT_ASSIGN RIGHT_ASSIGN AND_ASSIGN XOR_ASSIGN OR_ASSIGN
%right '?' ':'
%left OR_OP
%left AND_OP
%left '|'
%left '^'
%left '&'
%left EQ_OP NE_OP
%left '<' '>' LE_OP GE_OP
%left LEFT_OP RIGHT_OP
%left '+' '-'
%left '*' '/' '%'
%right INC_OP DEC_OP '!' '~'
%left PTR_OP '.' // Member access (-> and .)
%left '(' ')' '[' ']' // Function calls, array subscripts
%left SCOPE_RESOLUTION // ::
%left MEMBER_POINTER_ACCESS POINTER_MEMBER_ACCESS // -> and .

%nonassoc THEN
%nonassoc ELSE

%type <node> type_specifier  
%type <node> declarator
%type <node> struct_or_union_specifier
%type <node> direct_declarator
%type <node> struct_or_union
%type <node> enum_specifier
%type <node> pointer
%type <node> declaration
%type <node> declaration_specifiers
%type <node> init_declarator_list
%type <node> storage_class_specifier
%type <node> type_qualifier
%type <node> init_declarator
%type <node> initializer
%type <node> assignment_expression
%type <node> conditional_expression
%type <node> expression
%type <node> constant_expression
%type <node> primary_expression
%type <node> postfix_expression
%type <node> argument_expression_list
%type <node> unary_expression
%type <node> unary_operator
%type <node> cast_expression
%type <node> multiplicative_expression
%type <node> additive_expression
%type <node> shift_expression
%type <node> relational_expression
%type <node> equality_expression
%type <node> and_expression
%type <node> exclusive_or_expression
%type <node> inclusive_or_expression
%type <node> logical_and_expression
%type <node> logical_or_expression
%type <node> declaration_list
%type <node> statement
%type <node> labeled_statement
%type <node> compound_statement
%type <node> block_item_list
%type <node> block_item
%type <node> expression_statement
%type <node> selection_statement
%type <node> iteration_statement
%type <node> jump_statement
%type <node> translation_unit
%type <node> external_declaration
%type <node> function_definition
%type <node> parameter_type_list
%type <node> parameter_list
%type <node> parameter_declaration
%type <node> identifier_list
%type <node> type_name
%type <node> abstract_declarator
%type <node> direct_abstract_declarator
%type <node> struct_declaration_list
%type <node> struct_declaration
%type <node> specifier_qualifier_list
%type <node> struct_declarator_list
%type <node> struct_declarator
%type <node> enumerator_list
%type <node> enumerator
%type <node> type_qualifier_list
%type <node> initializer_list
%type <node> assignment_operator

%start translation_unit
%%

primary_expression
	: IDENTIFIER      { $$ = new Node("primary_expression",$1->value,0);$$->addChild($1);}
	| CONSTANT        { $$ = new Node("primary_expression",$1->value,0);$$->addChild($1);}
	| DECIMAL         { $$ = new Node("primary_expression",$1->value,0);$$->addChild($1);}
	| CHAR_LITERAL    { $$ = new Node("primary_expression",$1->value,0);$$->addChild($1);}
	| STRING_LITERAL  { $$ = new Node("primary_expression","",0);$$->addChild($1);}
	| '(' expression ')'	{$$ = new Node("primary_expression",$2->value,0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

postfix_expression
	: primary_expression {$$ = $1;}
	| postfix_expression '[' expression ']' {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);}
	| postfix_expression '(' ')'   {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| postfix_expression '(' argument_expression_list ')' {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);	}
	| postfix_expression '.' IDENTIFIER   {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| postfix_expression PTR_OP IDENTIFIER {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| postfix_expression INC_OP			   {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);}
	| postfix_expression DEC_OP			   {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);}
	;

argument_expression_list
	: assignment_expression								 {$$ = $1;}
	| argument_expression_list ',' assignment_expression  {$$ = new Node("argument_expression_list","",0);$$->addChild($1);$1->addChild($2);$1->addChild($3);$$ = $1;}
	;

unary_expression
	: postfix_expression {$$=$1;}
	| INC_OP unary_expression {$$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($2);}
	| DEC_OP unary_expression {$$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($2);}
	| unary_operator cast_expression {$$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($2);}
	| SIZEOF unary_expression {$$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($2);}
	| SIZEOF '(' type_name ')' {$$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);}
	;

unary_operator
	: '&'   { $$ = new Node("unary_operator",$1->value,0);$$->addChild($1);}
	| '*'	{ $$ = new Node("unary_operator",$1->value,0);$$->addChild($1);}
	| '+'	{ $$ = new Node("unary_operator",$1->value,0);$$->addChild($1);}
	| '-'	{ $$ = new Node("unary_operator",$1->value,0);$$->addChild($1);}
	| '~'	{ $$ = new Node("unary_operator",$1->value,0);$$->addChild($1);}
	| '!'	{ $$ = new Node("unary_operator",$1->value,0);$$->addChild($1);}
	;

cast_expression
	: unary_expression {$$ = $1;}
	| '(' type_name ')' cast_expression {$$ = new Node("cast_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);}
	;

multiplicative_expression
	: cast_expression {$$ = $1;}
	| multiplicative_expression '*' cast_expression  { $$=new Node("multiplicative_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| multiplicative_expression '/' cast_expression  { $$=new Node("multiplicative_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| multiplicative_expression '%' cast_expression  { $$=new Node("multiplicative_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

additive_expression
	: multiplicative_expression {$$ = $1; }
	| additive_expression '+' multiplicative_expression {$$=new Node("additive_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| additive_expression '-' multiplicative_expression {$$=new Node("additive_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

shift_expression
	: additive_expression {$$=$1;}
	| shift_expression LEFT_OP additive_expression {$$ = new Node("shift_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| shift_expression RIGHT_OP additive_expression {$$ = new Node("shift_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

relational_expression
	: shift_expression { $$ = $1;}
	| relational_expression '<' shift_expression {$$ = new Node("relational_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| relational_expression '>' shift_expression {$$ = new Node("relational_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| relational_expression LE_OP shift_expression {$$ = new Node("relational_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| relational_expression GE_OP shift_expression {$$ = new Node("relational_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

equality_expression
	: relational_expression { $$=$1; }
	| equality_expression EQ_OP relational_expression {$$ = new Node("equality_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| equality_expression NE_OP relational_expression {$$ = new Node("equality_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

and_expression
	: equality_expression { $$=$1;}
	| and_expression '&' equality_expression {$$ = new Node("and_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

exclusive_or_expression
	: and_expression { $$=$1; }
	| exclusive_or_expression '^' and_expression {$$ = new Node("exclusive_or_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

inclusive_or_expression
	: exclusive_or_expression { $$=$1; }
	| inclusive_or_expression '|' exclusive_or_expression {$$ = new Node("inclusive_or_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

logical_and_expression
	: inclusive_or_expression { $$=$1; }
	| logical_and_expression AND_OP inclusive_or_expression {$$ = new Node("logical_and_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

logical_or_expression
	: logical_and_expression { $$=$1; }
	| logical_or_expression OR_OP logical_and_expression {$$ = new Node("logical_or_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

conditional_expression
	: logical_or_expression { $$=$1; }
	| logical_or_expression '?' expression ':' conditional_expression {$$ = new Node("conditional_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);$$->addChild($5);}
	;

assignment_expression
	: conditional_expression { $$ = $1; }
	| unary_expression assignment_operator assignment_expression{ $$ = new Node("assignment_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

assignment_operator
	: '='           {$$ = new Node("assignment_operator","=",0);$$->addChild($1);}
	| MUL_ASSIGN    {$$ = new Node("assignment_operator","*=",0);$$->addChild($1);}	
	| DIV_ASSIGN    {$$ = new Node("assignment_operator","/=",0);$$->addChild($1);}
	| MOD_ASSIGN    {$$ = new Node("assignment_operator","%%=",0);$$->addChild($1);}
	| ADD_ASSIGN    {$$ = new Node("assignment_operator","+=",0);$$->addChild($1);}
	| SUB_ASSIGN    {$$ = new Node("assignment_operator","-=",0);$$->addChild($1);}
	| LEFT_ASSIGN   {$$ = new Node("assignment_operator","<<=",0);$$->addChild($1);}
	| RIGHT_ASSIGN  {$$ = new Node("assignment_operator",">>=",0);$$->addChild($1);}
	| AND_ASSIGN    {$$ = new Node("assignment_operator","&=",0);$$->addChild($1);}
	| XOR_ASSIGN    {$$ = new Node("assignment_operator","^=",0);$$->addChild($1);}
	| OR_ASSIGN     {$$ = new Node("assignment_operator","|=",0);$$->addChild($1);}
	;

expression
	: assignment_expression { $$=$1; }
	| expression ',' assignment_expression { $$ = new Node("expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

constant_expression
	: conditional_expression { $$ = $1; }
	;

declaration
	: declaration_specifiers ';'  { $$ = new Node("declaration","",0);$$->addChild($1);$$->addChild($2);}
	| declaration_specifiers init_declarator_list ';' { $$ = new Node("declaration","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

declaration_specifiers
	: storage_class_specifier declaration_specifiers { $$ = new Node("declaration_specifiers","",0);$$->addChild($1);$$->addChild($2);}
	| storage_class_specifier { $$ = new Node("declaration_specifiers","",0);$$->addChild($1);}
	| type_specifier {/*$$ = $1;*/$$ = new Node("declaration_specifiers","",0);$$->addChild($1);}
	| type_specifier declaration_specifiers { $$ = new Node("declaration_specifiers","",0);$$->addChild($1);$$->addChild($2);}
	| type_qualifier { $$ = new Node("declaration_specifiers","",0);$$->addChild($1);}
	| type_qualifier declaration_specifiers { $$ = new Node("declaration_specifiers","",0);$$->addChild($1);$$->addChild($2);}
	;

init_declarator_list
	: init_declarator { $$ = new Node("init_declarator_list","",0);$$->addChild($1);}
	| init_declarator_list ',' init_declarator {$1->addChild($2);$1->addChild($3);$$ = $1;}
	;

init_declarator
	: declarator {/*insertSymbol($1,currentType);*/ $$ = new Node("init_declarator","",0);$$->addChild($1);currentScope->insertSymbol($1->);}
	| declarator '=' initializer {/*insertSymbol($1,currentType);*/ $$ = new Node("init_declarator","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

storage_class_specifier
	: TYPEDEF { $$ = new Node("storage_class_specifier","typedef",0);$$->addChild($1);}
	| EXTERN  { $$ = new Node("storage_class_specifier","extern",0);$$->addChild($1);}
	| STATIC { /*$$=strdup($1);*/ $$ = new Node("storage_class_specifier","static",0);$$->addChild($1);}
	| AUTO   { $$ = new Node("storage_class_specifier","auto",0);$$->addChild($1);}
	| REGISTER { $$ = new Node("storage_class_specifier","register",0);$$->addChild($1);}
	;

type_specifier
    : VOID                  { /*$$ = strdup("void");currentType = "void"; */ $$ = new Node("type_specifier","void",0);$$->addChild($1);$1->dataType = new Type(TypeKind::Primitive,"int",4);}
    | CHAR                  { /*$$ = strdup("char");currentType = "char"; */ $$ = new Node("type_specifier","char",0);$$->addChild($1);$1->dataType = new Type(TypeKind::Primitive,"char",1);}
	| SHORT                 { /*$$ = strdup("short");currentType = "short"; */ $$ = new Node("type_specifier","short",0);$$->addChild($1);$1->dataType = new Type(TypeKind::Primitive,"short",2);}
    | INT                   { /*$$ = strdup("int");currentType = "int"; */ $$ = new Node("type_specifier","int",0);$$->addChild($1);$1->dataType = new Type(TypeKind::Primitive,"int",4);}
    | LONG                  { /*$$ = strdup("long");currentType = "long"; */ $$ = new Node("type_specifier","long",0);$$->addChild($1);$1->dataType = new Type(TypeKind::Primitive,"long",8);}	
    | FLOAT                 { /*$$ = strdup("float");currentType = "float"; */ $$ = new Node("type_specifier","float",0);$$->addChild($1);$1->dataType = new Type(TypeKind::Primitive,"float",4);}
    | DOUBLE                { /*$$ = strdup("double");currentType = "double"; */ $$ = new Node("type_specifier","double",0);$$->addChild($1);$1->dataType = new Type(TypeKind::Primitive,"double",8);}
    | SIGNED                { /*$$ = strdup("signed");currentType = "signed"; */ $$ = new Node("type_specifier","signed",0);$$->addChild($1);}
    | UNSIGNED              { /*$$ = strdup("unsigned");currentType = "unsigned"; */ $$ = new Node("type_specifier","unsigned",0);$$->addChild($1);}
	| BOOL					{ /*$$ = strdup("bool");currentType = "bool"; */ $$ = new Node("type_specifier","bool",0);$$->addChild($1);}	
    | struct_or_union_specifier  {/*$$ = strdup($1);currentType = $1;*/ $$ = new Node("type_specifier","struct_or_union_specifier",0);$$->addChild($1);} 
    | enum_specifier  {/*$$ = strdup($1);currentType = $1;*/ $$ = new Node("type_specifier","enum_specifier",0);$$->addChild($1);}                 
    ;

struct_or_union_specifier
    : struct_or_union IDENTIFIER '{' struct_declaration_list '}' ';'{
		/*insertSymbol($2,$1); asprintf(&$$,"%s %s { %s }",$1,$2,$4);*/ 
		currentScope = currentScope->enterScope();
		$$ = new Node("struct_or_union_specifier","",0);
		$$->addChild($1);
		$$->addChild($2);
		$$->addChild($3);
		$$->addChild($4);$$->addChild($5);$$->addChild($6);
		currentScope = currentScope->exitScope();
		}
    | struct_or_union '{' struct_declaration_list '}' ';' {
		/*asprintf(&$$,"%s { %s }",$1,$3);*/
		currentScope = currentScope->enterScope(); 
		$$ = new Node("struct_or_union_specifier","",0);
		$$->addChild($1);
		$$->addChild($2);
		$$->addChild($3);
		$$->addChild($4);
		currentScope = currentScope->exitScope();
		}         
    | struct_or_union IDENTIFIER                 		{
		/*asprintf(&$$,"%s %s",$1,$2);*/ 
		$$ = new Node("struct_or_union_specifier","",0);
		$$->addChild($1);
		$$->addChild($2);
		}              
    ;

struct_or_union
	: STRUCT { /*$$ = strdup($1);*/ $$ = new Node("struct_or_union","struct",0);$$->addChild($1);}
	| UNION  { /*$$ = strdup($1);*/ $$ = new Node("struct_or_union","union",0);$$->addChild($1);}
	;

struct_declaration_list
	: struct_declaration {/*asprintf(&$$,"%s",$1);*/ $$ = new Node("struct_declaration_list","",0);$$->addChild($1);}
	| struct_declaration_list struct_declaration {/*asprintf(&$$,"%s %s",$1,$2);*/ $$ = new Node("struct_declaration_list","",0);$$->addChild($1);$$->addChild($2);}
	;

struct_declaration
	: specifier_qualifier_list struct_declarator_list ';' {/*asprintf(&$$,"%s %s;",$1,$2);*/ $$ = new Node("struct_declaration","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

specifier_qualifier_list
	: type_specifier specifier_qualifier_list {/*asprintf(&$$,"%s %s",$1,$2);*/ $$ = new Node("specifier_qualifier_list","",0);$$->addChild($1);$$->addChild($2);}
	| type_specifier						  { /*$$ = strdup($1);*/ $$ = new Node("specifier_qualifier_list","",0);$$->addChild($1);}
	| type_qualifier specifier_qualifier_list {/*asprintf(&$$,"%s %s",$1,$2);*/ $$ = new Node("specifier_qualifier_list","",0);$$->addChild($1);$$->addChild($2);}
	| type_qualifier						  { /*$$ = strdup($1);*/ $$ = new Node("specifier_qualifier_list","",0);$$->addChild($1);}
	;

struct_declarator_list
	: struct_declarator								 { /*$$ = strdup($1);*/ $$ = new Node("struct_declarator_list","",0);$$->addChild($1);}
	| struct_declarator_list ',' struct_declarator   { /*asprintf(&$$,"%s , %s",$1,$3);*/ $1->addChild($2);$1->addChild($3);$$ = $1;}
	;

struct_declarator
	: declarator { /*$$ = strdup($1);insertSymbol($1,currentType);*/ $$ = new Node("struct_declarator","",0);$$->addChild($1);}
	| ':' constant_expression {/*asprintf(&$$,": %s",$2);*/ $$ = new Node("struct_declarator","",0);$$->addChild($1);$$->addChild($2);}
	| declarator ':' constant_expression {/*asprintf(&$$,"%s : %s",$1,$3);*/ $$ = new Node("struct_declarator","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

enum_specifier
    : ENUM '{' enumerator_list '}' { 
        //asprintf(&$$, "enum { %s }", $3); 
        $$ = new Node("enum_specifier","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);}
    | ENUM IDENTIFIER '{' enumerator_list '}' { 
        //insertEnumSymbol($2); 
        //asprintf(&$$, "enum %s { %s }", $2, $4);
		$$ = new Node("enum_specifier","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);$$->addChild($5);
    }
    | ENUM IDENTIFIER { 
        //insertEnumSymbol($2); 
        //asprintf(&$$, "enum %s", $2);
		$$ = new Node("enum_specifier","",0);$$->addChild($1);$$->addChild($2);
    }
    ;

enumerator_list
    : enumerator { //asprintf(&$$, "%s", $1); 
			$$ = new Node("enumerator_list","",0);$$->addChild($1);
	}
    | enumerator_list ',' enumerator { 
        //asprintf(&$$, "%s, %s", $1, $3); 
		$1->addChild($2);$1->addChild($3);$$ = $1;
    }
    ;

enumerator
    : IDENTIFIER { 
        //insertSymbol($1, strdup("enum_constant")); 
        //asprintf(&$$, "%s", $1);
		$$ = new Node("enumerator","",0);$$->addChild($1);
    }
    | IDENTIFIER '=' constant_expression { 
        //insertSymbol($1, strdup("enum_constant"));
        //asprintf(&$$, "%s = %s", $1, $3);
		$$ = new Node("enumerator","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
    }
    ;


type_qualifier
	: CONST   { $$ = new Node("type qualifier","const",0);$$->addChild($1);}
	| VOLATILE { $$ = new Node("type qualifier","volatile",0);$$->addChild($1);}
	;

declarator
	: pointer direct_declarator{ /*$$ = strdup($2);currentType= currentType+ptr;*/
		$$=new Node("declarator","",0);$$->addChild($1);$$->addChild($1);
	}
	| direct_declarator {
		/*$$ = strdup($1);*/
		$$=new Node("declarator","",0);$$->addChild($1);
	}
	;

direct_declarator
	: IDENTIFIER        {
		/*$$ = strdup($1);*/
		$$=new Node("direct declarator","",0);$$->addChild($1);
    }
	| '(' declarator ')' {/*$$ = strdup($2);*/ $$=new Node("direct declarator","",0);$$->addChild($1);$1->addChild($2);$1->addChild($3);}
	| direct_declarator '[' constant_expression ']' {/*currentType = currentType + " array";asprintf(&$$,"%s",$1);*/
		$1->addChild($2);$1->addChild($3);$1->addChild($4);
	}
	| direct_declarator '[' ']' {/*asprintf(&$$,"%s []",$1);*/
		$1->addChild($2);$1->addChild($3);
	}
	| direct_declarator '(' parameter_type_list ')' {/*asprintf(&$$,"%s ",$1);*/
		$1->addChild($2);$1->addChild($3);$1->addChild($4);
	}
	| direct_declarator '(' identifier_list ')'     {/*asprintf(&$$,"%s",$1);*/
		$1->addChild($2);$1->addChild($3);$1->addChild($4);
	}
	| direct_declarator '(' ')'						  {/*asprintf(&$$,"%s",$1);*/
		$1->addChild($2);$1->addChild($3);
	}
	;


pointer
	: '*' {/*ptr += "*";*/  $$=new Node("pointer","",0);$$->addChild($1);}
	| '*' type_qualifier_list		{$$=new Node("pointer","",0);$$->addChild($1);$$->addChild($2);}
	| '*' pointer					{$$=new Node("pointer","",0);$$->addChild($1);$$->addChild($2);}
	| '*' type_qualifier_list pointer	{$$=new Node("pointer","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

type_qualifier_list
	: type_qualifier	{$$=new Node("type qualifier list","",0);$$->addChild($1);}
	| type_qualifier_list type_qualifier	{$1->addChild($2);$$=$1;}
	;


parameter_type_list
	: parameter_list	{$$=new Node("Parameter type list","",0);$$->addChild($1);}
	| parameter_list ',' ELLIPSIS	{$1->addChild($2);$1->addChild($3);$$=$1;}
	;

parameter_list
	: parameter_declaration		{$$=new Node("Parameter list","",0);$$->addChild($1);}
	| parameter_list ',' parameter_declaration		{$1->addChild($2);$1->addChild($3);$$=$1;}
	;

parameter_declaration
	: declaration_specifiers declarator {/*insertSymbol($2,$1);*/ $$=new Node("parameter declaration","",0);$$->addChild($1);$$->addChild($2);}
	| declaration_specifiers abstract_declarator			{$$=new Node("parameter declaration","",0);$$->addChild($1);$$->addChild($2);}
	| declaration_specifiers					{$$=new Node("parameter declaration","",0);$$->addChild($1);}
	;

identifier_list
	: IDENTIFIER 						{$$=new Node("identifier list","",0);$$->addChild($1);}
	| identifier_list ',' IDENTIFIER	{$1->addChild($2);$1->addChild($3);$$=$1;}
	;

type_name
	: specifier_qualifier_list						{$$=new Node("type name","",0);$$->addChild($1);}
	| specifier_qualifier_list abstract_declarator	{$$=new Node("type name","",0);$$->addChild($1);$$->addChild($2);}
	;

abstract_declarator
	: pointer					{$$=new Node("abstract declarator","",0);$$->addChild($1);}
	| direct_abstract_declarator				{$$=new Node("abstract declarator","",0);$$->addChild($1);}
	| pointer direct_abstract_declarator		{$$=new Node("abstract declarator","",0);$$->addChild($1);$$->addChild($2);}
	;

direct_abstract_declarator
	: '(' abstract_declarator ')'  		{$$=new Node("direct_abstract_declarator","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3); } 
	| '[' ']'		{$$=new Node("direct_abstract_declarator","",0);$$->addChild($1);$$->addChild($2); }
	| '[' constant_expression ']'		{$$=new Node("direct_abstract_declarator","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3); }
	| direct_abstract_declarator '[' ']'	{$1->addChild($2);$1->addChild($3);$$=$1;}
	| direct_abstract_declarator '[' constant_expression ']'	{$1->addChild($2);$1->addChild($3);$1->addChild($4);$$=$1;}
	| '(' ')'				{$$=new Node("direct_abstract_declarator","",0);$$->addChild($1);$$->addChild($2); }
	| '(' parameter_type_list ')'	{$$=new Node("direct_abstract_declarator","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| direct_abstract_declarator '(' ')'		{$1->addChild($2);$1->addChild($3);$$=$1;}
	| direct_abstract_declarator '(' parameter_type_list ')'		{$1->addChild($2);$1->addChild($3);$1->addChild($4);$$=$1;}
	;

initializer
	: assignment_expression { /*$$ = strdup($1);*/ $$=new Node("initializer","",0);$$->addChild($1); }
	| '{' initializer_list '}'			{$$=new Node("initializer","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3); }
	| '{' initializer_list ',' '}'   	{$$=new Node("initializer","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4); }
	;

initializer_list
	: initializer						{$$=new Node("initializer list","",0);$$->addChild($1);}
	| initializer_list ',' initializer	{$1->addChild($2);$1->addChild($3);$$=$1;}
	;

statement
	: labeled_statement		{$$=new Node("statement","",0);$$->addChild($1);}
	| compound_statement	{$$=new Node("statement","",0);$$->addChild($1);}
	| expression_statement  {$$=new Node("statement","",0);$$->addChild($1);}
	| selection_statement	{$$=new Node("statement","",0);$$->addChild($1);}
	| iteration_statement	{$$=new Node("statement","",0);$$->addChild($1);}
	| jump_statement		{$$=new Node("statement","",0);$$->addChild($1);}
	;

labeled_statement
	: IDENTIFIER ':' statement		{$$=new Node("labeled statement","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	| CASE constant_expression ':' block_item {$$=new Node("labeled statement","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);}
	| DEFAULT ':' statement 		{$$=new Node("labeled statement","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
	;

compound_statement
	: '{' '}'					{
		currentScope = currentScope->enterScope();
		$$=new Node("labeled statement","",0);
		$$->addChild($1);
		$$->addChild($2);
		currentScope = currentScope->exitScope();
		}		
	| '{' block_item_list '}'   	{
		currentScope = currentScope->enterScope();
		$$=new Node("labeled statement","",0);
		$$->addChild($1);
		$$->addChild($2);
		$$->addChild($3);
		currentScope = currentScope->exitScope();
		}
	;

block_item_list
	: block_item						{$$=new Node("labeled statement","",0);$$->addChild($1);}
	| block_item_list block_item		{$1->addChild($2);$$=$1;}
	;

block_item
	: declaration						{$$=new Node("declaration","",0);$$->addChild($1);}
	| statement						{$$=new Node("statement","",0);$$->addChild($1);}
	| error  { yyerrok; }
	;

expression_statement
	: ';'				{$$=new Node("expression statement","",0);$$->addChild($1);}
	| expression ';'    {$$=new Node("expression statement","",0);$$->addChild($1);$$->addChild($2);}
	;

selection_statement:
      IF '(' expression ')' statement %prec THEN    {$$ = new Node("selection_statement","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);$$->addChild($5);}
    | IF '(' expression ')' statement ELSE statement {$$ = new Node("selection_statement","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);$$->addChild($5);$$->addChild($6);$$->addChild($7);}
	| SWITCH '(' expression ')' statement			{$$ = new Node("selection_statement","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);$$->addChild($4);$$->addChild($5);}
    ;

iteration_statement
	: WHILE '(' expression ')' statement											{$$=new Node("jump_statement","",0); $$->addChild($1); $$->addChild($2); $$->addChild($3);$$->addChild($4);$$->addChild($5);}
	| DO statement WHILE '(' expression ')' ';'										{$$=new Node("jump_statement","",0); $$->addChild($1); $$->addChild($2); $$->addChild($3);$$->addChild($4);$$->addChild($5);$$->addChild($6);$$->addChild($7);}
	| FOR '(' expression_statement expression_statement ')' statement				{$$=new Node("jump_statement","",0); $$->addChild($1); $$->addChild($2); $$->addChild($3);$$->addChild($4);$$->addChild($5);$$->addChild($6);}
	| FOR '(' expression_statement expression_statement expression ')' statement	{$$=new Node("jump_statement","",0); $$->addChild($1); $$->addChild($2); $$->addChild($3);$$->addChild($4);$$->addChild($5);$$->addChild($6);$$->addChild($7);}
	| FOR '(' declaration expression_statement ')' statement						{$$=new Node("jump_statement","",0); $$->addChild($1); $$->addChild($2); $$->addChild($3);$$->addChild($4);$$->addChild($5);$$->addChild($6);}
	| FOR '(' declaration expression_statement expression ')' statement				{$$=new Node("jump_statement","",0); $$->addChild($1); $$->addChild($2); $$->addChild($3);$$->addChild($4);$$->addChild($5);$$->addChild($6);$$->addChild($7);}
	| UNTIL '(' expression ')' statement 											{$$=new Node("jump_statement","",0); $$->addChild($1); $$->addChild($2); $$->addChild($3);$$->addChild($4);$$->addChild($5);}
	;

jump_statement
	: GOTO IDENTIFIER ';' {$$=new Node("jump_statement","",0); $$->addChild($1); $$->addChild($2); $$->addChild($3);}
	| CONTINUE ';' {$$=new Node("jump_statement","",0); $$->addChild($1);$$->addChild($2);}
	| BREAK ';'    {$$=new Node("jump_statement","",0); $$->addChild($1);$$->addChild($2);}
	| RETURN ';'   {$$=new Node("jump_statement","",0); $$->addChild($1);$$->addChild($2);}
	| RETURN expression ';' {$$=new Node("jump_statement","",0); $$->addChild($1); $$->addChild($2);$$->addChild($3);}
	;

translation_unit
	: external_declaration {root = new Node("translation_unit","",0);root->addChild($1);}
	| translation_unit external_declaration {$1->addChild($2);root = $1;}
	;

external_declaration
	: function_definition	{$$=new Node("external_declaration","",0);$$->addChild($1);}
	| declaration	{$$=new Node("external_declaration","",0);$$->addChild($1);}
	| error  { yyerrok; }
	;

function_definition
	: declaration_specifiers declarator declaration_list compound_statement {
		//insertFuncSymbol($2,$1); 
		$$=new Node("function_definition","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
	}
	| declaration_specifiers declarator compound_statement{
//		insertFuncSymbol($2,$1); 
		$$=new Node("function_definition","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
	}
	;

declaration_list
	: declaration		{$$=new Node("declaration","",0);$$->addChild($1);}
	| declaration_list declaration	{$1->addChild($2);$$=$1;}
	;

%%

void yyerror(const char *s) {
	fprintf(errorfile, "At line_no:%d %s\n",yylineno, s);
	yyclearin;
}

int main() {
	errorfile = tmpfile();
	if (!errorfile) {
	    perror("Could not open error_log.txt");
	    exit(EXIT_FAILURE);
	}
    printf("------------------------------------------------------\n");
    printf("%-25s %-25s\n" , "Lexeme","Token");
    printf("------------------------------------------------------\n");
    yyparse();
    printf("------------------------------------------------------\n");
	printf("\n\n\n");
	printf("Parser output: \n");
	printf("------------------------------------------------------\n");
	printf("%-25s %-25s\n" , "Lexeme","Token_type");
	printf("------------------------------------------------------\n");
	// for(const auto& entry : symbolTable){
	// 	printf("%-25s %-25s\n", entry.first.c_str(), entry.second.c_str());
	// }
	printf("------------------------------------------------------\n");
	printAllErrors();
	//analyze(root);
	//generateIR(root);
	if (root) {
		//printf("Generating AST...\n");
        generateGraph(root, "../ast.dot");
    }

	// delete root;
    return 0;
}