/*
 * ast.c - Abstract Syntax Tree Implementation
 *
 * This file contains implementations of all AST node creation,
 * manipulation, printing, and memory management functions.
 */

#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * NODE CREATION FUNCTIONS
 * ============================================================================ */

ASTNode *create_number_node(double value) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_NUMBER;
    node->data.num = value;
    return node;
}

ASTNode *create_string_node(char *value) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_STRING;
    node->data.str = value;
    return node;
}

ASTNode *create_bool_node(int value) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_BOOL;
    node->data.bval = value;
    return node;
}

ASTNode *create_cell_ref_node(char *cell, char *sheet, char *workbook) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_CELL_REF;
    node->data.cell_ref.cell = cell;
    node->data.cell_ref.sheet = sheet;
    node->data.cell_ref.workbook = workbook;
    node->data.cell_ref.is_absolute_col = (cell && cell[0] == '$');
    node->data.cell_ref.is_absolute_row = (cell && strchr(cell, '$') != NULL &&
                                            (cell[0] != '$' || strchr(cell+1, '$') != NULL));
    return node;
}

ASTNode *create_r1c1_ref_node(char *ref, char *sheet) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_R1C1_REF;
    node->data.r1c1_ref.ref = ref;
    node->data.r1c1_ref.sheet = sheet;
    return node;
}

ASTNode *create_range_node(ASTNode *start, ASTNode *end) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_RANGE;
    node->data.range.start = start;
    node->data.range.end = end;
    return node;
}

ASTNode *create_function_node(char *name, ArgList *args) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_FUNCTION;
    node->data.function.name = name;
    node->data.function.args = args;
    return node;
}

ASTNode *create_binary_node(BinaryOpType op, ASTNode *left, ASTNode *right) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_BINARY_OP;
    node->data.binary.op = op;
    node->data.binary.left = left;
    node->data.binary.right = right;
    return node;
}

ASTNode *create_unary_node(UnaryOpType op, ASTNode *operand) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_UNARY_OP;
    node->data.unary.op = op;
    node->data.unary.operand = operand;
    return node;
}

ASTNode *create_percent_node(ASTNode *operand) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_PERCENT;
    node->data.percent.operand = operand;
    return node;
}

ASTNode *create_error_node(ErrorType type, char *text) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_ERROR;
    node->data.error.type = type;
    node->data.error.text = text;
    return node;
}

ASTNode *create_array_node(ArgList *rows) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_ARRAY;
    node->data.array.rows = rows;
    node->data.array.num_rows = rows ? rows->count : 0;
    node->data.array.num_cols = 0;
    return node;
}

ASTNode *create_structured_ref_node(char *table, char *column, char *specifier) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_STRUCTURED_REF;
    node->data.structured_ref.table = table;
    node->data.structured_ref.column = column;
    node->data.structured_ref.specifier = specifier ? strdup(specifier) : NULL;
    return node;
}

ASTNode *create_implicit_intersection_node(ASTNode *operand) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) return NULL;
    node->type = NODE_IMPLICIT_INTERSECTION;
    node->data.implicit_intersection.operand = operand;
    return node;
}

/* ============================================================================
 * ARGUMENT LIST FUNCTIONS
 * ============================================================================ */

ArgList *create_arg_list(void) {
    ArgList *list = (ArgList *)malloc(sizeof(ArgList));
    if (!list) return NULL;
    list->args = NULL;
    list->count = 0;
    list->capacity = 0;
    return list;
}

ArgList *add_argument(ArgList *list, ASTNode *arg) {
    if (!list) return NULL;

    if (list->count >= list->capacity) {
        int new_capacity = list->capacity == 0 ? 4 : list->capacity * 2;
        ASTNode **new_args = (ASTNode **)realloc(list->args,
                                                  new_capacity * sizeof(ASTNode *));
        if (!new_args) return list;
        list->args = new_args;
        list->capacity = new_capacity;
    }

    list->args[list->count++] = arg;
    return list;
}

void free_arg_list(ArgList *list) {
    if (!list) return;

    for (int i = 0; i < list->count; i++) {
        free_ast(list->args[i]);
    }
    free(list->args);
    free(list);
}

/* ============================================================================
 * STRING CONVERSION FUNCTIONS
 * ============================================================================ */

const char *op_to_string(BinaryOpType op) {
    switch (op) {
        case OP_ADD: return "+";
        case OP_SUB: return "-";
        case OP_MUL: return "*";
        case OP_DIV: return "/";
        case OP_POW: return "^";
        case OP_EQ: return "=";
        case OP_NE: return "<>";
        case OP_LT: return "<";
        case OP_GT: return ">";
        case OP_LE: return "<=";
        case OP_GE: return ">=";
        case OP_CONCAT: return "&";
        case OP_RANGE: return ":";
        case OP_UNION: return ",";
        case OP_INTERSECT: return " (intersect)";
        default: return "?";
    }
}

const char *error_type_to_string(ErrorType type) {
    switch (type) {
        case ERR_NULL: return "#NULL!";
        case ERR_DIV: return "#DIV/0!";
        case ERR_VALUE: return "#VALUE!";
        case ERR_REF: return "#REF!";
        case ERR_NAME: return "#NAME?";
        case ERR_NUM: return "#NUM!";
        case ERR_NA: return "#N/A";
        case ERR_GETTING_DATA: return "#GETTING_DATA";
        case ERR_SPILL: return "#SPILL!";
        case ERR_CALC: return "#CALC!";
        case ERR_BLOCKED: return "#BLOCKED!";
        case ERR_UNKNOWN: return "#UNKNOWN!";
        case ERR_FIELD: return "#FIELD!";
        case ERR_CONNECT: return "#CONNECT!";
        default: return "#ERROR";
    }
}

const char *node_type_to_string(NodeType type) {
    switch (type) {
        case NODE_NUMBER: return "Number";
        case NODE_STRING: return "String";
        case NODE_BOOL: return "Boolean";
        case NODE_CELL_REF: return "Cell Reference";
        case NODE_R1C1_REF: return "R1C1 Reference";
        case NODE_RANGE: return "Range";
        case NODE_UNION: return "Union";
        case NODE_INTERSECTION: return "Intersection";
        case NODE_FUNCTION: return "Function";
        case NODE_BINARY_OP: return "Binary Op";
        case NODE_UNARY_OP: return "Unary Op";
        case NODE_ERROR: return "Error";
        case NODE_ARRAY: return "Array";
        case NODE_PERCENT: return "Percent";
        case NODE_STRUCTURED_REF: return "Structured Reference";
        case NODE_EXTERNAL_REF: return "External Reference";
        case NODE_LAMBDA: return "Lambda";
        case NODE_LET: return "Let";
        case NODE_IMPLICIT_INTERSECTION: return "Implicit Intersection";
        default: return "Unknown";
    }
}

/* ============================================================================
 * AST PRINTING FUNCTION
 * ============================================================================ */

void print_ast(ASTNode *node, int indent) {
    if (node == NULL) {
        printf("%*s(null)\n", indent, "");
        return;
    }

    switch (node->type) {
        case NODE_NUMBER:
            printf("%*sNumber: %g\n", indent, "", node->data.num);
            break;

        case NODE_STRING:
            printf("%*sString: \"%s\"\n", indent, "", node->data.str);
            break;

        case NODE_BOOL:
            printf("%*sBoolean: %s\n", indent, "", node->data.bval ? "TRUE" : "FALSE");
            break;

        case NODE_CELL_REF:
            if (node->data.cell_ref.workbook) {
                printf("%*sCell Reference: %s%s%s\n", indent, "",
                       node->data.cell_ref.workbook,
                       node->data.cell_ref.sheet ? node->data.cell_ref.sheet : "",
                       node->data.cell_ref.cell);
            } else if (node->data.cell_ref.sheet) {
                printf("%*sCell Reference: %s%s\n", indent, "",
                       node->data.cell_ref.sheet, node->data.cell_ref.cell);
            } else {
                printf("%*sCell Reference: %s\n", indent, "", node->data.cell_ref.cell);
            }
            break;

        case NODE_R1C1_REF:
            if (node->data.r1c1_ref.sheet) {
                printf("%*sR1C1 Reference: %s%s\n", indent, "",
                       node->data.r1c1_ref.sheet, node->data.r1c1_ref.ref);
            } else {
                printf("%*sR1C1 Reference: %s\n", indent, "", node->data.r1c1_ref.ref);
            }
            break;

        case NODE_RANGE:
            printf("%*sRange:\n", indent, "");
            printf("%*sStart:\n", indent + 2, "");
            print_ast(node->data.range.start, indent + 4);
            printf("%*sEnd:\n", indent + 2, "");
            print_ast(node->data.range.end, indent + 4);
            break;

        case NODE_FUNCTION:
            printf("%*sFunction: %s\n", indent, "", node->data.function.name);
            if (node->data.function.args) {
                printf("%*sArguments: (%d)\n", indent + 2, "", node->data.function.args->count);
                for (int i = 0; i < node->data.function.args->count; i++) {
                    printf("%*sArg %d:\n", indent + 4, "", i + 1);
                    print_ast(node->data.function.args->args[i], indent + 6);
                }
            }
            break;

        case NODE_BINARY_OP:
            printf("%*sBinary Op: %s\n", indent, "", op_to_string(node->data.binary.op));
            printf("%*sLeft:\n", indent + 2, "");
            print_ast(node->data.binary.left, indent + 4);
            printf("%*sRight:\n", indent + 2, "");
            print_ast(node->data.binary.right, indent + 4);
            break;

        case NODE_UNARY_OP:
            printf("%*sUnary Op: %s\n", indent, "",
                   node->data.unary.op == OP_NEG ? "-" : "+");
            print_ast(node->data.unary.operand, indent + 2);
            break;

        case NODE_PERCENT:
            printf("%*sPercent:\n", indent, "");
            print_ast(node->data.percent.operand, indent + 2);
            break;

        case NODE_ERROR:
            printf("%*sError: %s\n", indent, "", error_type_to_string(node->data.error.type));
            break;

        case NODE_ARRAY:
            printf("%*sArray: (%d elements)\n", indent, "",
                   node->data.array.rows ? node->data.array.rows->count : 0);
            if (node->data.array.rows) {
                for (int i = 0; i < node->data.array.rows->count; i++) {
                    printf("%*sElement %d:\n", indent + 2, "", i + 1);
                    print_ast(node->data.array.rows->args[i], indent + 4);
                }
            }
            break;

        case NODE_STRUCTURED_REF:
            printf("%*sStructured Reference: %s[%s%s%s]\n", indent, "",
                   node->data.structured_ref.table,
                   node->data.structured_ref.specifier ? node->data.structured_ref.specifier : "",
                   node->data.structured_ref.specifier ? "," : "",
                   node->data.structured_ref.column);
            break;

        case NODE_IMPLICIT_INTERSECTION:
            printf("%*sImplicit Intersection (@):\n", indent, "");
            print_ast(node->data.implicit_intersection.operand, indent + 2);
            break;

        default:
            printf("%*sUnknown node type: %d\n", indent, "", node->type);
    }
}

/* ============================================================================
 * MEMORY CLEANUP FUNCTION
 * ============================================================================ */

void free_ast(ASTNode *node) {
    if (node == NULL) return;

    switch (node->type) {
        case NODE_STRING:
            free(node->data.str);
            break;

        case NODE_CELL_REF:
            free(node->data.cell_ref.cell);
            if (node->data.cell_ref.sheet) free(node->data.cell_ref.sheet);
            if (node->data.cell_ref.workbook) free(node->data.cell_ref.workbook);
            break;

        case NODE_R1C1_REF:
            free(node->data.r1c1_ref.ref);
            if (node->data.r1c1_ref.sheet) free(node->data.r1c1_ref.sheet);
            break;

        case NODE_RANGE:
            free_ast(node->data.range.start);
            free_ast(node->data.range.end);
            break;

        case NODE_FUNCTION:
            free(node->data.function.name);
            free_arg_list(node->data.function.args);
            break;

        case NODE_BINARY_OP:
            free_ast(node->data.binary.left);
            free_ast(node->data.binary.right);
            break;

        case NODE_UNARY_OP:
            free_ast(node->data.unary.operand);
            break;

        case NODE_PERCENT:
            free_ast(node->data.percent.operand);
            break;

        case NODE_ERROR:
            free(node->data.error.text);
            break;

        case NODE_ARRAY:
            free_arg_list(node->data.array.rows);
            break;

        case NODE_STRUCTURED_REF:
            free(node->data.structured_ref.table);
            free(node->data.structured_ref.column);
            if (node->data.structured_ref.specifier) {
                free(node->data.structured_ref.specifier);
            }
            break;

        case NODE_IMPLICIT_INTERSECTION:
            free_ast(node->data.implicit_intersection.operand);
            break;

        default:
            break;
    }

    free(node);
}

