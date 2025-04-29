%code requires {
    #include "ast.h"  // Make sure Node* is known before %union
    #include "symtab.h"
    #include "3ac.h"
    #include "generate_3ac.h"
    #include "code_gen.h"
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
long long int paramoffset = 0;
string currentFunction = "";
%}

%define parse.error verbose

%union {
    Node* node;
    long long int line_no;
    GOTO_* goto_;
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
%type <node> statement
%type <node> labeled_statement
%type <node> compound_statement
%type <node> compound_statement_no_scope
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
%type <node> for_nonterm

%type <line_no> M_label
%type <goto_> M_GOTO M_FALSE



%start translation_unit
%%

primary_expression
    : IDENTIFIER 		{ $$ = $1;
                        if($1->value == "printf" || $1->value == "scanf"){
                              $$->res=new Address($1->value,VAR);
                        }

                        else if(currentScope->lookup($1->value) == nullptr ) {
                            if(globalScope->lookup($1->value) == nullptr){
                              semanticError(("Variable " + $1->value + " not declared").c_str(), yylineno);
                              $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
                              $$->res=new Address($1->value,VAR);  
                            }
                            else {
                              $$->dataType = globalScope->lookup($1->value)->type;
                              if(globalScope->lookup($1->value)->isFunction){
                                $$->res = new Address($1->value,VAR);
                                currentFunction = $1->value;
                                }
                                else{
                                    string s = $1->value + "#" + currentFunction +"_0";
                                    $$->res= new Address(s,VAR);
                                }
                            }
                          }
                          else {
                            $$->dataType = currentScope->lookup($1->value)->type;
                            $$->dataType->isPointer = currentScope->lookup($1->value)->isPointer;
                            //  cout<<$1->value<<" "<<$$->dataType->isPointer<<endl;
                            if(currentScope->lookup($1->value)->isFunction){
                                $$->res = new Address($1->value,VAR);
                            }
                            else{
                                string s = $1->value + "#" + currentFunction + "_" + to_string(currentScope->scopeCounter);
                                $$->res= new Address(s,VAR);
                            }
                          }
                           }
    | CONSTANT 			{ 
        $$ = $1; $$->dataType = new Type(TypeKind::Primitive, "int", 4); 
        // Address* temp =create_new_temp_variable();
        // $1->res=new Address($1->value,constant);
        // emit("=", $1->res, nullptr, temp);
        // $$->res=temp;
        $$->res=new Address($1->value,constant);
        }
    | DECIMAL 			{ 
        $$ = $1; $$->dataType = new Type(TypeKind::Primitive, "float", 4);
        // Address* temp =create_new_temp_variable();
        // $1->res=new Address($1->value,constant);
        // emit("=", $1->res, nullptr, temp);
        // $$->res=temp;
       $$->res=new Address($1->value,constant);
         }
    | CHAR_LITERAL 		{
         $$ = $1; $$->dataType = new Type(TypeKind::Primitive, "char", 1);
        //  Address* temp =create_new_temp_variable();
        //  $1->res=new Address($1->value,constant);
        //  emit("=", $1->res, nullptr, temp);
        //  $$->res=temp;
         $$->res=new Address($1->value,constant);
         }
    | STRING_LITERAL 	{
         $$ = $1; $$->dataType = new Type(TypeKind::Primitive, charType, 8); $$->isPointer = true; 
        //  Address* temp =create_new_temp_variable();
        //  $1->res=new Address($1->value,constant);
        //   emit("=", $1->res, nullptr, temp);
        //   $$->res=temp;
           $$->res=new Address($1->value,constant);
            
    }
    | '(' expression ')'{ $$ = $2; $$->dataType = $2->dataType; }
    ;

postfix_expression
    : primary_expression {
        $$ = $1;
        }
    | postfix_expression '[' expression ']' {
        $$ = new Node("postfix_epression","",0);
        $$->addChild($1);
        $$->addChild($2);
        $$->addChild($3);
        $$->addChild($4);
        if($3->dataType->name != "int" && $3->dataType != shortType && $3->dataType != longType) {
            semanticError("Array index must be an constant", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else if(!$1->dataType->isArray){
            semanticError("Attempting to index a non-array variable", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else{
            $$->dataType = $1->dataType;
            $$ = performArrayAccess($1,$3,$$);
        } 
    }
    | postfix_expression '(' ')'   {
        $$ = new Node("postfix_epression","",0);
        $$->addChild($1);
        if(globalScope->lookup($1->value) != nullptr) {
            if(!globalScope->lookup($1->value)->paramTypes.empty()){
                semanticError("Function called with wrong arguments", yylineno);
            }
        }
        $$->dataType = $1->dataType;
        $$ = perform_func_call_($1,$$);
        argCount = 0;
        // $3->paramTypes.clear();
        }
    | postfix_expression '(' argument_expression_list ')' {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($3);

        if(globalScope->lookup($1->value) != nullptr) {
            if(globalScope->lookup($1->value)->paramTypes.size()!=$3->argCount){
            semanticError("Function called with wrong arguments", yylineno);
        }
        }
        $$->dataType = $1->dataType;
        // $$ = 
        argCount = 0;
       // cout<<"hello\n";
        perform_func_call($1,$3->paramTypes,$$);

         $3->paramTypes.clear();
        // cout<<$$->dataType->name<<endl; 
     //   $$=perform_print_func($1,$2,$$);
    	}
    | postfix_expression '.' IDENTIFIER   {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
        if($1->dataType->isPointer){
            semanticError("Attempting to access member of a pointer variable", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else if(currentScope->lookup($3->value) == nullptr) {
            semanticError(("Variable " + $3->value + " not declared").c_str(), yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else $$->dataType = $3->dataType;

    } 

    | postfix_expression PTR_OP IDENTIFIER {$$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);}
    | postfix_expression INC_OP			   {
        $$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);
        
        
        if ($1->dataType->name != "int" && $1->dataType->name != "float" && $1->dataType->name != "double" && $1->dataType->name != "short" && $1->dataType->name != "long") {
            semanticError("Increment operator requires numeric type", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);

        } else {
            $$->dataType = $1->dataType;
            $$ = performpostfixop($2,$1,$$);
        }
    }
    | postfix_expression DEC_OP			   {
        $$ = new Node("postfix_epression","",0);$$->addChild($1);$$->addChild($2);
        
        if ($1->dataType->name != "int" && $1->dataType->name != "float" && $1->dataType->name != "double" && $1->dataType->name != "short" && $1->dataType->name != "long") {
            semanticError("Decrement operator requires numeric type", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);

        } else {
            $$->dataType = $1->dataType;
            $$=performpostfixop($2,$1,$$);
        }
    }
    ;

argument_expression_list
    : assignment_expression								 {$$ = new Node("argument_expression_list","",0);$$->addChild($1);
      $$->argCount=1;
    //   if(!$1->paramTypes.empty())$$->paramTypes.push_back({$1->paramTypes[0].first,$1->paramTypes[0].second});
      if($1 != nullptr)$$->paramTypes.push_back({$1->value,$1->dataType});
    }
    | argument_expression_list ',' assignment_expression  {$1->addChild($3);$$=$1;
      $$->argCount++;
      if($3 != nullptr)$$->paramTypes.push_back({$3->value,$3->dataType});
    }

unary_expression
    : postfix_expression {$$=$1;}
    | INC_OP unary_expression {
        
        $$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($2);
        
        
        if ($2->dataType->name != "int" && $2->dataType->name != "float" && $2->dataType->name != "double" && $2->dataType->name != "short" && $2->dataType->name != "long") {
            semanticError("Increment operator requires numeric type", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);

        } else {
            $$->dataType = $2->dataType;
            $$ = performprefixop($1,$2,$$);
        }
        }
    | DEC_OP unary_expression {
        
        $$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($2);
        
        
        if ($2->dataType->name != "int" && $2->dataType->name != "float" && $2->dataType->name != "double" && $2->dataType->name != "short" && $2->dataType->name != "long") {
            semanticError("Decrement operator requires numeric type", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);

        } else {
            $$->dataType = $2->dataType;
            $$ = performprefixop($1,$2,$$);
        }
    }
    | unary_operator cast_expression {
        $$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($2);
        
        
            $$->dataType = getResultType($2->dataType, $1->value);
            if($$->dataType->name == "type_error"){
                semanticError(("Invalid unary operator '" + $1->value + "' for type " + $2->dataType->name).c_str(), yylineno);
            }
            else{
                $$ = performPointerOp($1,$2,$$);
            }
        }
        
    | SIZEOF unary_expression {$$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($2);}
    | SIZEOF '(' type_name ')' {$$ = new Node("unary_expression",$1->value,0);$$->addChild($1);$$->addChild($3);}
    ;

unary_operator
    : '&'   { $$ = $1;}
    | '*'	{ $$ = $1;}
    | '+'	{ $$ = $1;}
    | '-'	{ $$ = $1;}
    | '~'	{ $$ = $1;}
    | '!'	{ $$ = $1;}
    ;

cast_expression
    : unary_expression {$$ = $1;}
    | '(' type_name ')' cast_expression {
        $$ = new Node("cast_expression","",0);$$->addChild($2);$$->addChild($4);
        }
    ;

multiplicative_expression
    : cast_expression {$$ = $1;}
    | multiplicative_expression '*' cast_expression  { 
        
        $$=new Node("multiplicative_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
        
    
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
    | multiplicative_expression '/' cast_expression  { 
        $$=new Node("multiplicative_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
        
    
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
    | multiplicative_expression '%' cast_expression  { 
        $$=new Node("multiplicative_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
        
        
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
    ;

additive_expression
    : multiplicative_expression {$$ = $1; }
    | additive_expression '+' multiplicative_expression {
        $$=new Node("additive_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
        
    
        
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        }
    | additive_expression '-' multiplicative_expression {
        
        $$=new Node("additive_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
        
        
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        }
    ;

shift_expression
    : additive_expression {$$=$1;}
    | shift_expression LEFT_OP additive_expression {
        $$ = new Node("shift_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
         
        
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
    | shift_expression RIGHT_OP additive_expression {
        $$ = new Node("shift_expression","",0);$$->addChild($1);$$->addChild($2);$$->addChild($3);
         
        
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        }
    ;

relational_expression
    : shift_expression { $$ = $1; }
    | relational_expression '<' shift_expression { 
        $$ = new Node("relational_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3);
        
       
      pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
      if(p.first){
            if(p.second == 0){
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
     }
    | relational_expression '>' shift_expression { 
        $$ = new Node("relational_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3);
        
       
      pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
      if(p.first){
            if(p.second == 0){
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
     }
    | relational_expression LE_OP shift_expression { 
        $$ = new Node("relational_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3); 
        
       
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
    | relational_expression GE_OP shift_expression { 
        $$ = new Node("relational_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3);
        
       
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
    }
    ;

equality_expression
    : relational_expression { $$ = $1; }
    | equality_expression EQ_OP relational_expression { $$ = new Node("equality_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3);
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
    | equality_expression NE_OP relational_expression { $$ = new Node("equality_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3);
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = boolType;
                $$ = performrelop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
    ;

and_expression
    : equality_expression { $$ = $1; }
    | and_expression '&' equality_expression { 
         $$ = new Node("and_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3); 
         
       
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
    ;

exclusive_or_expression
    : and_expression { $$ = $1; }
    | exclusive_or_expression '^' and_expression { 
        $$ = new Node("exclusive_or_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3);
         
   
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
    ;

inclusive_or_expression
    : exclusive_or_expression { $$ = $1; }
    | inclusive_or_expression '|' exclusive_or_expression { 
        $$ = new Node("inclusive_or_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3); 
         

    pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
    if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = $3->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$=performarthimaticop($2,$1,$3,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
    ;

logical_and_expression
    : inclusive_or_expression { $$ = $1; }
    | logical_and_expression AND_OP {$1->falselist.push_back(makeGOTO3($1->res,false));if($1->truelist.size() !=0 ){backpatch( $1->truelist, instruction_count);}} inclusive_or_expression {
         $$ = new Node("logical_and_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($4); 
         
        
    pair<bool,int> p = areCompatible($1->dataType,$4->dataType,$2->value);
    if(p.first){
            if(p.second == 0){
                $$->dataType = boolType;
                $$ = performlogicalop($2,$1,$4,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = boolType;
                $$ = performlogicalop($2,$1,$4,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = boolType;
                $$ = performlogicalop($2,$1,$4,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
    ;

logical_or_expression
    : logical_and_expression { $$ = $1; }
    | logical_or_expression OR_OP {$1->truelist.push_back(makeGOTO3($1->res,true)); if($1->falselist.size() != 0) { backpatch( $1->falselist, instruction_count ); }} logical_and_expression {
         $$ = new Node("logical_or_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($4); 
         
        
    pair<bool,int> p = areCompatible($1->dataType,$4->dataType,$2->value);
    if(p.first){
            if(p.second == 0){
                $$->dataType = boolType;
                $$=performlogicalop($2,$1,$4,$$);
            }
            if(p.second == 1){
                //promoting type1

                $$->dataType = boolType;
                $$=performlogicalop($2,$1,$4,$$);
            }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = boolType;
                $$=performlogicalop($2,$1,$4,$$);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
    ;

conditional_expression
    : logical_or_expression { $$ = $1; }
    | logical_or_expression '?' expression ':' conditional_expression { 
        $$ = new Node("conditional_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3); $$->addChild($4); $$->addChild($5);
      //attack
       
        }
    ;

assignment_expression
    : conditional_expression { 
        $$ = $1;
        
         }
    | unary_expression assignment_operator assignment_expression { 
        $$ = new Node("assignment_expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3);
        
   
        pair<bool,int> p = areCompatible($1->dataType,$3->dataType,$2->value);
        if(p.first){
            if(p.second == 0){
                $$->dataType = $1->dataType;
                $$ = performassignment($2, $1, $3);
                // cout<<$2->value<<endl;
            }
            // if(p.second == 1){
            //     //promoting type1

            //     $$->dataType = $3->dataType;
            //     $$ = performassignment($2, $1, $3);  no type promotion
            // }
            else if(p.second == 2){
                //promoting type2
                $$->dataType = $1->dataType;
                $$ = performassignment($2, $1, $3);
            }
        }
        else{
            if(!$2->value.empty())cout << "Error: incompatible types for operation " << $2->value << endl;
            semanticError("Incompatible types", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } }
    ;

assignment_operator
    : '=' { $$ = $1; }
    | MUL_ASSIGN { $$ = $1; }
    | DIV_ASSIGN { $$ = $1; }
    | MOD_ASSIGN { $$ = $1; }
    | ADD_ASSIGN { $$ = $1; }
    | SUB_ASSIGN { $$ = $1; }
    | LEFT_ASSIGN { $$ = $1; }
    | RIGHT_ASSIGN { $$ = $1; }
    | AND_ASSIGN { $$ = $1; }
    | XOR_ASSIGN { $$ = $1; }
    | OR_ASSIGN { $$ = $1; }
    ;

expression
    : assignment_expression { $$ = $1; }
    | expression ',' assignment_expression { $$ = new Node("expression", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3);$$->dataType = $3->dataType;

      }
    ;

constant_expression
    : conditional_expression { $$ = $1; }
    ;

declaration
    : declaration_specifiers ';' { $$ = new Node("declaration", "", 0); $$->addChild($1); $$->addChild($2); }
    | declaration_specifiers init_declarator_list ';' {
        $$ = new Node("declaration", "", 0);
        $$->addChild($1);
        $$->addChild($2);
        currentScope->insertsymbols($2->identifiers, $1->dataType, 0, 0, $1->storageClass,inFunction,currentOffset);
        if(currentScope->parent==nullptr){
            globalScope->insertsymbols($2->identifiers, $1->dataType, 0, 0, $1->storageClass,false,0);
        }
        for(auto id : $2->identifiers){
            if(id.second.second && inFunction){
                currentOffset -= 8;
            }
            else if(inFunction){
                currentOffset -= 4;
            }
        }
        
        $2->freeIdentifiers();
        
    }
    ;

declaration_specifiers
    : storage_class_specifier declaration_specifiers { $$ = new Node("declaration_specifiers", "", 0); $$->addChild($1); $$->addChild($2); $$->dataType = $2->dataType; $$->storageClass = $1->storageClass;
        if(!inFunction)returnType = $$->dataType;
    }
    | storage_class_specifier { $$ = new Node("declaration_specifiers", "", 0); $$->addChild($1); }
    | type_specifier { 
        $$ = $1;
        if(!inFunction)returnType = $$->dataType;
         }
    | type_specifier declaration_specifiers { $$ = new Node("declaration_specifiers", "", 0); $$->addChild($1); $$->addChild($2); }
    | type_qualifier { $$ = new Node("declaration_specifiers", "", 0); $$->addChild($1); }
    | type_qualifier declaration_specifiers { $$ = new Node("declaration_specifiers", "", 0); $$->addChild($1); $$->addChild($2); }
    ;

init_declarator_list
    : init_declarator {
        $$ = new Node("init_declarator_list", "", 0);
        $$->addChild($1);
        $$->addIdentifiers($1->identifiers);
        $1->freeIdentifiers();
    }
    | init_declarator_list ',' init_declarator {
        $1->addChild($3);
        $$ = $1;
        $$->addIdentifiers($3->identifiers);
        $3->freeIdentifiers();
    }
    ;

init_declarator
    : declarator {
        $$ = new Node("init_declarator", "", 0);
        $$->addChild($1);
        $$->identifiers.push_back({$1->value, {$1->isArray, $1->isPointer}});
    }
    | declarator '=' initializer {
        $$ = new Node("init_declarator", "", 0);
        $$->addChild($1);
        $$->addChild($2);
        $$->addChild($3);
        $1->res->name = $1->res->name + "#" + currentFunction + "_"+ to_string(currentScope->scopeCounter);
        $$ = performassignment($2, $1, $3);
        $$->identifiers.push_back({$1->value, {$1->isArray, $1->isPointer}});
        // cout<<$1->value<<" "<<$1->isPointer<<endl;
    }
    ;

storage_class_specifier
    : TYPEDEF { $$ = new Node("storage_class_specifier", "typedef", 0); $$->addChild($1); }
    | EXTERN { $$ = new Node("storage_class_specifier", "extern", 0); $$->addChild($1); }
    | STATIC { $$ = new Node("storage_class_specifier", "static", 0); $$->addChild($1); $$->storageClass = "static"; }
    | AUTO { $$ = new Node("storage_class_specifier", "auto", 0); $$->addChild($1); }
    | REGISTER { $$ = new Node("storage_class_specifier", "register", 0); $$->addChild($1); }
    ;

type_specifier
    : VOID { $$ = new Node("type_specifier", "void", 0); $$->addChild($1); $1->dataType = new Type(TypeKind::Primitive, "void", 0); $$->dataType = $1->dataType; }
    | CHAR { $$ = new Node("type_specifier", "char", 0); $$->addChild($1); $1->dataType = new Type(TypeKind::Primitive, "char", 1); $$->dataType = $1->dataType; }
    | SHORT { $$ = new Node("type_specifier", "short", 0); $$->addChild($1); $1->dataType = new Type(TypeKind::Primitive, "short", 2); $$->dataType = $1->dataType; }
    | INT { $$ = new Node("type_specifier", "int", 0); $$->addChild($1); $1->dataType = new Type(TypeKind::Primitive, "int", 4); $$->dataType = $1->dataType; }
    | LONG { $$ = new Node("type_specifier", "long", 0); $$->addChild($1); $1->dataType = new Type(TypeKind::Primitive, "long", 8); $$->dataType = $1->dataType; }
    | FLOAT { $$ = new Node("type_specifier", "float", 0); $$->addChild($1); $1->dataType = new Type(TypeKind::Primitive, "float", 4); $$->dataType = $1->dataType; }
    | DOUBLE { $$ = new Node("type_specifier", "double", 0); $$->addChild($1); $1->dataType = new Type(TypeKind::Primitive, "double", 8); $$->dataType = $1->dataType; }
    | SIGNED { $$ = new Node("type_specifier", "signed", 0); $$->addChild($1); }
    | UNSIGNED { $$ = new Node("type_specifier", "unsigned", 0); $$->addChild($1); }
    | BOOL { $$ = new Node("type_specifier", "bool", 0); $$->addChild($1); $1->dataType = new Type(TypeKind::Primitive, "bool", 1); $$->dataType = $1->dataType; }
    | struct_or_union_specifier { $$ = new Node("type_specifier", "struct_or_union_specifier", 0); $$->addChild($1); $$->dataType = $1->dataType; }
    | enum_specifier { $$ = new Node("type_specifier", "enum_specifier", 0); $$->addChild($1); }
    ;

struct_or_union_specifier
    : struct_or_union IDENTIFIER '{' { currentScope = currentScope->enterScope(); } struct_declaration_list '}'  {
        $$ = new Node("struct_or_union_specifier", "", 0);
        $$->addChild($1);
        $$->addChild($2);
        $$->addChild($3);
        $$->addChild($5);
        $$->addChild($6);
        $$->dataType = $1->dataType;
        currentScope->insertFuncSymbol($2->value, $1->dataType, 0, 0, $5->paramTypes, 0, $1->storageClass);
        if(currentScope->parent != nullptr) {
            if(currentScope->parent->parent == nullptr) {
                globalScope->insertFuncSymbol($2->value, $1->dataType, 0, 0, $5->paramTypes, 0, $1->storageClass);
            }
        }
        //currentScope->insertFuncSymbol($2->value, $1->dataType, 0, 0,$2->paramTypes,0,$1->storageClass);
        currentScope = currentScope->exitScope();
        //if(currentScope->parent == nullptr)globalScope->insertFuncSymbol($2->value, $1->dataType, 0, 0, $5->paramTypes, 0, $1->storageClass);
    }
    | struct_or_union '{' { currentScope = currentScope->enterScope(); } struct_declaration_list '}'  {
        $$ = new Node("struct_or_union_specifier", "", 0);
        $$->addChild($1);
        $$->addChild($2);
        $$->addChild($4);
        $$->addChild($5);
        currentScope = currentScope->exitScope();
    }
    | struct_or_union IDENTIFIER {
        $$ = new Node("struct_or_union_specifier",$1->value, 0);
        $$->addChild($1);
        $$->addChild($2);
        $$->dataType = new Type(TypeKind::Struct,$2->value, 0);
    }
    ;

struct_or_union
    : STRUCT { $$ = new Node("struct_or_union", "struct", 0); $$->addChild($1);$$->dataType = new Type(TypeKind::Struct, $1->value, 0); }
    | UNION { $$ = new Node("struct_or_union", "union", 0); $$->addChild($1);$$->dataType = new Type(TypeKind::Struct, $1->value, 0); }
    ;

struct_declaration_list
    : struct_declaration { $$ = new Node("struct_declaration_list", "", 0); $$->addChild($1);
       for(int i = 0; i < $1->paramTypes.size(); i++) {
            if(!$1->paramTypes.empty())$$->paramTypes.push_back({$1->paramTypes[i].first,$1->paramTypes[i].second});
       } }
    | struct_declaration_list struct_declaration { $$ = new Node("struct_declaration_list", "", 0); $$->addChild($1); $$->addChild($2);
      for(int i = 0; i < $2->paramTypes.size(); i++) {
            if(!$2->paramTypes.empty())$$->paramTypes.push_back({$2->paramTypes[i].first,$2->paramTypes[i].second});

       }
       for(int i = 0; i < $1->paramTypes.size(); i++) {
            if(!$2->paramTypes.empty())$$->paramTypes.push_back({$1->paramTypes[i].first,$1->paramTypes[i].second});

       }
        }
    ;

struct_declaration
    : specifier_qualifier_list struct_declarator_list ';' { 
        $$ = new Node("struct_declaration", "", 0);
        $$->addChild($1);
        $$->addChild($2);
        $$->addChild($3);
        currentScope->insertsymbols($2->identifiers, $1->dataType, 0, 0, $1->storageClass,false,0);
        // if(currentScope->parent != nullptr) {
        //     if(currentScope->parent->parent == nullptr) {
        //         globalScope->insertsymbols($2->identifiers, $1->dataType, 0, 0, $1->storageClass);
        //     }
        // }
        for(auto & id : $2->identifiers) {
            $$->paramTypes.push_back({id.first,$1->dataType});
        }
        $2->freeIdentifiers();
         }
    ;

specifier_qualifier_list
    : type_specifier specifier_qualifier_list { $$ = new Node("specifier_qualifier_list", "", 0); $$->addChild($1); $$->addChild($2); }
    | type_specifier { $$ = $1; }
    | type_qualifier specifier_qualifier_list { $$ = new Node("specifier_qualifier_list", "", 0); $$->addChild($1); $$->addChild($2); }
    | type_qualifier { $$ = new Node("specifier_qualifier_list", "", 0); $$->addChild($1); }
    ;

struct_declarator_list
    : struct_declarator { $$ = new Node("struct_declarator_list", "", 0); $$->addChild($1);
        $$->addIdentifiers($1->identifiers);
        $1->freeIdentifiers();}
    | struct_declarator_list ',' struct_declarator { $1->addChild($2); $1->addChild($3); $$ = $1;
        $$->addIdentifiers($3->identifiers);
        $3->freeIdentifiers(); }
    ;

struct_declarator
    : declarator { $$ = new Node("struct_declarator", "", 0); $$->addChild($1);
        $$->identifiers.push_back({$1->value, {$1->isArray, $1->isPointer}});}
    | ':' constant_expression { $$ = new Node("struct_declarator", "", 0); $$->addChild($1); $$->addChild($2); }
    | declarator ':' constant_expression { $$ = new Node("struct_declarator", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3);
        $$->identifiers.push_back({$1->value, {$1->isArray, $1->isPointer}}); }
    ;

enum_specifier
    : ENUM '{' enumerator_list '}' {
        $$ = new Node("enum_specifier", "", 0);
        $$->addChild($1);
        $$->addChild($2);
        $$->addChild($3);
        $$->addChild($4);
    }
    | ENUM IDENTIFIER '{' enumerator_list '}' {
        $$ = new Node("enum_specifier", "", 0);
        $$->addChild($1);
        $$->addChild($2);
        $$->addChild($3);
        $$->addChild($4);
        $$->addChild($5);
    }
    | ENUM IDENTIFIER {
        $$ = new Node("enum_specifier", "", 0);
        $$->addChild($1);
        $$->addChild($2);
    }
    ;

enumerator_list
    : enumerator {
        $$ = new Node("enumerator_list", "", 0);
        $$->addChild($1);
    }
    | enumerator_list ',' enumerator {
        $1->addChild($2);
        $1->addChild($3);
        $$ = $1;
    }
    ;

enumerator
    : IDENTIFIER {
        $$ = new Node("enumerator", "", 0);
        $$->addChild($1);
    }
    | IDENTIFIER '=' constant_expression {
        $$ = new Node("enumerator", "", 0);
        $$->addChild($1);
        $$->addChild($2);
        $$->addChild($3);
    }
    ;

type_qualifier
    : CONST { $$ = new Node("type qualifier", "const", 0); $$->addChild($1); }
    | VOLATILE { $$ = new Node("type qualifier", "volatile", 0); $$->addChild($1); }
    ;

declarator
    : pointer direct_declarator {
        $$ = new Node("declarator", $2->value, 0);
        $$->addChild($1);
        $$->addChild($2);
		$$->isPointer = true;
        $$->res = $2->res;
    }
    | direct_declarator {
        $$ = $1;
        $$->isPointer = false;
    }
    ;

direct_declarator
    : IDENTIFIER {
        $$ = new Node("direct_declarator", $1->value, 0);
        $$->addChild($1);
        $$->res=new Address($1->value,VAR);
    }
    | '(' declarator ')' { $$ = new Node("direct declarator", $2->value, 0); $1->addChild($2); }
    | direct_declarator '[' constant_expression ']' {
        $1->addChild($3);
        $$ = $1;
		$$->isArray = true;
    }
    | direct_declarator '[' ']' {
        $1->addChild($2);
        $1->addChild($3);
        $$ = $1;
		$$->isArray = true;
    }
    | direct_declarator '(' {currentScope = currentScope->enterScope();inFunction = true;currentScope->name = $1->value;} parameter_type_list ')' {
        $1->addChild($4);
        $$ = $1;
		$$->value = $1->value;
		$$->paramTypes = $4->paramTypes;
		$$->isFunction = true;
    }
    | direct_declarator '(' identifier_list ')' {
        $1->addChild($3);
        $$ = $1;
    }
    | direct_declarator '(' {currentScope = currentScope->enterScope();inFunction = true;currentScope->name = $1->value;} ')' {
        $$ = $1;
		$$->value = $1->value;
		$$->isFunction = true;
    }
    ;

pointer
    : '*' { $$ = new Node("pointer", "", 0); $$->addChild($1); $$->isPointer = true; }
    | '*' type_qualifier_list { $$ = new Node("pointer", "", 0); $$->addChild($1); $$->addChild($2); $$->isPointer = true; }
    | '*' pointer { $$ = new Node("pointer", "", 0); $$->addChild($1); $$->addChild($2); $$->isPointer = true; }
    | '*' type_qualifier_list pointer { $$ = new Node("pointer", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3); $$->isPointer = true; }
    ;

type_qualifier_list
    : type_qualifier { $$ = new Node("type qualifier list", "", 0); $$->addChild($1); }
    | type_qualifier_list type_qualifier { $1->addChild($2); $$ = $1; }
    ;

parameter_type_list
    : parameter_list { 
		$$ = $1;
		$$->paramTypes = $1->paramTypes;
		}
    | parameter_list ',' ELLIPSIS { 
		$$ = new Node("Parameter type list", "", 0);
		$$->addChild($1);
		$$->addChild($3);
		$$->paramTypes = $1->paramTypes;
		}
    ;

parameter_list
    : parameter_declaration { 
		$$ = new Node("Parameter list", "", 0);
		$$->addChild($1);
		if(!$1->paramTypes.empty())$$->paramTypes.push_back({$1->paramTypes[0].first,$1->paramTypes[0].second});
		}
    | parameter_list ',' parameter_declaration { 
		$1->addChild($3);
		$$ = $1;
		if(!$3->paramTypes.empty())$$->paramTypes.push_back({$3->paramTypes[0].first,$3->paramTypes[0].second});
		}
    ;

parameter_declaration
    : declaration_specifiers declarator { 
		$$ = new Node("parameter declaration", "", 0);
		$$->addChild($1);
		$$->addChild($2);
		$$->paramTypes.push_back({$2->value,$1->dataType});
		currentScope->insertSymbol({$2->value,{$2->isArray,$2->isPointer}}, $1->dataType, 0, 0, $1->storageClass,1);
        // if($2->dataType->isPointer)paramoffset+=8;
        // else paramoffset += 4;
		 }
    | declaration_specifiers abstract_declarator { $$ = new Node("parameter declaration", "", 0); $$->addChild($1); $$->addChild($2); }
    | declaration_specifiers { $$ = new Node("parameter declaration", "", 0); $$->addChild($1); }
    ;

identifier_list
    : IDENTIFIER { $$ = new Node("identifier list", "", 0); $$->addChild($1); }
    | identifier_list ',' IDENTIFIER { $1->addChild($3); $$ = $1; }
    ;

type_name
    : specifier_qualifier_list { $$ = new Node("type name", "", 0); $$->addChild($1); }
    | specifier_qualifier_list abstract_declarator { $$ = new Node("type name", "", 0); $$->addChild($1); $$->addChild($2); }
    ;

abstract_declarator
    : pointer { $$ = new Node("abstract declarator", "", 0); $$->addChild($1); }
    | direct_abstract_declarator { $$ = new Node("abstract declarator", "", 0); $$->addChild($1); }
    | pointer direct_abstract_declarator { $$ = new Node("abstract declarator", "", 0); $$->addChild($1); $$->addChild($2); }
    ;

direct_abstract_declarator
    : '(' abstract_declarator ')' { $$ = new Node("direct_abstract_declarator", "", 0); $$->addChild($2); }
    | '[' ']' { $$ = new Node("direct_abstract_declarator", "", 0); $$->addChild($1); $$->addChild($2); }
    | '[' constant_expression ']' { $$ = new Node("direct_abstract_declarator", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3); }
    | direct_abstract_declarator '[' ']' { $1->addChild($2); $1->addChild($3); $$ = $1; }
    | direct_abstract_declarator '[' constant_expression ']' { $1->addChild($2); $1->addChild($3); $1->addChild($4); $$ = $1; }
    | '(' ')' { $$ = new Node("direct_abstract_declarator", "", 0); $$->addChild($1); $$->addChild($2); }
    | '(' parameter_type_list ')' { $$ = new Node("direct_abstract_declarator", "", 0); $$->addChild($2); }
    | direct_abstract_declarator '(' ')' { $$ = $1; }
    | direct_abstract_declarator '(' parameter_type_list ')' { $1->addChild($3); $$ = $1; }
    ;

initializer
    : assignment_expression { 
        // $$ = new Node("initializer", "", 0); $$->addChild($1);
        $$=$1;
         }
    | '{' initializer_list '}' { $$ = new Node("initializer", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3); }
    | '{' initializer_list ',' '}' { $$ = new Node("initializer", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3); $$->addChild($4); }
    ;

initializer_list
    : initializer { 
        // $$ = new Node("initializer list", "", 0); $$->addChild($1); 
        $$=$1;
        }
    | initializer_list ',' initializer { $1->addChild($2); $1->addChild($3); $$ = $1; $$->res = $3->res; }
    ;

statement
    : labeled_statement { $$ = $1;instr_cnt = instruction_count; }
    | compound_statement { $$ = $1;instr_cnt = instruction_count; }
    | expression_statement {
        $$ = $1;
        $$= perform_expression($1,$$);
        instr_cnt = instruction_count;
        }
    | selection_statement { $$ = $1;instr_cnt = instruction_count; }
    | iteration_statement { $$ = $1;instr_cnt = instruction_count; }
    | jump_statement { $$ = $1;instr_cnt = instruction_count; }
    ;

labeled_statement
    : IDENTIFIER ':' M_label block_item { 
        $$ = new Node("labeled statement", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($4);
        $$=perform_label_identifier($1,$3,$4,$$);
        
        // if(labelMap.find($1->value) != labelMap.end()){
        //     semanticError("Label already defined", yylineno);
        //     $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        // }
        // else labelMap[$1->value].push_back(1);
    }
    | CASE constant_expression ':' M_label block_item { 
        $$ = new Node("labeled statement", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($3); $$->addChild($5); 
      
        if($2->dataType->name != "int"){
            semanticError("Case label must be an integer", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        perform_label_case($2,$4);
        
    }
    | DEFAULT ':' M_label block_item { 
        $$ = new Node("labeled statement", "", 0); $$->addChild($1); $$->addChild($2); $$->addChild($4);
        // $$=perform_label_default($3,$4,$$); 
             default_cnt++;
        // GOTO_* goto_ =makeGOTO2($3);
            defaultLabel = $3;
            GOTO_* g = makeGOTO1();
            switchBreaks.top()->push_back(g);
         }
    ;

compound_statement
    : '{' 
        {if(!isFor){
            currentScope = currentScope->enterScope();
            }
         else isFor=false; } '}' {
        $$ = new Node("compound_statement", "", 0);
        $$->addChild($1);
        $$->addChild($3);
        currentScope = currentScope->exitScope();
    }
    | '{' {
        if(!isFor){
            currentScope = currentScope->enterScope();
            }
        else isFor=false;
         } block_item_list '}' {
        $$ = new Node("compound_statement", "", 0);
        $$->addChild($1);
        $$->addChild($3);
        $$->addChild($4);
        currentScope = currentScope->exitScope();
    }
    ;

compound_statement_no_scope
	: '{' '}' {
		$$ = new Node("compound_statement_no_scope", "", 0);
		$$->addChild($1);
		$$->addChild($2);
	}
	| '{' block_item_list '}' {
		$$ = new Node("compound_statement_no_scope", "", 0);
		$$->addChild($1);
		$$->addChild($2);
		$$->addChild($3);
	}
	;

block_item_list
    : block_item { 
        $$ = new Node("block_item_list", "", 0); $$->addChild($1); 
        $$ = perform_block_item($1,$$);
        }
    | block_item_list { if ( $1 != nullptr && $1->nextlist.size() != 0 ) { backpatch($1->nextlist,instruction_count+1); } } block_item { 
        $1->addChild($3); $$ = $1; 
        $$ = perform_block_item_list($1,$3,$$);
        }
    ;

block_item
    : declaration { $$ = new Node("block_item", "", 0); $$->addChild($1); }
    | statement { $$ = new Node("block_item", "", 0); $$->addChild($1);
            $$ =$1;
    }
    | error { yyerrok; }
    ;

expression_statement
    : ';' { $$ = new Node("expression statement", "", 0); }
    | expression ';' { $$ = $1; }
    ;

selection_statement
    : IF '(' expression M_FALSE ')' M_label statement %prec THEN { 
        $$ = new Node("selection_statement", "", 0); $$->addChild($1); $$->addChild($3); $$->addChild($7);
      if($3->dataType->name != "bool"){
            semanticError("Condition of if statement should be boolean", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } else {
            //$$->dataType = $5->dataType;
            $$ =  perform_if($3,$4,instr_cnt,$7,NULL,0,NULL,$$);
            // instruction_count--;
            instr_cnt = 0;
      } }
    | IF '(' expression M_FALSE ')' M_label statement  ELSE M_GOTO M_label statement { 
        $$ = new Node("selection_statement", "", 0); $$->addChild($1); $$->addChild($3); $$->addChild($7); $$->addChild($8); $$->addChild($11);
        if($3->dataType->name != "bool"){
            semanticError("Condition of if statement should be boolean", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } else {
            //$$->dataType = $5->dataType;
            $$ = perform_if($3,$4,instr_cnt,$7,$9,$10,$11,$$);
            // instruction_count--;
            instr_cnt = 0;
      }
         }
    | SWITCH '(' expression ')' {
             inSwitch = true;
             switchExprStack.push($3->res);
             switchCaseStack.push(new std::vector<SwitchCase>());
             switchBreaks.push(new std::vector<GOTO_*>());

        // Save GOTO_* for backpatching later
        // 👇 Declare it outside so it's accessible later
             GOTO_* jumpOverCasesTemp = makeGOTO1();

        // Save it in a helper location manually
        // Can't do $<type>$ in this structure, so we'll carry it down via C++ closure
             parser_switch_jump = jumpOverCasesTemp;
            } statement 
        { 
            $$ = new Node("selection_statement", "", 0); $$->addChild($1); $$->addChild($3); $$->addChild($6);
            if($3->dataType->name != "int"){
                semanticError("Condition of switch statement should be integer", yylineno);
                $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
            }
            if(default_cnt > 1){
                semanticError("Multiple default labels in switch statement", yylineno);
                $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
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
    ;

iteration_statement
    : WHILE 
            {inloop = true;breakStack.push(new vector<GOTO_*>());continueStack.push(new vector<GOTO_*>());} 
            '(' M_label expression M_FALSE ')' M_label statement { 
        $$ = new Node("jump_statement", "", 0); $$->addChild($1); $$->addChild($5); $$->addChild($9);

        if($5->dataType->name != "bool"){
            semanticError("Condition of while statement should be boolean", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } else {
            //$$->dataType = $5->dataType;
            $$=perform_while($4,$5,$6,$8,$9,$$,instr_cnt+1);
      }
              inloop = false; 
      }
    | DO {inloop = true;breakStack.push(new vector<GOTO_*>());continueStack.push(new vector<GOTO_*>());} M_label statement WHILE '(' M_label expression M_FALSE ')' ';'  { 
        $$ = new Node("jump_statement", "", 0); $$->addChild($1); $$->addChild($4); $$->addChild($5); $$->addChild($8);

        if($8->dataType->name != "bool"){
            semanticError("Condition of while statement should be boolean", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        } else {
            //$$->dataType = $5->dataType;
            $$=perform_do_while($3,$4,$7,$8,$9,$$,instruction_count+1);
      } 
              inloop = false;
      }
    | for_nonterm '(' expression_statement M_label expression_statement { if ( $5 != nullptr ) { $5->falselist.push_back(makeGOTO3($5->res,false)); } }  ')' M_label statement { 
        $$ = new Node("jump_statement", "", 0); $$->addChild($1); $$->addChild($3); $$->addChild($5); $$->addChild($9);
            if($5->dataType->name != "bool"){
                semanticError("Condition of for statement should be boolean", yylineno);
                $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
             }
             else{
                $$ = perform_for($3,$4,$5,$8,$9,$$,instr_cnt+1);
             }
        inloop = false;
    }
    | for_nonterm '(' expression_statement M_label expression_statement { if ( $5 != nullptr ) { $5->falselist.push_back(makeGOTO3($5->res,false)); } } M_GOTO M_label expression M_GOTO ')' M_label statement { 
        $$ = new Node("jump_statement", "", 0); $$->addChild($1); $$->addChild($3); $$->addChild($5); $$->addChild($9); $$->addChild($13); 
            if($5->dataType->name != "bool"){
                semanticError("Condition of for statement should be boolean", yylineno);
                $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
             }
             else{
                $$ = perform_for_($3,$4,$5,$7,$8,$9,$10,$12,$13,$$,instr_cnt+1);
             }
        inloop = false;
              }
    | for_nonterm '('  declaration M_label expression_statement { if ( $5 != nullptr ) { $5->falselist.push_back(makeGOTO3($5->res,false)); } }  ')' M_label statement { 
        $$ = new Node("jump_statement", "", 0); $$->addChild($1); $$->addChild($3); $$->addChild($5); $$->addChild($9); 

            if($5->dataType->name != "bool"){
                semanticError("Condition of for statement should be boolean", yylineno);
                $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
             }
             else{
                $$ = perform_for($3,$4,$5,$8,$9,$$,instr_cnt+1);
             }
            inloop = false;
              }
    | for_nonterm '('  declaration M_label expression_statement { if ( $5 != nullptr ) { $5->falselist.push_back(makeGOTO3($5->res,false)); } } M_GOTO M_label expression  M_GOTO ')' M_label statement {
        $$ = new Node("jump_statement", "", 0); $$->addChild($1); $$->addChild($3); $$->addChild($5); $$->addChild($9); $$->addChild($13);

            if($5->dataType->name != "bool"){
                semanticError("Condition of for statement should be boolean", yylineno);
                $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
             }
             else{
                $$ = perform_for_($3,$4,$5,$7,$8,$9,$10,$12,$13,$$,instr_cnt+1);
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
    ;

for_nonterm
    : FOR {currentScope = currentScope->enterScope();isFor =true;$$ = $1;inloop = true;breakStack.push(new vector<GOTO_*>());continueStack.push(new vector<GOTO_*>()); }
    ;

jump_statement
    : GOTO IDENTIFIER ';' { 
        $$ = new Node("jump_statement", "", 0); $$->addChild($1); $$->addChild($2); 
        $$=perform_goto($2,$$);
        }
    | CONTINUE ';' { 
        if(!inloop){
            semanticError("continue statement not in loop", yylineno);
        }
        
        $$ = new Node("jump_statement", "", 0); $$->addChild($1);
        $$=perform_jump($1,$$,instruction_count,inSwitch);
         
         }
    | BREAK ';' { 
        if(!inloop && !inSwitch){
            semanticError("break statement not in loop or switch", yylineno);
        }
        
        $$ = new Node("jump_statement", "", 0); $$->addChild($1); 
        $$=perform_jump($1,$$,instruction_count,inSwitch);
        }
    | RETURN ';' { 
        $$ = new Node("jump_statement", "", 0); $$->addChild($1);
        
        
        if(!inFunction){
            semanticError("Return statement not in function", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else if(returnType->name != "void"){
            semanticError("Return type mismatch", yylineno);
            $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
        }
        else {$$->dataType = voidType;
            $$=perform_jump($1,$$,0,inSwitch);
        }
    }
    | RETURN expression ';' { 
        $$ = new Node("jump_statement", "", 0); $$->addChild($1); $$->addChild($2); 
        
       
            if(!inFunction){
                semanticError("Return statement not in function", yylineno);
                $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
            }
            else if(returnType->name != $2->dataType->name){
                semanticError("Return type mismatch ", yylineno);
                $$->dataType = new Type(TypeKind::Undefined, "type_error", 4);
            }
            else{
                $$->dataType = $2->dataType;
              //  instruction_count--;
                $$=perform_return($2,$$);
            }
         }
    ;

translation_unit
    : external_declaration { root = new Node("translation_unit", "", 0); root->addChild($1); }
    | translation_unit external_declaration { $1->addChild($2); root = $1; }
    ;

external_declaration
    : function_definition { $$ = new Node("external_declaration", "", 0); $$->addChild($1);  }
    | declaration { $$ = new Node("external_declaration", "", 0); $$->addChild($1);  }
    | error { yyerrok; }
    ;

function_definition
    : declaration_specifiers declarator {
        emit("funcLabel",$2->res,nullptr,nullptr);
        currentFunction = $2->value;
        // makeGOTO4(new Address("BeginFunc",VAR));
    } compound_statement_no_scope {
        $$ = new Node("function_definition", "", 0);
        $$->addChild($1);
        $$->addChild($2);
        $$->addChild($4);
		// currentScope->insertFuncSymbol($2->value, $1->dataType, 0, 0,$2->paramTypes,0,$1->storageClass);
		currentScope = currentScope->exitScope();
        if(currentScope->parent == nullptr)globalScope->insertFuncSymbol($2->value, $1->dataType, 0, 0,$2->paramTypes,0,$1->storageClass);
        string function_name = $2->value;  // assuming $2->value stores function name

        vector<string> params;
        if (!$2->paramTypes.empty()) {
            for (auto &[param_name, type] : $2->paramTypes) {
                params.push_back(param_name+"#"+currentFunction+"_1");  // Collect parameter names
            }
        }
        function_parameters[function_name] = params;

        inFunction = false;
        returnType = nullptr;
        currentOffset = 0;
        emit("EndFunc",nullptr,nullptr,nullptr);
    }
    ;

M_label : %empty {$$=instruction_count;} ;
M_GOTO  : %empty {$$=makeGOTO1();} ;
M_FALSE : %empty {$$=makeGOTO3(nullptr,false);} ;


%%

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
    currentScope = new SymbolTable(nullptr);
    currentScope->scopeCounter = 0;
    globalScope = new SymbolTable(nullptr);
    globalScope->scopeCounter = 0;
    currentOffset = 0;
    // printf("------------------------------------------------------\n");
    // printf("%-25s %-25s\n", "Lexeme", "Token");
    // printf("------------------------------------------------------\n");
    yyparse();
    // print_TAC();
    // printf("------------------------------------------------------\n");
    // printf("\n\n\n");
    // printf("Parser output: \n");
    // printf("------------------------------------------------------\n");
    // printf("%-25s %-25s\n", "Lexeme", "Token_type");
    
    // printf("------------------------------------------------------\n");
    // printf("------------------------------------------------------\n");
    // //print_tac();
    // printf("------------------------------------------------------\n");
    // printf("------------------------------------------------------\n");

    // currentScope->display();
    // printf("global scope:\n");
    // globalScope->display();
    /* if (root) {
        generateGraph(root, "../ast.dot");
    } */
    
	// delete root;
    // basicfile = tmpfile();
    //if (!tacfile) {
    //    perror("Could not open tacfile");
    /* //    exit(EXIT_FAILURE); */
    //} 
    build_basic_blocks();
    // print_basic_blocks();
    /* compute_next_use() ; */
    /* print_next_use_info(); */
    // printblocks();
    generate_assembly();
    // printAllErrors();
    return 0;
}