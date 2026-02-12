cmake_minimum_required(VERSION 3.16)
project(SpreadsheetFormulaGrammar C)

set(CMAKE_C_STANDARD 11)

# Find Flex and Bison
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

# Generate lexer and parser
BISON_TARGET(FormulaParser
    ${CMAKE_CURRENT_SOURCE_DIR}/formula.y
    ${CMAKE_CURRENT_BINARY_DIR}/formula.tab.c
    DEFINES_FILE ${CMAKE_CURRENT_BINARY_DIR}/formula.tab.h
    COMPILE_FLAGS "-v --debug"
)

FLEX_TARGET(FormulaLexer
    ${CMAKE_CURRENT_SOURCE_DIR}/formula.l
    ${CMAKE_CURRENT_BINARY_DIR}/lex.yy.c
)

ADD_FLEX_BISON_DEPENDENCY(FormulaLexer FormulaParser)

# Include directories (for ast.h, test_framework.h, test_cases.h)
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(${CMAKE_CURRENT_BINARY_DIR})

# Source files (modular structure)
set(SOURCES
    main.c
    ast.c
    test_framework.c
    test_cases.c
)

# Create executable
add_executable(SpreadsheetFormulaGrammar
    ${SOURCES}
    ${BISON_FormulaParser_OUTPUTS}
    ${FLEX_FormulaLexer_OUTPUTS}
)

# Link math library on Unix systems
if(UNIX)
    target_link_libraries(SpreadsheetFormulaGrammar m)
endif()
