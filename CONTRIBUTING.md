# Contributing Guide

Thank you for your interest in contributing to the Spreadsheet Formula Parser!

## Getting Started

1. **Fork** the repository
2. **Clone** your fork
3. **Build** the project: `make`
4. **Test** the build: `./formula_parser --test`

## How to Contribute

### Reporting Bugs

1. Check existing issues first
2. Create a new issue with:
   - Formula that fails to parse
   - Expected behavior
   - Actual behavior
   - Platform/OS

### Adding Features

1. Open an issue to discuss the feature
2. Fork and create a feature branch
3. Implement the feature
4. Add tests
5. Submit a pull request

### Adding Test Cases

The easiest way to contribute! Edit `test_cases.c`:

```c
static const TestCase category_tests[] = {
    // Add your test
    {"TEST_NAME", "=FORMULA", 1, "Description"},
    {NULL, NULL, 0, NULL}
};
```

Then run:
```bash
make clean && make && ./formula_parser --test
```

## Code Style

### C Style

```c
// Use 4-space indentation
void function_name(int param) {
    if (condition) {
        do_something();
    } else {
        do_other();
    }
}

// snake_case for functions and variables
int my_variable = 0;
void my_function(void);

// UPPER_CASE for macros
#define MAX_SIZE 1024

// Comments
/* Block comments for documentation */
// Single-line for code comments
```

### Commit Messages

```
type: short description

Longer explanation if needed.

- Bullet points for multiple changes
- Another change
```

Types:
- `feat`: New feature
- `fix`: Bug fix
- `test`: Adding tests
- `docs`: Documentation
- `refactor`: Code refactoring
- `style`: Formatting changes

Examples:
```
feat: add TEXTBEFORE/TEXTAFTER functions

test: add 15 new statistical function tests

fix: handle escaped quotes in strings

docs: update README with new examples
```

## Testing Requirements

1. All existing tests must pass
2. New features need tests
3. Run before submitting:
   ```bash
   make clean && make && ./formula_parser --test
   ```

## Pull Request Process

1. Update documentation if needed
2. Add tests for new features
3. Ensure all tests pass
4. Update CHANGELOG.md
5. Submit PR with clear description

## Directory Structure

```
SpreadsheetFormulaGrammar/
├── ast.h/c              # Modify for AST changes
├── formula.l            # Modify for lexer changes
├── formula.y            # Modify for grammar changes
├── test_cases.c         # Add tests here
├── test_framework.c     # Test infrastructure
├── main.c               # CLI changes
└── docs/                # Documentation
```

## Areas Needing Help

- [ ] More Excel function tests
- [ ] Windows CI testing
- [ ] R1C1 reference improvements
- [ ] Structured table references
- [ ] External workbook references
- [ ] Formula evaluation (not just parsing)

## Questions?

Open an issue with the `question` label.

