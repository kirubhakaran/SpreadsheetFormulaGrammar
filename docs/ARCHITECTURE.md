# Architecture

## Overview

The Spreadsheet Formula Parser is built using **Flex** (lexical analyzer) and **Bison** (parser generator) with a modular C codebase.

```
┌─────────────┐     ┌─────────────┐     ┌─────────────┐
│   Input     │────▶│   Lexer     │────▶│   Parser    │
│  Formula    │     │  (Flex)     │     │  (Bison)    │
└─────────────┘     └─────────────┘     └─────────────┘
                                               │
                                               ▼
                                        ┌─────────────┐
                                        │     AST     │
                                        │   Output    │
                                        └─────────────┘
```

## Module Structure

```
SpreadsheetFormulaGrammar/
├── Core Parser
│   ├── formula.l          # Lexer - tokenizes input
│   └── formula.y          # Grammar - parses tokens to AST
│
├── AST Module
│   ├── ast.h              # Type definitions
│   └── ast.c              # AST creation/manipulation
│
├── Test Framework
│   ├── test_framework.h   # Test utilities
│   ├── test_framework.c   # Test execution
│   ├── test_cases.h       # Test declarations
│   └── test_cases.c       # 454 test cases
│
├── Entry Point
│   └── main.c             # CLI and program entry
│
└── Build
    ├── Makefile           # GNU Make
    └── CMakeLists.txt     # CMake
```

## Module Details

### 1. Lexer (`formula.l`)

The Flex lexer tokenizes input strings into tokens.

**Responsibilities:**
- Recognize numbers (integers, decimals, scientific notation)
- Recognize strings (with escaped quotes)
- Recognize cell references (A1, $A$1, R1C1)
- Recognize operators (+, -, *, /, ^, %, &, <, >, =, etc.)
- Recognize function names
- Recognize error values (#DIV/0!, #N/A, etc.)
- Track line/column for error reporting

**Key Tokens:**
```
NUMBER      - 123, 3.14, 1.5E10
STRING      - "Hello", "Say ""Hi"""
CELL_REF    - A1, $A$1, AA100
BOOL        - TRUE, FALSE
ERROR       - #DIV/0!, #N/A, #REF!
IDENTIFIER  - Function names like SUM, AVERAGE
```

### 2. Parser (`formula.y`)

The Bison parser builds an AST from tokens.

**Grammar Hierarchy:**
```
formula
  └── expression
        └── comparison_expr
              └── concat_expr
                    └── additive_expr
                          └── multiplicative_expr
                                └── power_expr
                                      └── unary_expr
                                            └── postfix_expr
                                                  └── primary_expr
```

**Operator Precedence (low to high):**
1. Comparison: `=`, `<>`, `<`, `>`, `<=`, `>=`
2. Concatenation: `&`
3. Addition: `+`, `-`
4. Multiplication: `*`, `/`
5. Power: `^`
6. Unary: `-`, `+`
7. Postfix: `%`

### 3. AST Module (`ast.h`, `ast.c`)

Defines the Abstract Syntax Tree structure.

**Node Types:**
```c
typedef enum {
    NODE_NUMBER,           // 123, 3.14
    NODE_STRING,           // "Hello"
    NODE_BOOL,             // TRUE, FALSE
    NODE_CELL_REF,         // A1, $A$1
    NODE_RANGE,            // A1:B10
    NODE_FUNCTION,         // SUM(...)
    NODE_BINARY_OP,        // A1 + B1
    NODE_UNARY_OP,         // -5
    NODE_PERCENT,          // 50%
    NODE_ERROR,            // #DIV/0!
    NODE_ARRAY,            // {1,2,3}
    NODE_IMPLICIT_INTERSECTION  // @A1:A100
} NodeType;
```

**Key Functions:**
```c
// Creation
ASTNode *create_number_node(double value);
ASTNode *create_function_node(char *name, ArgList *args);
ASTNode *create_binary_node(BinaryOpType op, ASTNode *left, ASTNode *right);

// Argument lists
ArgList *create_arg_list(void);
ArgList *add_argument(ArgList *list, ASTNode *arg);

// Utilities
void print_ast(ASTNode *node, int indent);
void free_ast(ASTNode *node);
```

### 4. Test Framework (`test_framework.h`, `test_framework.c`)

Provides test execution and reporting.

**Key Structures:**
```c
typedef struct {
    const char *name;        // Test name
    const char *formula;     // Formula to parse
    int expected_success;    // 1 = should pass
    const char *description; // Human description
} TestCase;

typedef struct {
    const char *name;        // Category name
    const TestCase *tests;   // Test array
} TestCategory;

typedef struct {
    int total, passed, failed, skipped;
} TestResults;
```

**Key Functions:**
```c
void run_all_tests(TestCategory *categories);
void run_test_category(TestCategory *category);
void run_interactive_mode(void);
void list_all_categories(TestCategory *categories);
```

### 5. Test Cases (`test_cases.h`, `test_cases.c`)

Contains 454 test cases in 21 categories.

**Categories:**
1. Arithmetic Operators
2. Cell References
3. Ranges
4. Comparison Operators
5. String Operations
6. Math & Trigonometry
7. Statistical
8. Lookup & Reference
9. Text Functions
10. Logical Functions
11. Date & Time
12. Financial
13. Information
14. Database
15. Engineering
16. Dynamic Arrays
17. Lambda & LET
18. Error Values
19. Array Literals
20. Complex Formulas
21. Edge Cases

### 6. Main Entry (`main.c`)

CLI parsing and program flow.

**Flow:**
```
main()
  ├── No args → run_interactive_mode()
  ├── --test  → run_all_tests()
  ├── --formula → parse_single_formula()
  ├── --category N → run_test_category()
  ├── --list → list_all_categories()
  └── --help → print_usage()
```

## Data Flow

```
1. Input: "=SUM(A1:A10)"
          │
2. Lexer: [EQUALS] [IDENTIFIER:SUM] [LPAREN] [CELL_REF:A1] 
          [COLON] [CELL_REF:A10] [RPAREN]
          │
3. Parser: Builds AST
          │
4. AST:   Function("SUM")
            └── Range
                  ├── CellRef("A1")
                  └── CellRef("A10")
          │
5. Output: print_ast() or free_ast()
```

## Extending the Parser

### Adding a New Operator

1. Add token in `formula.l`
2. Declare token in `formula.y`
3. Add to precedence list
4. Add grammar rule
5. Add AST handling

### Adding New Test Cases

In `test_cases.c`:
```c
static const TestCase my_tests[] = {
    {"TEST_NAME", "=FORMULA", 1, "Description"},
    {NULL, NULL, 0, NULL}  // Terminator
};
```

### Adding New Node Type

1. Add to `NodeType` enum in `ast.h`
2. Add union member in `ASTNode`
3. Add `create_*_node()` function
4. Update `print_ast()`
5. Update `free_ast()`

