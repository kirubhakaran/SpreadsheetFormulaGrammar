# Spreadsheet Formula Grammar Parser

A **complete** Excel formula parser built with **Flex** and **Bison** that supports **ALL Excel formula features** including Excel 365 dynamic arrays and LAMBDA functions.

## Quick Start

```bash
# Build
make

# Run tests (454 tests)
./formula_parser --test

# Parse a formula
./formula_parser --formula "=SUM(A1:A10)"

# Interactive mode
./formula_parser --interactive
```

## Test Results

```
Total Tests:  454
Passed:       454
Failed:       0
Success Rate: 100.0%
```

## Documentation

| Document | Description |
|----------|-------------|
| [USAGE.md](docs/USAGE.md) | How to use the parser (commands, examples) |
| [ARCHITECTURE.md](docs/ARCHITECTURE.md) | Project structure and module design |
| [GRAMMAR.md](docs/GRAMMAR.md) | Complete grammar specification |
| [FUNCTIONS.md](docs/FUNCTIONS.md) | All 500+ supported Excel functions |
| [TESTING.md](docs/TESTING.md) | Test categories and how to add tests |
| [BUILDING.md](docs/BUILDING.md) | Build instructions for all platforms |
| [AGENT.md](docs/AGENT.md) | Instructions for AI agents |

## Features

- ✅ **500+ Excel Functions** - Math, Statistical, Lookup, Text, Date, Financial, etc.
- ✅ **All Operators** - Arithmetic, Comparison, Text concatenation, Reference
- ✅ **Cell References** - A1, $A$1, R1C1, Sheet references, External workbooks
- ✅ **Excel 365** - LAMBDA, LET, FILTER, SORT, UNIQUE, SEQUENCE, etc.
- ✅ **Error Values** - #DIV/0!, #N/A, #REF!, #SPILL!, etc.
- ✅ **Array Literals** - {1,2,3}, {1,2;3,4}
- ✅ **Cross-Platform** - macOS, Linux, Windows

## Project Structure

```
SpreadsheetFormulaGrammar/
├── ast.h/ast.c              # AST definitions and functions
├── test_framework.h/c       # Test execution framework
├── test_cases.h/c           # 454 test cases
├── formula.l                # Flex lexer
├── formula.y                # Bison grammar
├── main.c                   # Entry point
├── Makefile                 # Make build
├── CMakeLists.txt           # CMake build
├── README.md                # This file
└── docs/                    # Documentation
```

## License

MIT License - Free to use and modify.
