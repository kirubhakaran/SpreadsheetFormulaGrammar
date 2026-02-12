/*
 * main.c - Spreadsheet Formula Parser Entry Point
 *
 * This is the main entry point for the formula parser.
 * The code is organized into modular components:
 *
 *   - ast.h/ast.c           : AST node definitions and functions
 *   - test_framework.h/c    : Test execution framework
 *   - test_cases.h/c        : All test case definitions
 *   - formula.l             : Flex lexer specification
 *   - formula.y             : Bison grammar specification
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "test_framework.h"
#include "test_cases.h"

/* ============================================================================
 * EXTERNAL DECLARATIONS
 * ============================================================================ */

/* Parser interface */
extern int yyparse(void);
extern int yylex_destroy(void);
extern ASTNode *formula_root;

/* Flex buffer interface */
typedef struct yy_buffer_state *YY_BUFFER_STATE;
extern YY_BUFFER_STATE yy_scan_string(const char *str);
extern void yy_delete_buffer(YY_BUFFER_STATE buffer);

/* ============================================================================
 * SINGLE FORMULA PARSING
 * ============================================================================ */

static int parse_single_formula(const char *formula) {
    YY_BUFFER_STATE buffer;
    int result;

    printf("\nFormula: %s\n", formula);
    printf("-----------------------------------\n");

    buffer = yy_scan_string(formula);
    formula_root = NULL;
    result = yyparse();

    if (result == 0 && formula_root != NULL) {
        printf("\n  AST:\n");
        print_ast(formula_root, 4);
        printf("\n%sParse: SUCCESS%s\n\n", COLOR_GREEN, COLOR_RESET);
        free_ast(formula_root);
        formula_root = NULL;
        yy_delete_buffer(buffer);
        return 0;
    }

    printf("\n%sParse: FAILED%s\n\n", COLOR_RED, COLOR_RESET);
    yy_delete_buffer(buffer);
    return 1;
}

/* ============================================================================
 * MAIN FUNCTION
 * ============================================================================ */

int main(int argc, char *argv[]) {
    TestCategory *categories = get_all_test_categories();
    int i;

    /* No arguments: run interactive mode */
    if (argc < 2) {
        run_interactive_mode();
        yylex_destroy();
        return 0;
    }

    /* Parse command line arguments */
    for (i = 1; i < argc; i++) {
        /* Run all tests */
        if (strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--test") == 0) {
            g_verbose = 0;
            run_all_tests(categories);
            yylex_destroy();
            return (g_test_results.failed == 0) ? 0 : 1;
        }

        /* Run tests with verbose output */
        else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            g_verbose = 1;
            run_all_tests(categories);
            yylex_destroy();
            return (g_test_results.failed == 0) ? 0 : 1;
        }

        /* Interactive mode */
        else if (strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--interactive") == 0) {
            run_interactive_mode();
            yylex_destroy();
            return 0;
        }

        /* Parse a single formula */
        else if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--formula") == 0) {
            if (i + 1 < argc) {
                int result = parse_single_formula(argv[i + 1]);
                yylex_destroy();
                return result;
            } else {
                fprintf(stderr, "Error: --formula requires an argument\n");
                return 1;
            }
        }

        /* Run specific category */
        else if (strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--category") == 0) {
            if (i + 1 < argc) {
                int cat_num = atoi(argv[i + 1]) - 1;
                int cat_count = get_category_count();

                if (cat_num >= 0 && cat_num < cat_count) {
                    g_verbose = 0;

                    /* Reset results */
                    g_test_results.total = 0;
                    g_test_results.passed = 0;
                    g_test_results.failed = 0;
                    g_test_results.skipped = 0;

                    run_test_category(&categories[cat_num]);
                    yylex_destroy();
                    return (g_test_results.failed == 0) ? 0 : 1;
                } else {
                    fprintf(stderr, "Error: Invalid category number (1-%d)\n", cat_count);
                    list_all_categories(categories);
                    return 1;
                }
            } else {
                fprintf(stderr, "Error: --category requires a number\n");
                return 1;
            }
        }

        /* List all categories */
        else if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--list") == 0) {
            list_all_categories(categories);
            return 0;
        }

        /* Show help */
        else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }

        /* Unknown option */
        else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }

    return 0;
}

