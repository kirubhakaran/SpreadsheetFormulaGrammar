# Usage Guide

## Command Line Options

```bash
./formula_parser [options]
```

| Option | Description |
|--------|-------------|
| `-t`, `--test` | Run all 454 tests |
| `-v`, `--verbose` | Run tests with AST output |
| `-i`, `--interactive` | Interactive mode |
| `-f`, `--formula STR` | Parse a single formula |
| `-c`, `--category N` | Run tests for category N only |
| `-l`, `--list` | List all test categories |
| `-h`, `--help` | Show help |

## Examples

### Run All Tests

```bash
./formula_parser --test
```

Output:
```
================================================================
  SPREADSHEET FORMULA PARSER - COMPREHENSIVE TEST SUITE
================================================================

  Platform: macOS
  Compiler: Clang 15.0.0

  ...

================================================================
                        FINAL RESULTS
================================================================

  Total Tests:  454
  Passed:       454
  Failed:       0
  Success Rate: 100.0%
```

### Parse a Single Formula

```bash
./formula_parser --formula "=SUM(A1:A10)"
```

Output:
```
Formula: =SUM(A1:A10)
-----------------------------------

  AST:
    Function: SUM
      Arguments: (1)
        Arg 1:
          Range:
            Start:
              Cell Reference: A1
            End:
              Cell Reference: A10

Parse: SUCCESS
```

### Complex Formula Examples

```bash
# IF with nested conditions
./formula_parser --formula '=IF(A1>10, "High", "Low")'

# VLOOKUP
./formula_parser --formula '=VLOOKUP(A1, B1:D100, 2, FALSE)'

# LET with variables
./formula_parser --formula '=LET(x, 10, y, 20, x*y)'

# LAMBDA function
./formula_parser --formula '=LAMBDA(x, x^2)(5)'

# Dynamic array FILTER
./formula_parser --formula '=FILTER(A1:C100, B1:B100>50)'

# Complex nested formula
./formula_parser --formula '=INDEX(A1:D100, MATCH(E1, A1:A100, 0), 3)'
```

### Interactive Mode

```bash
./formula_parser --interactive
```

Session example:
```
================================================================
        SPREADSHEET FORMULA PARSER - INTERACTIVE MODE
================================================================

  Enter formulas to parse. Type 'quit' or 'exit' to stop.
  Type 'help' for examples.

>>> =1+2*3
Formula: =1+2*3

  AST:
    Binary Op: +
      Left:
        Number: 1
      Right:
        Binary Op: *
          Left:
            Number: 2
          Right:
            Number: 3

Parse: SUCCESS

>>> =SUM(A1:A10)
Formula: =SUM(A1:A10)

  AST:
    Function: SUM
      Arguments: (1)
        Arg 1:
          Range:
            Start:
              Cell Reference: A1
            End:
              Cell Reference: A10

Parse: SUCCESS

>>> quit
Goodbye!
```

### List Test Categories

```bash
./formula_parser --list
```

Output:
```
Test Categories:
================

   1. Arithmetic Operators      ( 23 tests) - Basic math operations
   2. Cell References           ( 13 tests) - A1-style cell references
   3. Ranges                    (  9 tests) - Cell range references
   4. Comparison Operators      ( 10 tests) - Comparison and equality
   5. String Operations         (  9 tests) - String literals and concatenation
   6. Math & Trigonometry       ( 63 tests) - Mathematical functions
   7. Statistical               ( 66 tests) - Statistical functions
   8. Lookup & Reference        ( 37 tests) - Lookup functions
   9. Text Functions            ( 33 tests) - Text manipulation
  10. Logical Functions         ( 20 tests) - Logical operations
  11. Date & Time               ( 25 tests) - Date/time functions
  12. Financial                 ( 22 tests) - Financial functions
  13. Information               ( 16 tests) - Information functions
  14. Database                  ( 10 tests) - Database functions
  15. Engineering               ( 38 tests) - Engineering functions
  16. Dynamic Arrays            ( 12 tests) - Excel 365 dynamic arrays
  17. Lambda & LET              ( 11 tests) - Excel 365 lambda functions
  18. Error Values              ( 10 tests) - Excel error values
  19. Array Literals            (  8 tests) - Array constants
  20. Complex Formulas          (  8 tests) - Nested and complex formulas
  21. Edge Cases                ( 11 tests) - Edge cases and special syntax

  Total: 454 tests across 21 categories
```

### Run Specific Category

```bash
# Run only Math tests
./formula_parser --category 6

# Run only Statistical tests
./formula_parser --category 7

# Run only LAMBDA tests
./formula_parser --category 17
```

## Exit Codes

| Code | Meaning |
|------|---------|
| 0 | Success (all tests passed / formula parsed) |
| 1 | Failure (tests failed / parse error / invalid arguments) |

## Formula Syntax

### Basic Operators

```
=1+2           # Addition
=10-5          # Subtraction
=3*4           # Multiplication
=10/2          # Division
=2^3           # Power
=50%           # Percentage
```

### Cell References

```
=A1            # Simple reference
=$A$1          # Absolute reference
=$A1           # Mixed (absolute column)
=A$1           # Mixed (absolute row)
=Sheet1!A1     # Sheet reference
='Sheet Name'!A1  # Sheet with spaces
```

### Ranges

```
=A1:B10        # Range
=SUM(A1:A100)  # Range in function
```

### Functions

```
=SUM(1,2,3)
=AVERAGE(A1:A100)
=IF(A1>10, "Yes", "No")
=VLOOKUP(A1, B1:D100, 2, FALSE)
```

### Arrays

```
={1,2,3}           # Row array
={1,2,3;4,5,6}     # 2D array
=SUM({1,2,3,4,5})  # Array in function
```

