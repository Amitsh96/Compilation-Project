%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int yylex();
extern int yylineno;
extern char* yytext;
void yyerror(const char* msg);

ASTNode* root = NULL;
%}

%union {
    int intval;
    double realval;
    char charval;
    char* strval;
    ASTNode* node;
}

/* Token declarations */
%token <strval> ID PARAMETER STRING_LITERAL
%token <intval> INTEGER TRUE_KW FALSE_KW
%token <realval> REAL_LITERAL
%token <charval> CHARACTER

/* Keywords */
%token BOOL CHAR INT REAL STRING INT_PTR CHAR_PTR REAL_PTR
%token IF ELIF ELSE WHILE FOR DO VAR TYPE RETURN RETURNS NULL_KW
%token BEGIN_KW END DEF CALL AND NOT OR

/* Operators */
%token EQ NE GE LE

/* Non-terminal types */
%type <node> program function_list function parameter_list parameter
%type <node> return_spec var_decl_list var_decl
%type <node> type_spec statement_list statement statement_block
%type <node> expression assignment if_statement while_statement
%type <node> do_while_statement for_statement call_statement return_statement
%type <node> expression_list

/* Operator precedence and associativity */
%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/'
%right NOT UMINUS
%left '(' ')'
%nonassoc IF
%nonassoc ELSE

%start program

%%

program: function_list { root = create_code_node($1); $$ = root; }
       ;

function_list: function { $$ = create_list_node($1); }
             | function_list function { $$ = append_to_list($1, $2); }
             ;

function: DEF ID '(' parameter_list ')' ':' statement_block
          { $$ = create_func_node($2, $4, NULL, NULL, $7); }
        | DEF ID '(' ')' ':' return_spec statement_block
          { $$ = create_func_node($2, NULL, $6, NULL, $7); }
        | DEF ID '(' parameter_list ')' ':' return_spec statement_block
          { $$ = create_func_node($2, $4, $7, NULL, $8); }
        | DEF ID '(' ')' ':' statement_block
          { $$ = create_func_node($2, NULL, NULL, NULL, $6); }
        | error ';'
          { 
            yyerror("Invalid function definition");
            $$ = NULL; 
          }
        ;

parameter_list: parameter { $$ = create_pars_node($1); }
              | parameter_list ';' parameter { $$ = append_param($1, $3); }
              ;

parameter: PARAMETER type_spec ':' ID { $$ = create_param_node($1, $2, $4); }
         ;

return_spec: RETURNS type_spec { $$ = $2; }
           ;

var_decl_list: var_decl { $$ = create_list_node($1); }
             | var_decl_list var_decl { $$ = append_to_list($1, $2); }
             ;

var_decl: TYPE type_spec ':' ID ';' { $$ = create_var_decl($2, $4); }
        | TYPE type_spec ':' ID ':' expression ';' { $$ = create_var_decl_init($2, $4, $6); }
        | TYPE type_spec ':' ID ',' ID ';' 
          { $$ = create_simple_multi_var_decl($2, $4, $6); }
        | TYPE type_spec ':' ID '[' INTEGER ']' ';' 
          { $$ = create_array_decl($2, $4, $6); }
        | TYPE type_spec ':' ID '[' INTEGER ']' ',' ID '[' INTEGER ']' ';'
          { $$ = create_multi_array_decl($2, $4, $6, $9, $11); }
        | TYPE type_spec ':' ID ':' expression ',' ID ':' expression ',' ID ';'
          { $$ = create_triple_var_init_decl($2, $4, $6, $8, $10, $12); }
        | TYPE type_spec ':' ID ':' expression ',' ID ';'
          { $$ = create_mixed_var_decl($2, $4, $6, $8); }
        ;

type_spec: BOOL { $$ = create_type_node("bool"); }
         | CHAR { $$ = create_type_node("char"); }
         | INT { $$ = create_type_node("int"); }
         | REAL { $$ = create_type_node("real"); }
         | STRING { $$ = create_type_node("string"); }
         | INT_PTR { $$ = create_type_node("int*"); }
         | CHAR_PTR { $$ = create_type_node("char*"); }
         | REAL_PTR { $$ = create_type_node("real*"); }
         ;

statement_list: statement { $$ = create_list_node($1); }
              | statement_list statement { $$ = append_to_list($1, $2); }
              ;

statement: assignment { $$ = $1; }
         | if_statement { $$ = $1; }
         | while_statement { $$ = $1; }
         | do_while_statement { $$ = $1; }
         | for_statement { $$ = $1; }
         | call_statement { $$ = $1; }
         | return_statement { $$ = $1; }
         | statement_block { $$ = $1; }
         | function { $$ = $1; }
         | error ';'
           { 
             yyerror("Invalid statement");
             $$ = NULL; 
           }
         ;

statement_block: BEGIN_KW statement_list END { $$ = create_block_node(NULL, $2); }
               | VAR var_decl_list BEGIN_KW statement_list END 
                 { $$ = create_block_node($2, $4); }
               ;

assignment: ID '=' expression ';' { $$ = create_assignment_node($1, $3); }
          | ID '[' expression ']' '=' expression ';' 
            { $$ = create_array_assign_node($1, $3, $6); }
          ;

if_statement: IF expression ':' statement %prec IF
              { $$ = create_if_node($2, $4, NULL); }
            | IF expression ':' statement ELSE ':' statement
              { $$ = create_if_else_node($2, $4, $7); }
         ;

while_statement: WHILE expression ':' statement 
                { $$ = create_while_node($2, $4); }
               ;

do_while_statement: DO ':' statement WHILE expression ';'
                   { $$ = create_do_while_node($3, $5); }
                  ;

for_statement: FOR '(' assignment expression ';' assignment ')' ':' statement
              { $$ = create_for_node($3, $4, $6, $9); }
             ;

call_statement: CALL ID '(' expression_list ')' ';' 
               { $$ = create_call_node($2, $4); }
              | CALL ID '(' ')' ';' 
               { $$ = create_call_node($2, NULL); }
              ;

return_statement: RETURN expression ';' { $$ = create_return_node($2); }
                | RETURN ';' { $$ = create_return_node(NULL); }
                ;

expression_list: expression { $$ = create_list_node($1); }
               | expression_list ',' expression { $$ = append_to_list($1, $3); }
               ;

expression: expression '+' expression { $$ = create_binary_op('+', $1, $3); }
          | expression '-' expression { $$ = create_binary_op('-', $1, $3); }
          | expression '*' expression { $$ = create_binary_op('*', $1, $3); }
          | expression '/' expression { $$ = create_binary_op('/', $1, $3); }
          | expression EQ expression { $$ = create_binary_op(EQ, $1, $3); }
          | expression NE expression { $$ = create_binary_op(NE, $1, $3); }
          | expression '>' expression { $$ = create_binary_op('>', $1, $3); }
          | expression '<' expression { $$ = create_binary_op('<', $1, $3); }
          | expression GE expression { $$ = create_binary_op(GE, $1, $3); }
          | expression LE expression { $$ = create_binary_op(LE, $1, $3); }
          | expression AND expression { $$ = create_binary_op(AND, $1, $3); }
          | expression OR expression { $$ = create_binary_op(OR, $1, $3); }
          | NOT expression { $$ = create_unary_op(NOT, $2); }
          | '-' expression %prec UMINUS { $$ = create_unary_op('-', $2); }
          | '(' expression ')' { $$ = $2; }
          | ID { $$ = create_id_node($1); }
          | ID '[' expression ']' { $$ = create_array_access_node($1, $3); }
          | '|' ID '|' { $$ = create_string_length_node($2); }
          | INTEGER { $$ = create_int_literal($1); }
          | REAL_LITERAL { $$ = create_real_literal($1); }
          | STRING_LITERAL { $$ = create_string_literal($1); }
          | CHARACTER { $$ = create_char_literal($1); }
          | TRUE_KW { $$ = create_bool_literal($1); }
          | FALSE_KW { $$ = create_bool_literal($1); }
          | NULL_KW { $$ = create_null_literal(); }
          | '&' ID { $$ = create_address_node($2); }
          | '*' expression { $$ = create_deref_node($2); }
          | CALL ID '(' expression_list ')' { $$ = create_call_node($2, $4); }
          | CALL ID '(' ')' { $$ = create_call_node($2, NULL); }
          ;

%%

void yyerror(const char* msg) {
    fprintf(stderr, "\n❌ SYNTAX ERROR:\n");
    fprintf(stderr, "   Line %d: %s\n", yylineno, msg);
    fprintf(stderr, "   Near token: '%s'\n", yytext);
    fprintf(stderr, "   Context: Check syntax around this position\n\n");
}

void syntax_error(const char* expected, const char* found) {
    fprintf(stderr, "\n❌ PARSING ERROR:\n");
    fprintf(stderr, "   Line %d: Expected %s but found %s\n", 
            yylineno, expected, found);
    fprintf(stderr, "   Suggestion: Check the syntax specification\n\n");
}

void semantic_error(const char* msg, int line) {
    fprintf(stderr, "\n❌ SEMANTIC ERROR:\n");
    fprintf(stderr, "   Line %d: %s\n", line, msg);
    fprintf(stderr, "   Check variable declarations and types\n\n");
}

void print_parse_success() {
    printf("✅ PARSING SUCCESSFUL:\n");
    printf("   All syntax checks passed\n");
    printf("   AST generated successfully\n\n");
}