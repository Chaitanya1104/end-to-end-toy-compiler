%{
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <vector>
#include <string>
using namespace std;

extern int yylex();
extern int yyparse();
extern int lineno;
void yyerror(const char *s);

FILE* errorfile;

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

// Symbol table entry
struct Symbol {
    string type;
};

// Symbol table
vector<pair<string, string>> symbolTable;

// Function to insert a symbol into the symbol table
void insertSymbol(const string &name, const string &type) {
	// for(auto &name : identifiers){
    	symbolTable.push_back(make_pair(name, type));
	// }
	// identifiers.clear();
}

void insertFuncSymbol(const string &name, const string &type) {
	if(!type.empty())symbolTable.push_back(make_pair(name,"function/procedure with return type " +type));
}

void insertEnumSymbol(const string &name) {
	symbolTable.push_back(make_pair(name,"enum"));
}

string currentstoragetype=""; //for typedef
string currentType;
string ptr = "";
string refSymbol = ""; //for Reference
vector<char*> identifiers;
%}

//%define parse.error verbose

%union {
	int intval;
	char* strval; 
}
%token <strval> ALIGNAS ALIGNOF ASM AUTO BOOL BREAK CASE CHAR CHAR16_T CHAR32_T CLASS CONST CONST_CAST CONSTEXPR CONTINUE DECLTYPE DEFAULT DELETE
%token <strval> DO DOUBLE DYNAMIC_CAST ELSE ENUM EXPLICIT EXPORT EXTERN FALSE FLOAT FOR FRIEND GOTO IF INLINE INT LONG MUTABLE NAMESPACE NEW NOEXCEPT NULLPTR OPERATOR
%token <strval> PRIVATE PROTECTED PUBLIC REGISTER REINTERPRET_CAST RETURN SHORT SIGNED SIZEOF STATIC STATIC_ASSERT STATIC_CAST STRUCT SWITCH TEMPLATE
%token <strval> THIS THREAD_LOCAL TRUE TYPEDEF TYPEID TYPE_NAME UNION UNSIGNED USING VOID VIRTUAL VOLATILE WCHAR_T WHILE UNTIL

%token <strval> CONSTANT CHAR_LITERAL STRING_LITERAL DECIMAL 

%token <strval> ELLIPSIS SCOPE_RESOLUTION LEFT_OP RIGHT_OP ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN
%token <strval> XOR_ASSIGN AND_ASSIGN OR_ASSIGN LEFT_ASSIGN RIGHT_ASSIGN EQ_OP NE_OP LE_OP GE_OP AND_OP OR_OP
%token <strval> INC_OP DEC_OP PTR_OP
%token <strval> POINTER_MEMBER_ACCESS MEMBER_POINTER_ACCESS 

%token <strval> '<' '>' '=' '+' '-' '*' '/' '%' '^' '~' '&' '|' '!' '?' '.' ',' ';' ':' '(' ')' '{' '}' '[' ']'

%token <strval> IDENTIFIER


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

%type <strval> type_specifier  
%type <strval> declarator
%type <strval> struct_or_union_specifier
%type <strval> direct_declarator
%type <strval> struct_or_union
%type <strval> enum_specifier
%type <strval> pointer
%type <strval> declaration
%type <strval> declaration_specifiers
%type <strval> init_declarator_list
%type <strval> storage_class_specifier
%type <strval> type_qualifier
%type <strval> init_declarator
%type <strval> initializer
%type <strval> assignment_expression
%type <strval> conditional_expression
%type <strval> expression
%type <strval> constant_expression
%type <strval> primary_expression
%type <strval> postfix_expression
%type <strval> argument_expression_list
%type <strval> unary_expression
%type <strval> unary_operator
%type <strval> cast_expression
%type <strval> multiplicative_expression
%type <strval> additive_expression
%type <strval> shift_expression
%type <strval> relational_expression
%type <strval> equality_expression
%type <strval> and_expression
%type <strval> exclusive_or_expression
%type <strval> inclusive_or_expression
%type <strval> logical_and_expression
%type <strval> logical_or_expression
%type <strval> declaration_list
%type <strval> statement
%type <strval> labeled_statement
%type <strval> compound_statement
%type <strval> block_item_list
%type <strval> block_item
%type <strval> expression_statement
%type <strval> selection_statement
%type <strval> iteration_statement
%type <strval> jump_statement
%type <strval> translation_unit
%type <strval> external_declaration
%type <strval> function_definition
%type <strval> parameter_type_list
%type <strval> parameter_list
%type <strval> parameter_declaration
%type <strval> identifier_list
%type <strval> type_name
%type <strval> abstract_declarator
%type <strval> direct_abstract_declarator
%type <strval> struct_declaration_list
%type <strval> struct_declaration
%type <strval> specifier_qualifier_list
%type <strval> struct_declarator_list
%type <strval> struct_declarator
%type <strval> enumerator_list
%type <strval> enumerator
%type <strval> type_qualifier_list
%type <strval> initializer_list
%type <strval> assignment_operator

%start translation_unit
%%

primary_expression
	: IDENTIFIER {
		$$ = strdup($1); 
	}
	| CONSTANT {
		$$ = strdup($1);
	}
	| DECIMAL
	| STRING_LITERAL
	| '(' expression ')'
	;

postfix_expression
	: primary_expression {
		$$ = strdup($1);
	}
	| postfix_expression '[' expression ']'
	| postfix_expression '(' ')'
	| postfix_expression '(' argument_expression_list ')'
	| postfix_expression '.' IDENTIFIER
	| postfix_expression PTR_OP IDENTIFIER
	| postfix_expression INC_OP
	| postfix_expression DEC_OP
	;

argument_expression_list
	: assignment_expression
	| argument_expression_list ',' assignment_expression
	;

unary_expression
	: postfix_expression {
		$$ = strdup($1);
	}
	| INC_OP unary_expression
	| DEC_OP unary_expression
	| unary_operator cast_expression
	| SIZEOF unary_expression
	| SIZEOF '(' type_name ')'
	;

unary_operator
	: '&'
	| '*'
	| '+'
	| '-'
	| '~'
	| '!'
	;

cast_expression
	: unary_expression {
		$$ = strdup($1);
	}
	| '(' type_name ')' cast_expression
	;

multiplicative_expression
	: cast_expression {
		$$ = strdup($1);
	}
	| multiplicative_expression '*' cast_expression
	| multiplicative_expression '/' cast_expression
	| multiplicative_expression '%' cast_expression
	;

additive_expression
	: multiplicative_expression {
		$$ = strdup($1);
	}
	| additive_expression '+' multiplicative_expression
	| additive_expression '-' multiplicative_expression
	;

shift_expression
	: additive_expression {
		$$ = strdup($1);
	}
	| shift_expression LEFT_OP additive_expression
	| shift_expression RIGHT_OP additive_expression
	;

relational_expression
	: shift_expression {
		$$ = strdup($1);
	}
	| relational_expression '<' shift_expression
	| relational_expression '>' shift_expression
	| relational_expression LE_OP shift_expression
	| relational_expression GE_OP shift_expression
	;

equality_expression
	: relational_expression {
		$$ = strdup($1);
	}
	| equality_expression EQ_OP relational_expression
	| equality_expression NE_OP relational_expression
	;

and_expression
	: equality_expression {
		$$ = strdup($1);
	}
	| and_expression '&' equality_expression
	;

exclusive_or_expression
	: and_expression {
		$$ = strdup($1);
	}
	| exclusive_or_expression '^' and_expression
	;

inclusive_or_expression
	: exclusive_or_expression {
		$$ = strdup($1);
	}
	| inclusive_or_expression '|' exclusive_or_expression
	;

logical_and_expression
	: inclusive_or_expression {
		$$ = strdup($1);
	}
	| logical_and_expression AND_OP inclusive_or_expression
	;

logical_or_expression
	: logical_and_expression {
		$$ = strdup($1);
	}
	| logical_or_expression OR_OP logical_and_expression
	;

conditional_expression
	: logical_or_expression {
		$$ = strdup($1);
	}
	| logical_or_expression '?' expression ':' conditional_expression
	;

assignment_expression
	: conditional_expression {
		$$ = strdup($1);
	}
	| unary_expression assignment_operator assignment_expression{
        asprintf(&$$, "%s %s %s", $1, $2, $3);  // Ensure clean concatenation
    }
	;

assignment_operator
	: '='
	| MUL_ASSIGN
	| DIV_ASSIGN
	| MOD_ASSIGN
	| ADD_ASSIGN
	| SUB_ASSIGN
	| LEFT_ASSIGN
	| RIGHT_ASSIGN
	| AND_ASSIGN
	| XOR_ASSIGN
	| OR_ASSIGN
	;

expression
	: assignment_expression
	| expression ',' assignment_expression
	;

constant_expression
	: conditional_expression
	;

declaration
	: declaration_specifiers ';'
	| declaration_specifiers init_declarator_list ';' {
		
	}
	;

declaration_specifiers
	: storage_class_specifier declaration_specifiers { asprintf(&$$, "%s %s", $1, $2);}
	| storage_class_specifier {}
	| type_specifier {
		$$ = $1;
	}
	| type_specifier declaration_specifiers
	| type_qualifier
	| type_qualifier declaration_specifiers
	;

init_declarator_list
	: init_declarator
	| init_declarator_list ',' init_declarator
	;

init_declarator
	: declarator {
		string fullType = currentstoragetype.empty() ? currentType : currentstoragetype + " " + currentType;
		insertSymbol($1, fullType);
		currentstoragetype = "";}
	| declarator '=' initializer {
		string fullType = currentstoragetype.empty() ? currentType : currentstoragetype + " " + currentType;
		insertSymbol($1, fullType);
		currentstoragetype = "";
	}
	;

storage_class_specifier
	: TYPEDEF {$$=strdup($1);  currentstoragetype = "typedef";}
	| EXTERN
	| STATIC { $$=strdup($1); currentstoragetype = "static";}
	| AUTO
	| REGISTER
	;

type_specifier
    : VOID                  { $$ = strdup("void");currentType = "void";}
    | CHAR                  { $$ = strdup("char");currentType = "char";}
	| SHORT                 { $$ = strdup("short");currentType = "short";}
    | INT                   { $$ = strdup("int");currentType = "int";}
    | LONG                  { $$ = strdup("long");currentType = "long";}	
    | FLOAT                 { $$ = strdup("float");currentType = "float";}	
    | DOUBLE                { $$ = strdup("double");currentType = "double";}
    | SIGNED                { $$ = strdup("signed");currentType = "signed";}
    | UNSIGNED              { $$ = strdup("unsigned");currentType = "unsigned";}
	| BOOL					{ $$ = strdup("bool");currentType = "bool";	}
    | struct_or_union_specifier  {$$ = strdup($1);currentType = $1;} 
    | enum_specifier  {$$ = strdup($1);currentType = $1;}                 
    ;

struct_or_union_specifier
    : struct_or_union IDENTIFIER '{' struct_declaration_list '}' ';' {//typedef
        insertSymbol($2, $1);
        asprintf(&$$, "%s %s { %s }", $1, $2, $4);
        currentType = string($1) + " " + string($2);
    }
    | struct_or_union '{' struct_declaration_list '}' {//typedef
        asprintf(&$$, "%s { %s }", $1, $3);
        currentType = string($1);
    }
    | struct_or_union IDENTIFIER { //typedef
        asprintf(&$$, "%s %s", $1, $2);
        currentType = string($1) + " " + string($2);
    }
    | struct_or_union IDENTIFIER '{' struct_declaration_list '}' { // For typedef
        insertSymbol($2, $1);
        asprintf(&$$, "%s %s { %s }", $1, $2, $4);    
        currentType = string($1) + " " + string($2);
    }
    ;

struct_or_union
	: STRUCT { $$ = strdup($1);}
	| UNION  { $$ = strdup($1);}
	;

struct_declaration_list
	: struct_declaration {asprintf(&$$,"%s",$1);}
	| struct_declaration_list struct_declaration {asprintf(&$$,"%s %s",$1,$2);}
	;

struct_declaration
	: specifier_qualifier_list struct_declarator_list ';' {asprintf(&$$,"%s %s;",$1,$2);}
	;

specifier_qualifier_list
	: type_specifier specifier_qualifier_list {asprintf(&$$,"%s %s",$1,$2);}
	| type_specifier						  { $$ = strdup($1);}
	| type_qualifier specifier_qualifier_list {asprintf(&$$,"%s %s",$1,$2);}
	| type_qualifier						  { $$ = strdup($1);}
	;

struct_declarator_list
	: struct_declarator								 { $$ = strdup($1);}
	| struct_declarator_list ',' struct_declarator   { asprintf(&$$,"%s , %s",$1,$3);}
	;

struct_declarator
	: declarator { $$ = strdup($1);insertSymbol($1,currentType);}
	| ':' constant_expression {asprintf(&$$,": %s",$2);}
	| declarator ':' constant_expression {asprintf(&$$,"%s : %s",$1,$3);}
	;

enum_specifier
    : ENUM '{' enumerator_list '}' { 
        asprintf(&$$, "enum { %s }", $3); 
    }
    | ENUM IDENTIFIER '{' enumerator_list '}' { 
        insertEnumSymbol($2); 
        asprintf(&$$, "enum %s { %s }", $2, $4);
    }
    | ENUM IDENTIFIER { 
        insertEnumSymbol($2); 
        asprintf(&$$, "enum %s", $2);
    }
    ;

enumerator_list
    : enumerator { asprintf(&$$, "%s", $1); }
    | enumerator_list ',' enumerator { 
        asprintf(&$$, "%s, %s", $1, $3); 
    }
    ;

enumerator
    : IDENTIFIER { 
        insertSymbol($1, strdup("enum_constant")); 
        asprintf(&$$, "%s", $1);
    }
    | IDENTIFIER '=' constant_expression { 
        insertSymbol($1, strdup("enum_constant"));
        asprintf(&$$, "%s = %s", $1, $3);
    }
    ;


type_qualifier
	: CONST
	| VOLATILE
	;

declarator
	: pointer direct_declarator { $$ = strdup($2); currentType = currentType + ptr; ptr = ""; }
    | reference direct_declarator { $$ = strdup($2); currentType = currentType + refSymbol; refSymbol = ""; }
    | pointer reference direct_declarator { $$ = strdup($3); currentType = currentType + ptr + refSymbol; ptr = ""; refSymbol = ""; }
    | direct_declarator { $$ = strdup($1); }
	;

direct_declarator
	: IDENTIFIER        {
		$$ = strdup($1);
    }
	| '(' declarator ')' {$$ = strdup($2);}
	| direct_declarator '[' constant_expression ']' {currentType = currentType + " array";asprintf(&$$,"%s",$1);}
	| direct_declarator '[' ']' {asprintf(&$$,"%s []",$1);}
	| direct_declarator '(' parameter_type_list ')' {asprintf(&$$,"%s ",$1);}
	| direct_declarator '(' identifier_list ')'     {asprintf(&$$,"%s",$1);}
	| direct_declarator '(' ')'						  {asprintf(&$$,"%s",$1);}
	;


reference
    : '&' { refSymbol = "&"; }
    | '&' type_qualifier_list { refSymbol = "&"; }
    | '&' reference { refSymbol += "&"; }
    | '&' type_qualifier_list reference { refSymbol += "&"; }
    ;

pointer
	: '*' {ptr += "*";}
	| '*' type_qualifier_list
	| '*' pointer
	| '*' type_qualifier_list pointer
	;

type_qualifier_list
	: type_qualifier
	| type_qualifier_list type_qualifier
	;


parameter_type_list
	: parameter_list
	| parameter_list ',' ELLIPSIS
	;

parameter_list
	: parameter_declaration
	| parameter_list ',' parameter_declaration
	;

parameter_declaration
	: declaration_specifiers declarator {insertSymbol($2,$1);}
	| declaration_specifiers abstract_declarator
	| declaration_specifiers
	;

identifier_list
	: IDENTIFIER 
	| identifier_list ',' IDENTIFIER
	;

type_name
	: specifier_qualifier_list
	| specifier_qualifier_list abstract_declarator
	;

abstract_declarator
	: pointer
	| direct_abstract_declarator
	| pointer direct_abstract_declarator
	;

direct_abstract_declarator
	: '(' abstract_declarator ')'
	| '[' ']'
	| '[' constant_expression ']'
	| direct_abstract_declarator '[' ']'
	| direct_abstract_declarator '[' constant_expression ']'
	| '(' ')'
	| '(' parameter_type_list ')'
	| direct_abstract_declarator '(' ')'
	| direct_abstract_declarator '(' parameter_type_list ')'
	;

initializer
	: assignment_expression { $$ = strdup($1); }
	| '{' initializer_list '}'
	| '{' initializer_list ',' '}'
	;

initializer_list
	: initializer
	| initializer_list ',' initializer
	;

statement
	: labeled_statement
	| compound_statement
	| expression_statement
	| selection_statement
	| iteration_statement
	| jump_statement
	;

labeled_statement
	: IDENTIFIER ':' statement
	| CASE constant_expression ':' block_item
	| DEFAULT ':' statement
	;

compound_statement
	: '{' '}'
	| '{' block_item_list '}'
	;

block_item_list
	: block_item
	| block_item_list block_item
	;

block_item
	: declaration
	| statement
	| error  { yyerrok; }
	;

expression_statement
	: ';'
	| expression ';'
	;

selection_statement:
      IF '(' expression ')' statement %prec THEN
    | IF '(' expression ')' statement ELSE statement
	| SWITCH '(' expression ')' statement
    ;

iteration_statement
	: WHILE '(' expression ')' statement
	| DO statement WHILE '(' expression ')' ';'
	| FOR '(' expression_statement expression_statement ')' statement
	| FOR '(' expression_statement expression_statement expression ')' statement
	| FOR '(' declaration expression_statement ')' statement
	| FOR '(' declaration expression_statement expression ')' statement
	| UNTIL '(' expression ')' statement 
	;

jump_statement
	: GOTO IDENTIFIER ';'
	| CONTINUE ';'
	| BREAK ';'
	| RETURN ';'
	| RETURN expression ';'
	;

translation_unit
	: external_declaration
	| translation_unit external_declaration
	;

external_declaration
	: function_definition
	| declaration
	| error  { yyerrok; }
	;

function_definition
	: declaration_specifiers declarator declaration_list compound_statement {
		insertFuncSymbol($2,$1); 
	}
	| declaration_specifiers declarator compound_statement{
		insertFuncSymbol($2,$1); 
	}
	;

declaration_list
	: declaration
	| declaration_list declaration
	;

%%

void yyerror(const char *s) {
	fprintf(errorfile, "At line_no:%d %s\n",lineno, s);
	yyclearin;
}

int main() {
	errorfile = tmpfile();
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
	for(const auto& entry : symbolTable){
		printf("%-25s %-25s\n", entry.first.c_str(), entry.second.c_str());
	}
	printf("------------------------------------------------------\n");
	printAllErrors();
    return 0;
}