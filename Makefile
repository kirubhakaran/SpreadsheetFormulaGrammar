# Spreadsheet Formula Grammar - Makefile
# Modular build with separate source files

CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
LDFLAGS = -lm

FLEX = flex
BISON = bison

TARGET = formula_parser

# Source files (modular structure)
SOURCES = main.c ast.c test_framework.c test_cases.c

# Generated files
GENERATED = formula.tab.c formula.tab.h lex.yy.c

.PHONY: all clean test interactive help

all: $(TARGET)

# Generate parser from Bison grammar
formula.tab.c formula.tab.h: formula.y ast.h
	$(BISON) -d -v --debug formula.y

# Generate lexer from Flex specification
lex.yy.c: formula.l formula.tab.h
	$(FLEX) formula.l

# Build the parser executable
$(TARGET): $(SOURCES) formula.tab.c lex.yy.c
	$(CC) $(CFLAGS) -o $@ $(SOURCES) formula.tab.c lex.yy.c $(LDFLAGS)

# Run test suite
test: $(TARGET)
	./$(TARGET) --test

# Run interactive mode
interactive: $(TARGET)
	./$(TARGET) --interactive

# Show help
help:
	@echo "Spreadsheet Formula Grammar Parser"
	@echo ""
	@echo "Available targets:"
	@echo "  all         - Build the parser (default)"
	@echo "  test        - Run the test suite"
	@echo "  interactive - Start interactive mode"
	@echo "  clean       - Remove generated files"
	@echo "  help        - Show this help message"
	@echo ""
	@echo "Usage after building:"
	@echo "  ./$(TARGET) --test              Run test suite"
	@echo "  ./$(TARGET) --interactive       Interactive mode"
	@echo "  ./$(TARGET) --formula \"=SUM(A1:A10)\""

# Clean generated files
clean:
	rm -f $(TARGET) $(GENERATED) formula.output *.o

# Additional debug target
debug: CFLAGS += -DDEBUG -g
debug: $(TARGET)

