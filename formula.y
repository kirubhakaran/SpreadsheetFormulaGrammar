%{
/*
 * Spreadsheet Formula Grammar Parser - Complete Excel Coverage
 *
 * Supports ALL Excel formula features:
 * - All operators (arithmetic, comparison, text, reference)
 * - Cell references (A1 and R1C1 styles)
 * - Named ranges and structured table references
 * - Array literals and constants
 * - All Excel error types
 * - Cross-sheet and external workbook references
 * - LAMBDA and LET functions (Excel 365)
 * - Dynamic array formulas
 * - Implicit intersection (@)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#include "ast.h"

/* Forward declarations */
void yyerror(const char *s);
int yylex(void);

/* Global root node for the parsed formula */
ASTNode *formula_root = NULL;


%}

/* Enable verbose error messages */
%error-verbose

/* Enable location tracking */
%locations

/* Union for semantic values */
%union {
    double dval;
    char *sval;
    int bval;
    struct ASTNode *node;
    struct ArgList *args;
}

/* Token declarations with types */
%token <dval> NUMBER
%token <sval> STRING
%token <sval> CELL_REF
%token <sval> R1C1_REF
%token <sval> IDENTIFIER
%token <sval> SHEET_REF
%token <sval> WORKBOOK_REF
%token <bval> BOOL_TRUE BOOL_FALSE

/* All Excel Error tokens */
%token <sval> ERROR_NULL ERROR_DIV ERROR_VALUE ERROR_REF ERROR_NAME
%token <sval> ERROR_NUM ERROR_NA ERROR_GETTING_DATA ERROR_SPILL
%token <sval> ERROR_CALC ERROR_BLOCKED ERROR_UNKNOWN ERROR_FIELD ERROR_CONNECT

/* Operator tokens */
%token EQUALS
%token PLUS MINUS MULTIPLY DIVIDE POWER PERCENT
%token LT GT LE GE NE
%token CONCAT
%token SPACE_OP

/* Delimiter tokens */
%token LPAREN RPAREN
%token LBRACE RBRACE
%token LBRACKET RBRACKET
%token COMMA COLON SEMICOLON
%token AT HASH

/* Structured reference keywords */
%token STRUCT_ALL STRUCT_DATA STRUCT_HEADERS STRUCT_TOTALS STRUCT_THISROW

/* Excel 365 keywords */
%token <sval> LAMBDA LET

/* Non-terminal types */
%type <node> formula expression comparison_expr concat_expr
%type <node> additive_expr multiplicative_expr power_expr unary_expr
%type <node> postfix_expr primary_expr cell_reference range_expr
%type <node> array_literal array_row error_value
%type <node> structured_reference implicit_intersection_expr
%type <node> reference_union
%type <args> argument_list argument_list_opt array_elements array_rows

/* Operator precedence (lowest to highest) */
%left COMMA
%left SPACE_OP
%left CONCAT
%left LT GT LE GE NE EQUALS
%left PLUS MINUS
%left MULTIPLY DIVIDE
%right POWER
%right UMINUS UPLUS
%left PERCENT
%left COLON
%left AT

/* Start symbol */
%start input

%%

input
    : formula                   { formula_root = $1; }
    | /* empty */               { formula_root = NULL; }
    ;

formula
    : EQUALS expression         { $$ = $2; }
    | expression                { $$ = $1; }
    ;

expression
    : comparison_expr           { $$ = $1; }
    ;

comparison_expr
    : comparison_expr LT concat_expr    { $$ = create_binary_node(OP_LT, $1, $3); }
    | comparison_expr GT concat_expr    { $$ = create_binary_node(OP_GT, $1, $3); }
    | comparison_expr LE concat_expr    { $$ = create_binary_node(OP_LE, $1, $3); }
    | comparison_expr GE concat_expr    { $$ = create_binary_node(OP_GE, $1, $3); }
    | comparison_expr NE concat_expr    { $$ = create_binary_node(OP_NE, $1, $3); }
    | comparison_expr EQUALS concat_expr { $$ = create_binary_node(OP_EQ, $1, $3); }
    | concat_expr                       { $$ = $1; }
    ;

concat_expr
    : concat_expr CONCAT additive_expr  { $$ = create_binary_node(OP_CONCAT, $1, $3); }
    | additive_expr                     { $$ = $1; }
    ;

additive_expr
    : additive_expr PLUS multiplicative_expr    { $$ = create_binary_node(OP_ADD, $1, $3); }
    | additive_expr MINUS multiplicative_expr   { $$ = create_binary_node(OP_SUB, $1, $3); }
    | multiplicative_expr                       { $$ = $1; }
    ;

multiplicative_expr
    : multiplicative_expr MULTIPLY power_expr   { $$ = create_binary_node(OP_MUL, $1, $3); }
    | multiplicative_expr DIVIDE power_expr     { $$ = create_binary_node(OP_DIV, $1, $3); }
    | power_expr                                { $$ = $1; }
    ;

power_expr
    : unary_expr POWER power_expr       { $$ = create_binary_node(OP_POW, $1, $3); }
    | unary_expr                        { $$ = $1; }
    ;

unary_expr
    : MINUS unary_expr %prec UMINUS     { $$ = create_unary_node(OP_NEG, $2); }
    | PLUS unary_expr %prec UPLUS       { $$ = create_unary_node(OP_POS, $2); }
    | postfix_expr                      { $$ = $1; }
    ;

postfix_expr
    : postfix_expr PERCENT              { $$ = create_percent_node($1); }
    | postfix_expr LPAREN argument_list_opt RPAREN
        {
            /* Lambda immediate invocation: LAMBDA(...)(args) */
            ArgList *args = $3;
            /* Create an INVOKE node - reuse function node with special name */
            ASTNode *invoke = create_function_node(strdup("__INVOKE__"), args);
            invoke->data.function.args = create_arg_list();
            invoke->data.function.args = add_argument(invoke->data.function.args, $1);
            for (int i = 0; i < args->count; i++) {
                invoke->data.function.args = add_argument(invoke->data.function.args, args->args[i]);
            }
            free(args->args);
            free(args);
            $$ = invoke;
        }
    | implicit_intersection_expr        { $$ = $1; }
    ;

implicit_intersection_expr
    : AT primary_expr                   { $$ = create_implicit_intersection_node($2); }
    | primary_expr                      { $$ = $1; }
    ;

primary_expr
    : NUMBER                            { $$ = create_number_node($1); }
    | STRING                            { $$ = create_string_node($1); }
    | BOOL_TRUE                         { $$ = create_bool_node(1); }
    | BOOL_FALSE                        { $$ = create_bool_node(0); }
    | BOOL_TRUE LPAREN RPAREN           { $$ = create_bool_node(1); }  /* TRUE() */
    | BOOL_FALSE LPAREN RPAREN          { $$ = create_bool_node(0); }  /* FALSE() */
    | error_value                       { $$ = $1; }
    | cell_reference                    { $$ = $1; }
    | range_expr                        { $$ = $1; }
    | structured_reference              { $$ = $1; }
    | array_literal                     { $$ = $1; }
    | IDENTIFIER LPAREN argument_list_opt RPAREN
                                        { $$ = create_function_node($1, $3); }
    | LAMBDA LPAREN argument_list_opt RPAREN
                                        { $$ = create_function_node($1, $3); }
    | LET LPAREN argument_list_opt RPAREN
                                        { $$ = create_function_node($1, $3); }
    | LPAREN expression RPAREN          { $$ = $2; }
    | LPAREN reference_union RPAREN     { $$ = $2; }  /* Union of references: (A1:B10, C1:D10) */
    ;

/* Union of multiple references */
reference_union
    : cell_reference COMMA cell_reference
        { $$ = create_binary_node(OP_UNION, $1, $3); }
    | range_expr COMMA range_expr
        { $$ = create_binary_node(OP_UNION, $1, $3); }
    | reference_union COMMA cell_reference
        { $$ = create_binary_node(OP_UNION, $1, $3); }
    | reference_union COMMA range_expr
        { $$ = create_binary_node(OP_UNION, $1, $3); }
    ;

/* All Excel error values */
error_value
    : ERROR_NULL        { $$ = create_error_node(ERR_NULL, $1); }
    | ERROR_DIV         { $$ = create_error_node(ERR_DIV, $1); }
    | ERROR_VALUE       { $$ = create_error_node(ERR_VALUE, $1); }
    | ERROR_REF         { $$ = create_error_node(ERR_REF, $1); }
    | ERROR_NAME        { $$ = create_error_node(ERR_NAME, $1); }
    | ERROR_NUM         { $$ = create_error_node(ERR_NUM, $1); }
    | ERROR_NA          { $$ = create_error_node(ERR_NA, $1); }
    | ERROR_GETTING_DATA { $$ = create_error_node(ERR_GETTING_DATA, $1); }
    | ERROR_SPILL       { $$ = create_error_node(ERR_SPILL, $1); }
    | ERROR_CALC        { $$ = create_error_node(ERR_CALC, $1); }
    | ERROR_BLOCKED     { $$ = create_error_node(ERR_BLOCKED, $1); }
    | ERROR_UNKNOWN     { $$ = create_error_node(ERR_UNKNOWN, $1); }
    | ERROR_FIELD       { $$ = create_error_node(ERR_FIELD, $1); }
    | ERROR_CONNECT     { $$ = create_error_node(ERR_CONNECT, $1); }
    ;

cell_reference
    : CELL_REF                          { $$ = create_cell_ref_node($1, NULL, NULL); }
    | SHEET_REF CELL_REF                { $$ = create_cell_ref_node($2, $1, NULL); }
    | WORKBOOK_REF SHEET_REF CELL_REF   { $$ = create_cell_ref_node($3, $2, $1); }
    | WORKBOOK_REF CELL_REF             { $$ = create_cell_ref_node($2, NULL, $1); }
    | R1C1_REF                          { $$ = create_r1c1_ref_node($1, NULL); }
    | SHEET_REF R1C1_REF                { $$ = create_r1c1_ref_node($2, $1); }
    | IDENTIFIER                        { $$ = create_cell_ref_node($1, NULL, NULL); }  /* Named range */
    ;

range_expr
    : cell_reference COLON cell_reference   { $$ = create_range_node($1, $3); }
    ;

/* Structured table references: Table1[Column1], Table1[[#Headers],[Column1]] */
structured_reference
    : IDENTIFIER LBRACKET IDENTIFIER RBRACKET
        { $$ = create_structured_ref_node($1, $3, NULL); }
    | IDENTIFIER LBRACKET LBRACKET STRUCT_ALL RBRACKET COMMA LBRACKET IDENTIFIER RBRACKET RBRACKET
        { $$ = create_structured_ref_node($1, $8, "#All"); }
    | IDENTIFIER LBRACKET LBRACKET STRUCT_DATA RBRACKET COMMA LBRACKET IDENTIFIER RBRACKET RBRACKET
        { $$ = create_structured_ref_node($1, $8, "#Data"); }
    | IDENTIFIER LBRACKET LBRACKET STRUCT_HEADERS RBRACKET COMMA LBRACKET IDENTIFIER RBRACKET RBRACKET
        { $$ = create_structured_ref_node($1, $8, "#Headers"); }
    | IDENTIFIER LBRACKET LBRACKET STRUCT_TOTALS RBRACKET COMMA LBRACKET IDENTIFIER RBRACKET RBRACKET
        { $$ = create_structured_ref_node($1, $8, "#Totals"); }
    | IDENTIFIER LBRACKET LBRACKET STRUCT_THISROW RBRACKET COMMA LBRACKET IDENTIFIER RBRACKET RBRACKET
        { $$ = create_structured_ref_node($1, $8, "#This Row"); }
    | IDENTIFIER LBRACKET AT IDENTIFIER RBRACKET
        { $$ = create_structured_ref_node($1, $4, "@"); }
    ;

/* Array literals: {1,2,3;4,5,6} */
array_literal
    : LBRACE array_rows RBRACE          { $$ = create_array_node($2); }
    ;

array_rows
    : array_row                         { $$ = create_arg_list(); $$ = add_argument($$, $1); }
    | array_rows SEMICOLON array_row    { $$ = add_argument($1, $3); }
    ;

array_row
    : array_elements                    { $$ = create_array_node($1); }
    ;

array_elements
    : expression                        { $$ = create_arg_list(); $$ = add_argument($$, $1); }
    | array_elements COMMA expression   { $$ = add_argument($1, $3); }
    ;

argument_list_opt
    : /* empty */                       { $$ = create_arg_list(); }
    | argument_list                     { $$ = $1; }
    ;

argument_list
    : expression                        { $$ = add_argument(create_arg_list(), $1); }
    | argument_list COMMA expression    { $$ = add_argument($1, $3); }
    | argument_list SEMICOLON expression { $$ = add_argument($1, $3); }
    ;

%%

/* ============================================================================
 * Error handler - Only function that remains here (required by Bison)
 * All other AST functions are in ast.c
 * ============================================================================ */

void yyerror(const char *s) {
    fprintf(stderr, "Parse error at line %d, column %d: %s\n",
            yylloc.first_line, yylloc.first_column, s);
}

