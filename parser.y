%{
#include <iostream>
#include <cstdlib>
#include <cstdio>
using namespace std;

extern int yylex();
extern int yyparse();
void yyerror(const char *s);
%}

%token ALIGNAS ALIGNOF ASM AUTO BOOL BREAK CASE CHAR CHAR16_T CHAR32_T CLASS CONST CONTINUE DEFAULT DELETE
%token DO DOUBLE ELSE ENUM EXPLICIT EXPORT FALSE FLOAT FOR GOTO IF INT LONG NAMESPACE NEW NULLPTR PRIVATE
%token PROTECTED PUBLIC RETURN SHORT SIGNED SIZEOF STATIC STATIC_ASSERT STATIC_CAST STRUCT SWITCH TEMPLATE
%token  THIS THREAD_LOCAL TRUE TYPEDEF UNION UNSIGNED USING VOID VOLATILE WHILE

%token IDENTIFIER NUMBER LITERAL DECIMAL

%token ELLIPSIS SCOPE_RESOLUTION LEFT_OP RIGHT_OP ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN
%token XOR_ASSIGN AND_ASSIGN OR_ASSIGN LEFT_ASSIGN RIGHT_ASSIGN EQ_OP NE_OP LE_OP GE_OP AND_OP OR_OP
%token INC_OP DEC_OP PTR_OP
%token POINTER_MEMBER_ACCESS MEMBER_POINTER_ACCESS 

%token '<' '>' '=' '+' '-' '*' '/' '%' '^' '~' '&' '|' '!' '?' '.' ',' ';' ':' '(' ')' '{' '}' '[' ']'

%%

translation_unit:
                    declaration_seq_opt
                    ;

declaration_seq_opt:              
                    
                    |declaration_seq
                    ;
primary_expression:
                    literal
                    | "this"
                    | '(' expression ')'
                    | id_expression
                    | lambda_expression 
                    ;

id_expression:
                    unqualified_id
                    | qualified_id
                    ;

unqualified_id:
                    identifier
                    | operator_function_id
                    | conversion_function_id
                    | literal_operator_id 
                    | '~' class_name
                    | '~' decltype_specifier 
                    | template_id
                    ;

qualified_id:
                    optional_scope nested_name_specifier optional_template unqualified_id
                    | '::' identifier
                    | '::' operator_function_id
                    | '::' literal_operator_id 
                    | '::' template_id
                    ;

nested_name_specifier:
                    type_name '::'
                    | namespace_name '::'
                    | decltype_specifier '::' 
                    | nested_name_specifier identifier '::'
                    | nested_name_specifier optional_template simple_template_id '::'
                    ;

optional_scope:
                    '::'
                    |
                    ;

optional_template:
                    "template"
                    |
                    ;

lambda_expression:
                    lambda_introducer lambda_declarator_opt compound_statement
                    ;

lambda_introducer:
                    '[' lambda_capture_opt ']'
                    ;

lambda_capture_opt:
                    /* empty */
                    | lambda_capture
                    ;

lambda_capture:
                    capture_default
                    | capture_list
                    | capture_default ',' capture_list
                    ;

capture_default:
                    '&'
                    | '='
                    ;

capture_list:
                    capture ellipsis_opt
                    | capture_list ',' capture ellipsis_opt
                    ;

ellipsis_opt:
                    /* empty */
                    | ELLIPSIS
                    ;

capture:
                    IDENTIFIER
                    | '&' IDENTIFIER
                    | THIS
                    ;

lambda_declarator_opt:
                    /* empty */
                    | lambda_declarator
                    ;

lambda_declarator:
                    '(' parameter_declaration_clause ')' mutable_opt attribute_spec_opt trailing_return_type_opt
                    ;

mutable_opt:
                    /* empty */
                    | MUTABLE
                    ;

attribute_spec_opt:
                    /* empty */
                    | attribute_specifier_seq
                    ;

trailing_return_type_opt:
                    /* empty */
                    | trailing_return_type
                    ;

postfix_expression:
                    primary_expression
                    | postfix_expression '[' expression ']'
                    | postfix_expression '[' braced_init_list_opt ']' 
                    | postfix_expression '(' expression_list_opt ')'
                    | simple_type_specifier '(' expression_list_opt ')'
                    | typename_specifier '(' expression_list_opt ')'
                    | simple_type_specifier braced_init_list
                    | typename_specifier braced_init_list
                    | postfix_expression '.' template_opt id_expression
                    | postfix_expression PTR_OP template_opt id_expression
                    | postfix_expression '.' pseudo_destructor_name
                    | postfix_expression PTR_OP pseudo_destructor_name
                    | postfix_expression INC_OP
                    | postfix_expression DEC_OP
                    | DYNAMIC_CAST '<' type_id '>' '(' expression ')'
                    | STATIC_CAST '<' type_id '>' '(' expression ')'
                    | REINTERPRET_CAST '<' type_id '>' '(' expression ')'
                    | CONST_CAST '<' type_id '>' '(' expression ')'
                    | TYPEID '(' expression ')'
                    | TYPEID '(' type_id ')'
                    ;

expression_list_opt:
                    /* empty */
                    | expression_list
                    ;

expression_list:
                    initializer_list
                    ;

pseudo_destructor_name:
                    scope_resolution_opt nested_name_specifier_opt type_name SCOPE_RESOLUTION '~' type_name
                    | scope_resolution_opt nested_name_specifier TEMPLATE simple_template_id SCOPE_RESOLUTION '~' type_name
                    | scope_resolution_opt nested_name_specifier_opt '~' type_name
                    | '~' decltype_specifier
                    ;

scope_resolution_opt:
                    /* empty */
                    | SCOPE_RESOLUTION
                    ;

nested_name_specifier_opt:
                    /* empty */
                    | nested_name_specifier
                    ;

template_opt:
                    /* empty */
                    | "template"
                    ;

unary_expression:
                    postfix_expression
                    | INC_OP cast_expression
                    | DEC_OP cast_expression
                    | unary_operator cast_expression
                    | SIZEOF unary_expression
                    | SIZEOF '(' type_id ')'
                    | SIZEOF ELLIPSIS '(' IDENTIFIER ')'
                    | ALIGNOF '(' type_id ')'
                    | noexcept_expression
                    | new_expression
                    | delete_expression
                    ;

unary_operator:
                    '*'
                    | '&'
                    | '+'
                    | '-'
                    | '!'
                    | '~'
                    ;

new_expression:
                    scope_resolution_opt NEW new_placement_opt new_type_id new_initializer_opt
                    | scope_resolution_opt NEW new_placement_opt '(' type_id ')' new_initializer_opt
                    ;

new_placement_opt:
                    /* empty */
                    | new_placement
                    ;

new_placement:
                    '(' expression_list ')'
                    ;

new_type_id:
                    type_specifier_seq new_declarator_opt
                    ;

new_declarator_opt:
                    /* empty */
                    | new_declarator
                    ;

new_declarator:
                    ptr_operator new_declarator_opt
                    | noptr_new_declarator
                    ;

noptr_new_declarator:
                    '[' expression ']' attribute_specifier_seq_opt
                    | noptr_new_declarator '[' constant_expression ']' attribute_specifier_seq_opt
                    ;

new_initializer_opt:
                    /* empty */
                    | new_initializer
                    ;

new_initializer:
                    '(' expression_list_opt ')'
                    | braced_init_list
                    ;

scope_resolution_opt:
                    /* empty */
                    | SCOPE_RESOLUTION
                    ;

expression_list_opt:
                    /* empty */
                    | expression_list
                    ;

attribute_specifier_seq_opt:
                    /* empty */
                    | attribute_specifier_seq
                    ;

delete_expression:
                    scope_resolution_opt DELETE cast_expression
                    | scope_resolution_opt DELETE '[' ']' cast_expression
                    ;

noexcept_expression:	 
 	                noexcept '(' expression ')'
                    ; 

scope_resolution_opt:
                    /* empty */
                    | SCOPE_RESOLUTION
                    ;

cast_expression:
                    unary_expression
                    | '(' type_id ')' cast_expression
                    ;

pm_expression:
                    cast_expression
                    | pm_expression '.' '*' cast_expression
                    | pm_expression PTR_OP '*' cast_expression
                    ;

multiplicative_expression:
                    pm_expression
                    | multiplicative_expression '*' pm_expression
                    | multiplicative_expression '/' pm_expression
                    | multiplicative_expression '%' pm_expression
                    ;

additive_expression:	 
                    multiplicative_expression
                    |additive_expression '+' multiplicative_expression
                    |additive_expression '-' multiplicative_expression
                    ;

shift_expression:
                    additive_expression
                    | shift_expression LEFT_OP additive_expression
                    | shift_expression RIGHT_OP additive_expression
                    ;

relational_expression:
                    shift_expression
                    | relational_expression '<' shift_expression
                    | relational_expression '>' shift_expression
                    | relational_expression LE_OP shift_expression
                    | relational_expression GE_OP shift_expression
                    ;

equality_expression:
                    relational_expression
                    | equality_expression EQ_OP relational_expression
                    | equality_expression NE_OP relational_expression
                    ;

and_expression:
                    equality_expression
                    | and_expression '&' equality_expression
                    ;

exclusive_or_expression:
                    and_expression
                    | exclusive_or_expression '^' and_expression
                    ;

inclusive_or_expression:
                    exclusive_or_expression
                    | inclusive_or_expression '|' exclusive_or_expression
                    ;

logical_and_expression:
                    inclusive_or_expression
                    | logical_and_expression AND_OP inclusive_or_expression
                    ;

logical_or_expression:
                    logical_and_expression
                    | logical_or_expression OR_OP logical_and_expression
                    ;

conditional_expression:
                    logical_or_expression
                    | logical_or_expression '?' expression ':' assignment_expression
                    ;

assignment_expression:
                    conditional_expression
                    | logical_or_expression assignment_operator initializer_clause
                    ;

assignment_operator:
                    '='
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
expression:	 
                    assignment_expression
                    |expression ',' assignment_expression
                    ; 	

constant_expression:	 
                    conditional_expression
                    ;

statement:
                    labeled_statement
                    | attribute_specifier_seq_opt expression_statement
                    | attribute_specifier_seq_opt compound_statement
                    | attribute_specifier_seq_opt selection_statement
                    | attribute_specifier_seq_opt iteration_statement
                    | attribute_specifier_seq_opt jump_statement
                    | declaration_statement
                    ;

labeled_statement:
                    attribute_specifier_seq_opt IDENTIFIER ':' statement
                    | attribute_specifier_seq_opt CASE constant_expression ':' statement
                    | attribute_specifier_seq_opt DEFAULT ':' statement
                    ;

expression_statement:
                    expression_opt ';'
                    ;

compound_statement:
                    '{' statement_seq_opt '}'
                    ;

statement_seq:
                    statement
                    | statement_seq statement
                    ;

selection_statement:
                    IF '(' condition ')' statement
                    | IF '(' condition ')' statement ELSE statement
                    | SWITCH '(' condition ')' statement
                    ;

condition:
                    expression
                    | attribute_specifier_seq_opt decl_specifier_seq declarator '=' initializer_clause
                    | attribute_specifier_seq_opt decl_specifier_seq declarator braced_init_list
                    ;

iteration_statement:
                    WHILE '(' condition ')' statement
                    | DO statement WHILE '(' expression ')' ';'
                    | FOR '(' for_init_statement condition_opt ';' expression_opt ')' statement
                    | FOR '(' for_range_declaration ':' for_range_initializer ')' statement
                    ;

for_init_statement:
                    expression_statement
                    | simple_declaration
                    ;

for_range_declaration:
                    attribute_specifier_seq_opt type_specifier_seq declarator
                    ;

for_range_initializer:
                    expression
                    | braced_init_list
                    ;

jump_statement:
                    BREAK ';'
                    | CONTINUE ';'
                    | RETURN expression_opt ';'
                    | RETURN braced_init_list_opt ';'
                    | GOTO IDENTIFIER ';'
                    ;

declaration_statement:
                    block_declaration
                    ;


attribute_specifier_seq_opt:
                    /* empty */
                    | attribute_specifier_seq
                    ;

expression_opt:
                    /* empty */
                    | expression
                    ;

statement_seq_opt:
                    /* empty */
                    | statement_seq
                    ;

condition_opt:
                    /* empty */
                    | condition
                    ;

braced_init_list_opt:
                    /* empty */
                    | braced_init_list
                    ;

declaration_seq:
                    declaration
                    | declaration_seq declaration
                    ;

declaration:
                    block_declaration
                    | function_definition
                    | template_declaration
                    | explicit_instantiation
                    | explicit_specialization
                    | linkage_specification
                    | namespace_definition
                    | empty_declaration
                    | attribute_declaration
                    ;

block_declaration:
                    simple_declaration
                    | asm_definition
                    | namespace_alias_definition
                    | using_declaration
                    | using_directive
                    | static_assert_declaration
                    | alias_declaration
                    | opaque_enum_declaration
                    ;

alias_declaration:
                    USING IDENTIFIER '=' type_id ';'
                    ;

simple_declaration:
                    attribute_specifier_seq_opt decl_specifier_seq_opt init_declarator_list_opt ';'
                    ;

static_assert_declaration:
                    STATIC_ASSERT '(' constant_expression ',' string_literal ')' ';'
                    ;

empty_declaration:
                    ';'
                    ;

attribute_declaration:
                    attribute_specifier_seq ';'
                    ;

decl_specifier:
                    storage_class_specifier
                    | type_specifier
                    | function_specifier
                    | FRIEND
                    | TYPEDEF
                    | CONSTEXPR
                    ;

decl_specifier_seq:
                    decl_specifier attribute_specifier_seq_opt
                    | decl_specifier decl_specifier_seq
                    ;

storage_class_specifier:
                    REGISTER
                    | STATIC
                    | THREAD_LOCAL
                    | EXTERN
                    | MUTABLE
                    ;

function_specifier:
                    INLINE
                    | VIRTUAL
                    | EXPLICIT
                    ;

typedef_name:
                    IDENTIFIER
                    ;

type_specifier:
                    trailing_type_specifier
                    | class_specifier
                    | enum_specifier
                    ;

trailing_type_specifier:
                    simple_type_specifier
                    | elaborated_type_specifier
                    | typename_specifier
                    | cv_qualifier
                    ;

type_specifier_seq:
                    type_specifier attribute_specifier_seq_opt
                    | type_specifier type_specifier_seq
                    ;

trailing_type_specifier_seq:
                    trailing_type_specifier attribute_specifier_seq_opt
                    | trailing_type_specifier trailing_type_specifier_seq
                    ;

simple_type_specifier:
                    SCOPE_RESOLUTION_opt nested_name_specifier_opt type_name
                    | SCOPE_RESOLUTION_opt nested_name_specifier TEMPLATE simple_template_id
                    | CHAR
                    | CHAR16_T
                    | CHAR32_T
                    | WCHAR_T
                    | BOOL
                    | SHORT
                    | INT
                    | LONG
                    | SIGNED
                    | UNSIGNED
                    | FLOAT
                    | DOUBLE
                    | VOID
                    | AUTO
                    | decltype_specifier
                    ;

type_name:
                    class_name
                    | enum_name
                    | typedef_name
                    | simple_template_id
                    ;

decltype_specifier:
                    DECLTYPE '(' expression ')'
                    ;

elaborated_type_specifier:
                    class_key attribute_specifier_seq_opt SCOPE_RESOLUTION_opt nested_name_specifier_opt IDENTIFIER
                    | class_key SCOPE_RESOLUTION_opt nested_name_specifier_opt TEMPLATE_opt simple_template_id
                    | ENUM SCOPE_RESOLUTION_opt nested_name_specifier_opt IDENTIFIER
                    ;

enum_name:
                    IDENTIFIER
                    ;

enum_specifier:
                    enum_head '{' enumerator_list_opt '}'
                    | enum_head '{' enumerator_list ',' '}'
                    ;

enum_head:
                    enum_key attribute_specifier_seq_opt IDENTIFIER_opt enum_base_opt
                    | enum_key attribute_specifier_seq_opt nested_name_specifier IDENTIFIER enum_base_opt
                    ;

opaque_enum_declaration:
                    enum_key attribute_specifier_seq_opt IDENTIFIER enum_base_opt ';'
                    ;

enum_key:
                    ENUM
                    | ENUM CLASS
                    | ENUM STRUCT
                    ;

enum_base:
                    ':' type_specifier_seq
                    ;

enumerator_list:
                    enumerator_definition
                    | enumerator_list ',' enumerator_definition
                    ;

enumerator_definition:
                    enumerator
                    | enumerator '=' constant_expression
                    ;

enumerator:
                    IDENTIFIER
                    ;

/* Optional Rules */
attribute_specifier_seq_opt:
                    /* empty */
                    | attribute_specifier_seq
                    ;

decl_specifier_seq_opt:
                    /* empty */
                    | decl_specifier_seq
                    ;

init_declarator_list_opt:
                    /* empty */
                    | init_declarator_list
                    ;

SCOPE_RESOLUTION_opt:
                    /* empty */
                    | SCOPE_RESOLUTION
                    ;

nested_name_specifier_opt:
                    /* empty */
                    | nested_name_specifier
                    ;

TEMPLATE_opt:
                    /* empty */
                    | TEMPLATE
                    ;

IDENTIFIER_opt:
                    /* empty */
                    | IDENTIFIER
                    ;

enum_base_opt:
                    /* empty */
                    | enum_base
                    ;

enumerator_list_opt:
                    /* empty */
                    | enumerator_list
                    ;
namespace_name:
                    original_namespace_name
                    | namespace_alias;

original_namespace_name:
                    IDENTIFIER;

namespace_definition:
                    named_namespace_definition
                    | unnamed_namespace_definition;

named_namespace_definition:
                    original_namespace_definition
                    | extension_namespace_definition;

original_namespace_definition:
                    INLINE_OPT NAMESPACE IDENTIFIER '{' namespace_body '}';

extension_namespace_definition:
                    INLINE_OPT NAMESPACE original_namespace_name '{' namespace_body '}';

unnamed_namespace_definition:
                    INLINE_OPT NAMESPACE '{' namespace_body '}';

namespace_body:
                    declaration_seq_opt;

namespace_alias:
   IDENTIFIER;

namespace_alias_definition:
    NAMESPACE IDENTIFIER '=' qualified_namespace_specifier ';';

COLON_OPT:
         
         | ':'
         ;

qualified_namespace_specifier:
    COLON_OPT nested_name_specifier_opt namespace_name;

using_declaration:
    USING typename_opt COLON_OPT nested_name_specifier unqualified_id ';'
    | USING ':' unqualified_id ';';

using_directive:
    attribute_specifier_seq_opt USING NAMESPACE COLON_OPT nested_name_specifier_opt namespace_name ';';

COLON_OPT:

    |':'
    ;

asm_definition:
    ASM '(' STRING_LITERAL ')' ';';

linkage_specification:
    EXTERN STRING_LITERAL '{' declaration_seq_opt '}'
    | EXTERN STRING_LITERAL declaration;

attribute_specifier_seq:
    attribute_specifier
    | attribute_specifier_seq attribute_specifier;

attribute_specifier:
    '[''[' attribute_list ']'']'
    | alignment_specifier;

alignment_specifier:
    ALIGNAS '(' type_id ellipsis_opt ')'
    | ALIGNAS '(' assignment_expression ellipsis_opt ')';

attribute_list:
    attribute_opt
    | attribute_list ',' attribute_opt
    | attribute ELLIPSIS
    | attribute_list ',' attribute ELLIPSIS;

attribute_opt:

    | attribute
    ;

attribute:
    attribute_token attribute_argument_clause_opt;

attribute_token:
    IDENTIFIER
    | attribute_scoped_token;

attribute_scoped_token:
    attribute_namespace '::' IDENTIFIER;

attribute_namespace:
    IDENTIFIER;

attribute_argument_clause:
    '(' balanced_token_seq ')';

balanced_token_seq:
    balanced_token
    | balanced_token_seq balanced_token;

balanced_token:
    '(' balanced_token_seq ')'
    | '[' balanced_token_seq ']'
    | '{' balanced_token_seq '}'
    | TOKEN;

init_declarator_list
    : init_declarator
    | init_declarator_list ',' init_declarator
    ;

init_declarator
    : declarator initializer_opt
    ;

initializer_opt:

    |initializer
    ;

declarator
    : ptr_declarator
    | noptr_declarator parameters_and_qualifiers trailing_return_type
    ;

ptr_declarator
    : noptr_declarator
    | ptr_operator ptr_declarator
    ;

noptr_declarator
    : declarator_id attribute_specifier_seq_opt
    | noptr_declarator parameters_and_qualifiers
    | noptr_declarator '[' constant_expression_opt ']' attribute_specifier_seq_opt
    | '(' ptr_declarator ')'
    ;

constant_expression_opt:

    |constant_expression
    ;

parameters_and_qualifiers
    : '(' parameter_declaration_clause ')' attribute_specifier_seq_opt cv_qualifier_seq_opt ref_qualifier_opt 
    ;

ref_qualifier_opt:

    |ref_qualifier
    ;



trailing_return_type
    : "->" trailing_type_specifier_seq abstract_declarator_opt
    ;

abstract_declarator_opt:

    |abstract_declarator
    ;

ptr_operator
    : '*' attribute_specifier_seq_opt cv_qualifier_seq_opt
    | '&' attribute_specifier_seq_opt
    | "&&" attribute_specifier_seq_opt
    | SCOPE_RESOLUTION nested_name_specifier '*' attribute_specifier_seq_opt cv_qualifier_seq_opt
    ;

cv_qualifier_seq_opt:
    
    |cv_qualifier_seq
    ;

cv_qualifier_seq
    : cv_qualifier
    | cv_qualifier cv_qualifier_seq
    ;

cv_qualifier
    : CONST
    | VOLATILE
    ;

ref_qualifier
    : '&'
    | "&&"
    ;

declarator_id
    : ellipsis_opt id_expression
    | SCOPE_RESOLUTION_opt nested_name_specifier_opt IDENTIFIER
    ;

type_id
    : type_specifier_seq abstract_declarator_opt
    ;

abstract_declarator
    : ptr_abstract_declarator
    | noptr_abstract_declarator_opt parameters_and_qualifiers trailing_return_type
    | ELLIPSIS
    ;

ptr_abstract_declarator
    : noptr_abstract_declarator
    | ptr_operator ptr_abstract_declarator_opt
    ;

ptr_abstract_declarator_opt:

    |ptr_abstract_declarator
    ;

noptr_abstract_declarator
    : noptr_abstract_declarator_opt parameters_and_qualifiers
    | noptr_abstract_declarator_opt '[' constant_expression ']' attribute_specifier_seq_opt
    | '(' ptr_abstract_declarator ')'
    ;

noptr_abstract_declarator_opt:

    |noptr_abstract_declarator
    ;

parameter_declaration_clause:
    parameter_declaration_list_opt ellipsis_opt
    | parameter_declaration_list ',' ELLIPSIS;

parameter_declaration_list_opt:

    |parameter_declaration_list
    ;

parameter_declaration_list:
    parameter_declaration
    | parameter_declaration_list ',' parameter_declaration;

parameter_declaration:
    attribute_specifier_seq_opt decl_specifier_seq declarator
    | attribute_specifier_seq_opt decl_specifier_seq declarator '=' initializer_clause
    | attribute_specifier_seq_opt decl_specifier_seq abstract_declarator_opt
    | attribute_specifier_seq_opt decl_specifier_seq abstract_declarator_opt '=' initializer_clause;

function_definition:
    attribute_specifier_seq_opt decl_specifier_seq_opt declarator function_body
    | attribute_specifier_seq_opt decl_specifier_seq_opt declarator '=' DEFAULT ';'
    | attribute_specifier_seq_opt decl_specifier_seq_opt declarator '=' DELETE ';';

ctor_initializer_opt:
     
    | ctor_initializer
    ;

function_body:
    ctor_initializer_opt compound_statement
    ;

initializer:
    brace_or_equal_initializer
    | '(' expression_list ')';

brace_or_equal_initializer:
    '=' initializer_clause
    | braced_init_list;

initializer_clause:
    assignment_expression
    | braced_init_list;

initializer_list:
    initializer_clause ellipsis_opt
    | initializer_list ',' initializer_clause ellipsis_opt;

braced_init_list:
    '{' initializer_list ',' OPT '}'
    | '{' '}' ;

OPT:
    ;

namespace_name:
    original_namespace_name
  | namespace_alias
  ;

original_namespace_name:
    IDENTIFIER
  ;

namespace_definition:
    named_namespace_definition
  | unnamed_namespace_definition
  ;

named_namespace_definition:
    original_namespace_definition
  | extension_namespace_definition
  ;

original_namespace_definition:
    inline_opt NAMESPACE IDENTIFIER '{' namespace_body '}'
  ;

extension_namespace_definition:
    inline_opt NAMESPACE original_namespace_name '{' namespace_body '}'
  ;

unnamed_namespace_definition:
    inline_opt NAMESPACE '{' namespace_body '}'
  ;

namespace_body:
    declaration_seq_opt
  ;

namespace_alias:
    IDENTIFIER
  ;

namespace_alias_definition:
    NAMESPACE IDENTIFIER '=' qualified_namespace_specifier ';'
  ;

qualified_namespace_specifier:
    scope_resolution_opt nested_name_specifier_opt namespace_name
  ;

using_declaration:
    USING typename_opt scope_resolution_opt nested_name_specifier unqualified_id ';'
  | USING scope_resolution_opt unqualified_id ';'
  ;

using_directive:
    attribute_specifier_seq_opt USING NAMESPACE scope_resolution_opt nested_name_specifier_opt namespace_name ';'
  ;

asm_definition:
    ASM '(' string_literal ')' ';'
  ;

linkage_specification:
    EXTERN string_literal '{' declaration_seq_opt '}'
  | EXTERN string_literal declaration
  ;

attribute_specifier_seq:
    attribute_specifier
  | attribute_specifier_seq attribute_specifier
  ;

attribute_specifier:
    '[' '[' attribute_list ']' ']' 
  | alignment_specifier
  ;

alignment_specifier:
    ALIGNAS '(' type_id ellipsis_opt ')'
  | ALIGNAS '(' assignment_expression ellipsis_opt ')'
  ;

attribute_list:
    attribute_opt
  | attribute_list ',' attribute_opt
  | attribute ELLIPSIS
  | attribute_list ',' attribute ELLIPSIS
  ;

attribute:
    attribute_token attribute_argument_clause_opt
  ;

attribute_argument_clause_opt:

    |attribute_argument_clause
    ;

attribute_token:
    IDENTIFIER
  | attribute_scoped_token
  ;

attribute_scoped_token:
    attribute_namespace SCOPE_RESOLUTION IDENTIFIER
  ;

attribute_namespace:
    IDENTIFIER
  ;

attribute_argument_clause:
    '(' balanced_token_seq ')'
  ;

balanced_token_seq:
    balanced_token
  | balanced_token_seq balanced_token
  ;

balanced_token:
    '(' balanced_token_seq ')'
  | '[' balanced_token_seq ']'
  | '{' balanced_token_seq '}'
  | token
  ;

initializer:
    brace_or_equal_initializer
  | '(' expression_list ')'
  ;

brace_or_equal_initializer:
    '=' initializer_clause
  | braced_init_list
  ;

initializer_clause:
    assignment_expression
  | braced_init_list
  ;

initializer_list:
    initializer_clause ellipsis_opt
  | initializer_list ',' initializer_clause ellipsis_opt
  ;

braced_init_list:
    '{' initializer_list ',' opt '}'
  | '{' '}'
  ;

/* Optional Rules */
inline_opt:
    /* empty */
  | INLINE
  ;

declaration_seq_opt:
    /* empty */
  | declaration_seq
  ;

scope_resolution_opt:
    /* empty */
  | SCOPE_RESOLUTION
  ;

nested_name_specifier_opt:
    /* empty */
  | nested_name_specifier
  ;

typename_opt:
    /* empty */
  | TYPENAME
  ;

attribute_specifier_seq_opt:
    /* empty */
  | attribute_specifier_seq
  ;

ellipsis_opt:
    /* empty */
  | ELLIPSIS
  ;

opt:
    /* empty */
  ;

class_name:
    IDENTIFIER
    | simple_template_id
    ;

class_specifier:
    class_head '{' member_specification_opt '}'
    ;

member_specification_opt:

    |member_specification
    ;

class_head:
    class_key attribute_specifier_seq_opt class_head_name class_virt_specifier_seq_opt base_clause_opt
    | class_key attribute_specifier_seq_opt base_clause_opt
    ;

class_head_name:
    nested_name_specifier_opt class_name
    ;

class_virt_specifier_seq_opt:

    |class_virt_specifier_seq
    ;

class_virt_specifier_seq:
    class_virt_specifier
    | class_virt_specifier_seq class_virt_specifier
    ;

class_virt_specifier:
    FINAL
    ;

class_key:
    CLASS
    | STRUCT
    | UNION
    ;

member_specification:
    member_declaration member_specification_opt
    | access_specifier ':' member_specification_opt
    ;

member_declaration:
    attribute_specifier_seq_opt decl_specifier_seq_opt member_declarator_list_opt ';'
    | function_definition ';'opt
    | using_declaration
    | static_assert_declaration
    | template_declaration
    | alias_declaration
    ;

member_declarator_list_opt:

    |member_declarator_list
    ;

member_declarator_list:
    member_declarator
    | member_declarator_list ',' member_declarator
    ;

member_declarator:
    declarator virt_specifier_seq_opt pure_specifier_opt
    | declarator virt_specifier_seq_opt brace_or_equal_initializer_opt
    | identifier_opt attribute_specifier_seq_opt virt_specifier_seq_opt ':' constant_expression
    ;

virt_specifier_seq_opt:

    |virt_specifier_seq
    ;

identifier_opt:
    |identifier
    ;

brace_or_equal_initializer_opt:
    
    | brace_or_equal_initializer
    ;

pure_specifier_opt:
    
    | pure_specifier
    ;

virt_specifier_seq:
    virt_specifier
    | virt_specifier_seq virt_specifier
    ;

virt_specifier:
    OVERRIDE
    | FINAL
    | NEW
    ;

pure_specifier:
    '=' '0'
    ;

base_clause:
    ':' base_specifier_list
    ;

base_specifier_list:
    base_specifier ellipsis_opt
    | base_specifier_list ',' base_specifier ellipsis_opt
    ;

base_specifier:
    attribute_specifier_seq_opt base_type_specifier
    | attribute_specifier_seq_opt VIRTUAL access_specifier_opt base_type_specifier
    | attribute_specifier_seq_opt access_specifier VIRTUAL_opt base_type_specifier
    ;

access_specifier_opt:

    | access_specifier
    ;

class_or_decltype:
    SCOPE_RESOLUTION_opt nested_name_specifier_opt class_name
    | decltype_specifier
    ;

base_type_specifier:
    class_or_decltype
    ;

access_specifier:
    PRIVATE
    | PROTECTED
    | PUBLIC
    ;

conversion_function_id:
    OPERATOR conversion_type_id
    ;

conversion_type_id:
    type_specifier_seq conversion_declarator_opt
    ;

conversion_declarator:
    ptr_operator conversion_declarator_opt
    ;

conversion_declarator_opt:

    |conversion_declarator
    ;

ctor_initializer:
    ':' mem_initializer_list
    ;

mem_initializer_list:
    mem_initializer ellipsis_opt
    | mem_initializer ',' mem_initializer_list ellipsis_opt
    ;

mem_initializer:
    mem_initializer_id '(' expression_list_opt ')'
    | mem_initializer_id braced_init_list
    ;

mem_initializer_id:
    class_or_decltype
    | IDENTIFIER
    ;

template_declaration:
    TEMPLATE '<' template_parameter_list '>' declaration
    ;

template_parameter_list:
    template_parameter
    | template_parameter_list ',' template_parameter
    ;

template_parameter:
    type_parameter
    | parameter_declaration
    ;

type_parameter:
    CLASS ellipsis_opt IDENTIFIERopt
    | CLASS IDENTIFIERopt '=' type_id
    | TYPENAME ellipsis_opt IDENTIFIERopt
    | TYPENAME IDENTIFIERopt '=' type_id
    | TEMPLATE '<' template_parameter_list '>' CLASS ellipsis_opt IDENTIFIERopt
    | TEMPLATE '<' template_parameter_list '>' CLASS IDENTIFIERopt '=' id_expression
    ;

IDENTIFIERopt:

    |IDENTIFIER
    ;

simple_template_id:
    template_name '<' template_argument_listopt '>'
    ;

template_id:
    simple_template_id
    | operator_function_id '<' template_argument_listopt '>'
    | literal_operator_id '<' template_argument_listopt '>'
    ;

template_argument_listopt:

    |template_argument
    ;

template_name:
    IDENTIFIER
    ;

template_argument_list:
    template_argument ellipsis_opt
    | template_argument_list ',' template_argument ellipsis_opt
    ;

template_argument:
    constant_expression
    | type_id
    | id_expression
    ;

typename_specifier:
    TYPENAME SCOPE_RESOLUTION_opt nested_name_specifier IDENTIFIER
    | TYPENAME SCOPE_RESOLUTION_opt nested_name_specifier TEMPLATE_opt simple_template_id
    ;

explicit_instantiation:
    EXTERNopt TEMPLATE declaration
    ;

explicit_specialization:
    TEMPLATE '<' '>' declaration
    ;

operator_function_id:
    OPERATOR overloadable_operator
    | OPERATOR overloadable_operator '<' template_argument_listopt '>'
    ;

overloadable_operator:
    NEW
    | DELETE
    | NEW '[' ']'
    | DELETE '[' ']'
    | '+'
    | '-'
    | '*'
    | '/'
    | '%'
    | '^'
    | '&'
    | '|'
    | '~'
    | '!'
    | '='
    | '<'
    | '>'
    | ADD_ASSIGN
    | SUB_ASSIGN
    | MUL_ASSIGN
    | DIV_ASSIGN
    | MOD_ASSIGN
    | XOR_ASSIGN
    | AND_ASSIGN
    | OR_ASSIGN
    | LEFT_OP
    | RIGHT_OP
    | RIGHT_ASSIGN
    | LEFT_ASSIGN
    | EQ_OP
    | NE_OP
    | LE_OP
    | GE_OP
    | AND_OP
    | OR_OP
    | INC_OP
    | DEC_OP
    | ','
    | PTR_OP
    | POINTER_MEMBER_ACCESS
    | MEMBER_POINTER_ACCESS
    | '(' ')'
    | '[' ']'
    ;


%%

void yyerror(const char *s) {
    cerr << "Syntax Error: " << s << endl;
}

int main() {
    printf("------------------------------------------------------\n");
    printf("%-25s %-25s\n", "Lexeme", "Token");
    printf("------------------------------------------------------\n");
    yyparse();
    printf("------------------------------------------------------\n");
    return 0;
}
