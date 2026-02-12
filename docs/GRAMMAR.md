# Grammar Specification

## Overview

The grammar follows Excel's formula syntax with proper operator precedence.

## EBNF Grammar

```ebnf
formula         ::= '=' expression
                  | expression

expression      ::= comparison_expr

comparison_expr ::= concat_expr (('=' | '<>' | '<' | '>' | '<=' | '>=') concat_expr)*

concat_expr     ::= additive_expr ('&' additive_expr)*

additive_expr   ::= multiplicative_expr (('+' | '-') multiplicative_expr)*

multiplicative_expr ::= power_expr (('*' | '/') power_expr)*

power_expr      ::= unary_expr ('^' power_expr)?     /* Right associative */

unary_expr      ::= '-' unary_expr
                  | '+' unary_expr
                  | postfix_expr

postfix_expr    ::= primary_expr '%'?
                  | postfix_expr '(' argument_list? ')'   /* Function call / Lambda invoke */

primary_expr    ::= NUMBER
                  | STRING
                  | BOOL
                  | ERROR
                  | cell_reference
                  | range
                  | function_call
                  | array_literal
                  | implicit_intersection
                  | '(' expression ')'

cell_reference  ::= CELL_REF
                  | SHEET_REF '!' CELL_REF
                  | '[' WORKBOOK ']' SHEET_REF '!' CELL_REF

range           ::= cell_reference ':' cell_reference

function_call   ::= IDENTIFIER '(' argument_list? ')'

argument_list   ::= expression (',' expression)*
                  | expression (';' expression)*     /* For array rows */

array_literal   ::= '{' array_rows '}'

array_rows      ::= array_row (';' array_row)*

array_row       ::= expression (',' expression)*

implicit_intersection ::= '@' expression
```

## Operator Precedence

From lowest to highest:

| Precedence | Operators | Associativity | Description |
|------------|-----------|---------------|-------------|
| 1 | `=` `<>` `<` `>` `<=` `>=` | Left | Comparison |
| 2 | `&` | Left | Text concatenation |
| 3 | `+` `-` | Left | Addition, Subtraction |
| 4 | `*` `/` | Left | Multiplication, Division |
| 5 | `^` | Right | Power |
| 6 | `-` `+` (unary) | Right | Unary minus, plus |
| 7 | `%` | Left | Percentage |
| 8 | `()` | Left | Function call |

## Token Definitions

### Literals

```
NUMBER    ::= [0-9]+ ('.' [0-9]+)? ([eE] [+-]? [0-9]+)?
STRING    ::= '"' (any char except '"' | '""')* '"'
BOOL      ::= 'TRUE' | 'FALSE'
```

### Cell References

```
CELL_REF  ::= '$'? [A-Z]+ '$'? [0-9]+
R1C1_REF  ::= 'R' ('[' '-'? [0-9]+ ']' | [0-9]+) 'C' ('[' '-'? [0-9]+ ']' | [0-9]+)
SHEET_REF ::= [A-Za-z_][A-Za-z0-9_]* '!'
            | "'" [^']+ "'" '!'
```

### Error Values

```
ERROR     ::= '#NULL!'
            | '#DIV/0!'
            | '#VALUE!'
            | '#REF!'
            | '#NAME?'
            | '#NUM!'
            | '#N/A'
            | '#GETTING_DATA'
            | '#SPILL!'
            | '#CALC!'
            | '#BLOCKED!'
            | '#UNKNOWN!'
            | '#FIELD!'
            | '#CONNECT!'
```

### Operators

```
PLUS      ::= '+'
MINUS     ::= '-'
MULT      ::= '*'
DIV       ::= '/'
POW       ::= '^'
PERCENT   ::= '%'
CONCAT    ::= '&'
EQ        ::= '='
NE        ::= '<>'
LT        ::= '<'
GT        ::= '>'
LE        ::= '<='
GE        ::= '>='
COLON     ::= ':'
COMMA     ::= ','
SEMICOLON ::= ';'
LPAREN    ::= '('
RPAREN    ::= ')'
LBRACE    ::= '{'
RBRACE    ::= '}'
AT        ::= '@'
```

## AST Node Types

```c
NODE_NUMBER              // Numeric literal
NODE_STRING              // String literal
NODE_BOOL                // Boolean (TRUE/FALSE)
NODE_CELL_REF            // Cell reference (A1, $A$1)
NODE_R1C1_REF            // R1C1 style reference
NODE_RANGE               // Range (A1:B10)
NODE_UNION               // Union of ranges (not implemented)
NODE_INTERSECTION        // Intersection (not implemented)
NODE_FUNCTION            // Function call
NODE_BINARY_OP           // Binary operation
NODE_UNARY_OP            // Unary operation
NODE_ERROR               // Error value
NODE_ARRAY               // Array literal
NODE_PERCENT             // Percentage postfix
NODE_STRUCTURED_REF      // Table reference
NODE_EXTERNAL_REF        // External workbook reference
NODE_LAMBDA              // Lambda function
NODE_LET                 // LET bindings
NODE_IMPLICIT_INTERSECTION // @ operator
```

## Examples

### Simple Expression

Input: `=1+2*3`

Parse tree:
```
expression
└── additive_expr
    ├── multiplicative_expr
    │   └── primary_expr
    │       └── NUMBER(1)
    ├── '+'
    └── multiplicative_expr
        ├── primary_expr
        │   └── NUMBER(2)
        ├── '*'
        └── primary_expr
            └── NUMBER(3)
```

AST:
```
Binary Op: +
├── Left: Number(1)
└── Right: Binary Op: *
    ├── Left: Number(2)
    └── Right: Number(3)
```

### Function Call

Input: `=SUM(A1:A10, 5)`

AST:
```
Function: SUM
└── Arguments:
    ├── Arg 1: Range
    │   ├── Start: CellRef(A1)
    │   └── End: CellRef(A10)
    └── Arg 2: Number(5)
```

### Nested Functions

Input: `=IF(A1>10, SUM(B1:B10), 0)`

AST:
```
Function: IF
└── Arguments:
    ├── Arg 1: Binary Op: >
    │   ├── Left: CellRef(A1)
    │   └── Right: Number(10)
    ├── Arg 2: Function: SUM
    │   └── Arguments:
    │       └── Arg 1: Range
    │           ├── Start: CellRef(B1)
    │           └── End: CellRef(B10)
    └── Arg 3: Number(0)
```

### Lambda Expression

Input: `=LAMBDA(x, x^2)(5)`

AST:
```
Function: LAMBDA (invoked)
├── Definition:
│   └── Function: LAMBDA
│       └── Arguments:
│           ├── Arg 1: CellRef(x)  // Parameter
│           └── Arg 2: Binary Op: ^
│               ├── Left: CellRef(x)
│               └── Right: Number(2)
└── Invocation Arguments:
    └── Arg 1: Number(5)
```

## Special Cases

### Percentage

`=50%` is equivalent to `=50/100` or `=0.5`

### Implicit Intersection

`=@A1:A10` returns the value from the row of the formula

### Array Literals

```
{1,2,3}        // 1×3 row array
{1;2;3}        // 3×1 column array
{1,2;3,4}      // 2×2 matrix
```

### Reference Operators

```
A1:B10         // Range
(A1:A10,C1:C10) // Union (comma inside parens)
A1:A10 B1:B10  // Intersection (space)
```

