# Testing Guide

## Test Summary

- **Total Tests:** 454
- **Categories:** 21
- **Pass Rate:** 100%

## Running Tests

```bash
# Run all tests
./formula_parser --test

# Run with verbose AST output
./formula_parser --verbose

# Run specific category
./formula_parser --category 6    # Math tests

# List all categories
./formula_parser --list
```

## Test Categories

| # | Category | Tests | Description |
|---|----------|-------|-------------|
| 1 | Arithmetic Operators | 23 | +, -, *, /, ^, %, unary, precedence |
| 2 | Cell References | 13 | A1, $A$1, $A1, A$1, XFD1048576 |
| 3 | Ranges | 9 | A1:B10, $A$1:$B$10, in functions |
| 4 | Comparison Operators | 10 | =, <>, <, >, <=, >= |
| 5 | String Operations | 9 | Literals, concatenation, escapes |
| 6 | Math & Trigonometry | 63 | SUM, AVERAGE, SIN, COS, LOG10, etc. |
| 7 | Statistical | 66 | COUNT, MEDIAN, STDEV, NORM.DIST, etc. |
| 8 | Lookup & Reference | 37 | VLOOKUP, XLOOKUP, INDEX, MATCH, etc. |
| 9 | Text Functions | 33 | LEFT, RIGHT, MID, SUBSTITUTE, etc. |
| 10 | Logical Functions | 20 | IF, IFS, AND, OR, SWITCH, etc. |
| 11 | Date & Time | 25 | DATE, NOW, DATEDIF, NETWORKDAYS, etc. |
| 12 | Financial | 22 | NPV, IRR, PMT, PRICE, YIELD, etc. |
| 13 | Information | 16 | ISBLANK, ISERROR, TYPE, CELL, etc. |
| 14 | Database | 10 | DSUM, DAVERAGE, DCOUNT, etc. |
| 15 | Engineering | 38 | CONVERT, BIN2DEC, COMPLEX, ERF, etc. |
| 16 | Dynamic Arrays | 12 | FILTER, SORT, UNIQUE, SEQUENCE, etc. |
| 17 | Lambda & LET | 11 | LAMBDA, LET, MAP, REDUCE, SCAN, etc. |
| 18 | Error Values | 10 | #DIV/0!, #N/A, #SPILL!, etc. |
| 19 | Array Literals | 8 | {1,2,3}, {1,2;3,4}, mixed arrays |
| 20 | Complex Formulas | 8 | Nested functions, INDEX/MATCH, etc. |
| 21 | Edge Cases | 11 | Large numbers, scientific notation, etc. |

## Test Structure

### Test Case Definition

Each test is defined in `test_cases.c`:

```c
typedef struct {
    const char *name;           // Short test name (e.g., "MATH_SUM")
    const char *formula;        // Formula to parse (e.g., "=SUM(A1:A10)")
    int expected_success;       // 1 = should parse, 0 = should fail
    const char *description;    // Human description
} TestCase;
```

### Test Category Definition

```c
typedef struct {
    const char *name;           // Category name
    const char *description;    // Category description
    const TestCase *tests;      // Array of test cases
    int test_count;             // Number of tests
} TestCategory;
```

## Adding New Tests

### 1. Add Test Cases

In `test_cases.c`, find or create the appropriate category:

```c
static const TestCase my_tests[] = {
    // Existing tests...
    
    // Add new test
    {"NEW_TEST_NAME", "=NEW_FORMULA()", 1, "Description of test"},
    
    // NULL terminator (required)
    {NULL, NULL, 0, NULL}
};
```

### 2. Create New Category

```c
// 1. Define test array
static const TestCase new_category_tests[] = {
    {"TEST_1", "=FORMULA1()", 1, "First test"},
    {"TEST_2", "=FORMULA2()", 1, "Second test"},
    {NULL, NULL, 0, NULL}
};

// 2. Add to g_all_categories array
static TestCategory g_all_categories[] = {
    // ... existing categories ...
    {"New Category", "Description", new_category_tests, 0},
    {NULL, NULL, NULL, 0}  // Terminator
};
```

### 3. Rebuild and Test

```bash
make clean && make
./formula_parser --test
```

## Test Output

### Summary Mode (--test)

```
================================================================
  SPREADSHEET FORMULA PARSER - COMPREHENSIVE TEST SUITE
================================================================

  Platform: macOS
  Compiler: Clang 15.0.0

========================================
Arithmetic Operators
Basic math operations
========================================
  [PASS] ADD_SIMPLE           =1+2
  [PASS] ADD_MULTI            =1+2+3+4+5
  ...

  Category: 23/23 passed [100%]

...

================================================================
                        FINAL RESULTS
================================================================

  Total Tests:  454
  Passed:       454
  Failed:       0
  Success Rate: 100.0%
```

### Verbose Mode (--verbose)

Includes AST output for each test:

```
  [PASS] MATH_SUM             =SUM(A1:A10)
    AST:
      Function: SUM
        Arguments: (1)
          Arg 1:
            Range:
              Start:
                Cell Reference: A1
              End:
                Cell Reference: A10
```

## Test Best Practices

1. **Naming Convention:** Use `CATEGORY_DESCRIPTION` format (e.g., `MATH_SUM_MULTI`)

2. **Coverage:** Test both success and failure cases

3. **Edge Cases:** Include boundary conditions:
   - Empty strings: `=""`
   - Large numbers: `=9999999999999999`
   - Deeply nested: `=IF(IF(IF(A1,B1,C1),D1,E1),F1,G1)`

4. **Documentation:** Add descriptive comments for complex tests

## Cross-Platform Testing

The test framework automatically detects the platform:

```c
#if defined(_WIN32)
    #define PLATFORM_NAME "Windows"
#elif defined(__APPLE__)
    #define PLATFORM_NAME "macOS"
#elif defined(__linux__)
    #define PLATFORM_NAME "Linux"
#endif
```

Ensure tests pass on all platforms:

```bash
# macOS/Linux
make clean && make && ./formula_parser --test

# Windows (MSVC)
nmake clean && nmake && formula_parser.exe --test

# Windows (MinGW)
mingw32-make clean && mingw32-make && ./formula_parser.exe --test
```

## Continuous Integration

Example GitHub Actions workflow:

```yaml
name: Tests
on: [push, pull_request]

jobs:
  test:
    runs-on: ${{ matrix.os }}
    strategy:
      matrix:
        os: [ubuntu-latest, macos-latest, windows-latest]
    
    steps:
    - uses: actions/checkout@v3
    
    - name: Install dependencies (Ubuntu)
      if: runner.os == 'Linux'
      run: sudo apt-get install -y flex bison
    
    - name: Install dependencies (macOS)
      if: runner.os == 'macOS'
      run: brew install flex bison
    
    - name: Build
      run: make
    
    - name: Test
      run: ./formula_parser --test
```

