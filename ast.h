/*
 * ast.h - Abstract Syntax Tree Definitions
 */

#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * AST NODE TYPE ENUMERATIONS
 * ============================================================================ */

/* Node Types */
typedef enum {
    NODE_NUMBER, NODE_STRING, NODE_BOOL, NODE_CELL_REF, NODE_R1C1_REF,
    NODE_RANGE, NODE_UNION, NODE_INTERSECTION, NODE_FUNCTION,
    NODE_BINARY_OP, NODE_UNARY_OP, NODE_ERROR, NODE_ARRAY, NODE_PERCENT,
    NODE_STRUCTURED_REF, NODE_EXTERNAL_REF, NODE_LAMBDA, NODE_LET,
    NODE_IMPLICIT_INTERSECTION
} NodeType;

/* Binary Operation Types */
typedef enum {
    OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_POW,
    OP_EQ, OP_NE, OP_LT, OP_GT, OP_LE, OP_GE,
    OP_CONCAT, OP_RANGE, OP_UNION, OP_INTERSECT
} BinaryOpType;

/* Unary Operation Types */
typedef enum { OP_NEG, OP_POS } UnaryOpType;

/* Error Types */
typedef enum {
    ERR_NULL, ERR_DIV, ERR_VALUE, ERR_REF, ERR_NAME, ERR_NUM, ERR_NA,
    ERR_GETTING_DATA, ERR_SPILL, ERR_CALC, ERR_BLOCKED, ERR_UNKNOWN,
    ERR_FIELD, ERR_CONNECT
} ErrorType;

/* ============================================================================
 * AST DATA STRUCTURES
 * ============================================================================ */

/* Forward declaration */
struct ASTNode;

/* Argument List Structure */
typedef struct ArgList {
    struct ASTNode **args;
    int count;
    int capacity;
} ArgList;

/* AST Node Structure */
typedef struct ASTNode {
    NodeType type;
    union {
        /* Number literal */
        double num;

        /* String literal */
        char *str;

        /* Boolean value */
        int bval;

        /* Cell reference (A1 style) */
        struct {
            char *cell;
            char *sheet;
            char *workbook;
            int is_absolute_col;
            int is_absolute_row;
        } cell_ref;

        /* R1C1 style reference */
        struct {
            char *ref;
            char *sheet;
        } r1c1_ref;

        /* Range (start:end) */
        struct {
            struct ASTNode *start;
            struct ASTNode *end;
        } range;

        /* Function call */
        struct {
            char *name;
            ArgList *args;
        } function;

        /* Binary operation */
        struct {
            BinaryOpType op;
            struct ASTNode *left;
            struct ASTNode *right;
        } binary;

        /* Unary operation */
        struct {
            UnaryOpType op;
            struct ASTNode *operand;
        } unary;

        /* Percent postfix */
        struct {
            struct ASTNode *operand;
        } percent;

        /* Array literal */
        struct {
            ArgList *rows;
            int num_rows;
            int num_cols;
        } array;

        /* Structured table reference */
        struct {
            char *table;
            char *column;
            char *specifier;
        } structured_ref;

        /* External workbook reference */
        struct {
            char *workbook;
            char *sheet;
            struct ASTNode *reference;
        } external_ref;

        /* Lambda function */
        struct {
            ArgList *params;
            struct ASTNode *body;
        } lambda;

        /* LET binding */
        struct {
            ArgList *bindings;
            struct ASTNode *body;
        } let;

        /* Implicit intersection (@) */
        struct {
            struct ASTNode *operand;
        } implicit_intersection;

        /* Error value */
        struct {
            ErrorType type;
            char *text;
        } error;
    } data;
} ASTNode;

/* ============================================================================
 * FUNCTION DECLARATIONS
 * ============================================================================ */

/* Node Creation Functions */
ASTNode *create_number_node(double value);
ASTNode *create_string_node(char *value);
ASTNode *create_bool_node(int value);
ASTNode *create_cell_ref_node(char *cell, char *sheet, char *workbook);
ASTNode *create_r1c1_ref_node(char *ref, char *sheet);
ASTNode *create_range_node(ASTNode *start, ASTNode *end);
ASTNode *create_function_node(char *name, ArgList *args);
ASTNode *create_binary_node(BinaryOpType op, ASTNode *left, ASTNode *right);
ASTNode *create_unary_node(UnaryOpType op, ASTNode *operand);
ASTNode *create_percent_node(ASTNode *operand);
ASTNode *create_error_node(ErrorType type, char *text);
ASTNode *create_array_node(ArgList *rows);
ASTNode *create_structured_ref_node(char *table, char *column, char *specifier);
ASTNode *create_implicit_intersection_node(ASTNode *operand);

/* Argument List Functions */
ArgList *create_arg_list(void);
ArgList *add_argument(ArgList *list, ASTNode *arg);
void free_arg_list(ArgList *list);

/* AST Utility Functions */
void print_ast(ASTNode *node, int indent);
void free_ast(ASTNode *node);

/* String Conversion Functions */
const char *op_to_string(BinaryOpType op);
const char *error_type_to_string(ErrorType type);

#endif /* AST_H */

