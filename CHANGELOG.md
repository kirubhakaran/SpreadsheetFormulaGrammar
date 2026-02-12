# Changelog

All notable changes to this project are documented in this file.

## [1.0.0] - 2025-02-11

### Added
- Complete Excel formula parser with 500+ function support
- 454 comprehensive test cases across 21 categories
- Modular code structure:
  - `ast.h/ast.c` - AST definitions and functions
  - `test_framework.h/c` - Test execution framework
  - `test_cases.h/c` - All test case definitions
  - `formula.l` - Flex lexer
  - `formula.y` - Bison grammar
  - `main.c` - CLI entry point
- Cross-platform support (macOS, Linux, Windows)
- Full documentation in `docs/` directory

### Features
- **Operators:** +, -, *, /, ^, %, &, =, <>, <, >, <=, >=
- **Cell References:** A1, $A$1, $A1, A$1, Sheet1!A1
- **Ranges:** A1:B10, $A$1:$B$10
- **Functions:** 500+ Excel functions
- **Excel 365:** LAMBDA, LET, FILTER, SORT, UNIQUE, SEQUENCE, etc.
- **Error Values:** #DIV/0!, #N/A, #REF!, #SPILL!, etc.
- **Array Literals:** {1,2,3}, {1,2;3,4}
- **Implicit Intersection:** @A1:A100

### Test Categories
1. Arithmetic Operators (23 tests)
2. Cell References (13 tests)
3. Ranges (9 tests)
4. Comparison Operators (10 tests)
5. String Operations (9 tests)
6. Math & Trigonometry (63 tests)
7. Statistical (66 tests)
8. Lookup & Reference (37 tests)
9. Text Functions (33 tests)
10. Logical Functions (20 tests)
11. Date & Time (25 tests)
12. Financial (22 tests)
13. Information (16 tests)
14. Database (10 tests)
15. Engineering (38 tests)
16. Dynamic Arrays (12 tests)
17. Lambda & LET (11 tests)
18. Error Values (10 tests)
19. Array Literals (8 tests)
20. Complex Formulas (8 tests)
21. Edge Cases (11 tests)

### Documentation
- README.md - Project overview
- docs/USAGE.md - User guide
- docs/ARCHITECTURE.md - Code architecture
- docs/GRAMMAR.md - Grammar specification
- docs/FUNCTIONS.md - Function reference
- docs/TESTING.md - Testing guide
- docs/BUILDING.md - Build instructions
- docs/AGENT.md - AI agent instructions

