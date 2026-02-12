/*
 * test_framework.c - Test Framework Implementation
 *
 * This file contains the implementation of test execution and reporting.
 */

#include "test_framework.h"
#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * GLOBAL STATE
 * ============================================================================ */

TestResults g_test_results = {0, 0, 0, 0};
int g_verbose = 0;

/* ============================================================================
 * EXTERNAL DECLARATIONS (from parser)
 * ============================================================================ */

extern int yyparse(void);
extern int yylex_destroy(void);
extern ASTNode *formula_root;

/* Flex buffer interface */
typedef struct yy_buffer_state *YY_BUFFER_STATE;
extern YY_BUFFER_STATE yy_scan_string(const char *str);
extern void yy_delete_buffer(YY_BUFFER_STATE buffer);

/* ============================================================================
 * PARSER INTERFACE
 * ============================================================================ */

static int parse_formula_internal(const char *formula) {
    YY_BUFFER_STATE buffer;
    int result;

    buffer = yy_scan_string(formula);
    formula_root = NULL;
    result = yyparse();

    if (result == 0 && formula_root != NULL) {
        if (g_verbose) {
            printf("\n  AST:\n");
            print_ast(formula_root, 4);
        }
        free_ast(formula_root);
        formula_root = NULL;
        yy_delete_buffer(buffer);
        return 1;  /* Success */
    }

    yy_delete_buffer(buffer);
    return 0;  /* Failure */
}

/* ============================================================================
 * TEST EXECUTION
 * ============================================================================ */

int run_single_test(const TestCase *test) {
    int result = parse_formula_internal(test->formula);
    int success = (result == test->expected_success);

    g_test_results.total++;

    if (success) {
        g_test_results.passed++;
    } else {
        g_test_results.failed++;
    }

    print_test_result(test, success);

    return success;
}

void run_test_category(TestCategory *category) {
    int cat_total = 0;
    int cat_passed = 0;
    const TestCase *test;

    print_category_header(category->name, category->description);

    for (test = category->tests; test->name != NULL; test++) {
        cat_total++;
        if (run_single_test(test)) {
            cat_passed++;
        }
    }

    category->test_count = cat_total;
    print_category_summary(cat_passed, cat_total);
}

void run_all_tests(TestCategory *categories) {
    TestCategory *cat;

    /* Reset results */
    g_test_results.total = 0;
    g_test_results.passed = 0;
    g_test_results.failed = 0;
    g_test_results.skipped = 0;

    print_test_header();

    /* Run all categories */
    for (cat = categories; cat->name != NULL; cat++) {
        run_test_category(cat);
    }

    print_final_summary(&g_test_results);
}

/* ============================================================================
 * RESULT REPORTING
 * ============================================================================ */

void print_test_header(void) {
    printf("\n");
    printf("%s================================================================%s\n", COLOR_BOLD, COLOR_RESET);
    printf("%s  SPREADSHEET FORMULA PARSER - COMPREHENSIVE TEST SUITE%s\n", COLOR_BOLD, COLOR_RESET);
    printf("%s================================================================%s\n", COLOR_BOLD, COLOR_RESET);
    printf("\n");
    print_compiler_info();
}

void print_category_header(const char *name, const char *description) {
    printf("\n%s========================================%s\n", COLOR_CYAN, COLOR_RESET);
    printf("%s%s%s\n", COLOR_BOLD, name, COLOR_RESET);
    printf("%s%s%s\n", COLOR_YELLOW, description, COLOR_RESET);
    printf("%s========================================%s\n", COLOR_CYAN, COLOR_RESET);
}

void print_test_result(const TestCase *test, int passed) {
    if (passed) {
        printf("  %s%s%s %-20s %s\n",
               COLOR_GREEN, MARK_PASS, COLOR_RESET,
               test->name, test->formula);
    } else {
        printf("  %s%s%s %-20s %s\n",
               COLOR_RED, MARK_FAIL, COLOR_RESET,
               test->name, test->formula);
        printf("       Expected: %s, Got: %s\n",
               test->expected_success ? "PASS" : "FAIL",
               test->expected_success ? "FAIL" : "PASS");
    }
}

void print_category_summary(int passed, int total) {
    double percent = (total > 0) ? (100.0 * passed / total) : 0.0;

    printf("\n  Category: %d/%d passed", passed, total);
    if (passed == total) {
        printf(" %s[100%%]%s\n", COLOR_GREEN, COLOR_RESET);
    } else if (percent >= 80.0) {
        printf(" %s[%.1f%%]%s\n", COLOR_YELLOW, percent, COLOR_RESET);
    } else {
        printf(" %s[%.1f%%]%s\n", COLOR_RED, percent, COLOR_RESET);
    }
}

void print_final_summary(const TestResults *results) {
    double success_rate = (results->total > 0)
                          ? (100.0 * results->passed / results->total)
                          : 0.0;

    printf("\n");
    printf("%s================================================================%s\n", COLOR_BOLD, COLOR_RESET);
    printf("%s                        FINAL RESULTS%s\n", COLOR_BOLD, COLOR_RESET);
    printf("%s================================================================%s\n", COLOR_BOLD, COLOR_RESET);
    printf("\n");
    printf("  Total Tests:  %d\n", results->total);
    printf("  %sPassed:%s       %d\n", COLOR_GREEN, COLOR_RESET, results->passed);
    printf("  %sFailed:%s       %d\n",
           results->failed > 0 ? COLOR_RED : COLOR_GREEN,
           COLOR_RESET, results->failed);

    printf("  Success Rate: ");
    if (success_rate == 100.0) {
        printf("%s%.1f%%%s\n", COLOR_GREEN, success_rate, COLOR_RESET);
    } else if (success_rate >= 95.0) {
        printf("%s%.1f%%%s\n", COLOR_YELLOW, success_rate, COLOR_RESET);
    } else {
        printf("%s%.1f%%%s\n", COLOR_RED, success_rate, COLOR_RESET);
    }
    printf("\n");
}

/* ============================================================================
 * UTILITY FUNCTIONS
 * ============================================================================ */

void print_compiler_info(void) {
    printf("  Platform: %s\n", PLATFORM_NAME);
    printf("  Compiler: ");

#if defined(__clang__)
    printf("Clang %d.%d.%d\n", __clang_major__, __clang_minor__, __clang_patchlevel__);
#elif defined(__GNUC__)
    printf("GCC %d.%d.%d\n", __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__);
#elif defined(_MSC_VER)
    printf("MSVC %d\n", _MSC_VER);
#else
    printf("Unknown\n");
#endif
}

int count_tests_in_category(const TestCase *tests) {
    int count = 0;
    while (tests[count].name != NULL) {
        count++;
    }
    return count;
}

int count_total_tests(TestCategory *categories) {
    int total = 0;
    TestCategory *cat;

    for (cat = categories; cat->name != NULL; cat++) {
        total += count_tests_in_category(cat->tests);
    }

    return total;
}

void list_all_categories(TestCategory *categories) {
    TestCategory *cat;
    int i = 1;
    int total_tests = 0;

    printf("\nTest Categories:\n");
    printf("================\n\n");

    for (cat = categories; cat->name != NULL; cat++) {
        int count = count_tests_in_category(cat->tests);
        total_tests += count;
        printf("  %2d. %-25s (%3d tests) - %s\n",
               i++, cat->name, count, cat->description);
    }

    printf("\n  Total: %d tests across %d categories\n\n", total_tests, i - 1);
}

/* ============================================================================
 * INTERACTIVE MODE
 * ============================================================================ */

void run_interactive_mode(void) {
    char input[4096];

    printf("\n");
    printf("%s================================================================%s\n", COLOR_BOLD, COLOR_RESET);
    printf("%s        SPREADSHEET FORMULA PARSER - INTERACTIVE MODE%s\n", COLOR_BOLD, COLOR_RESET);
    printf("%s================================================================%s\n", COLOR_BOLD, COLOR_RESET);
    printf("\n  Enter formulas to parse. Type 'quit' or 'exit' to stop.\n");
    printf("  Type 'help' for examples.\n\n");

    while (1) {
        printf(">>> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        /* Remove trailing newline */
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
            len--;
        }

        /* Skip empty input */
        if (len == 0) continue;

        /* Check for commands */
        if (strcmp(input, "quit") == 0 || strcmp(input, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        if (strcmp(input, "help") == 0) {
            printf("\nExamples:\n");
            printf("  =1+2*3\n");
            printf("  =SUM(A1:A10)\n");
            printf("  =IF(A1>10, \"High\", \"Low\")\n");
            printf("  =VLOOKUP(A1, B1:D100, 2, FALSE)\n");
            printf("  =LET(x, 10, y, 20, x*y)\n");
            printf("  =LAMBDA(x, x^2)(5)\n");
            printf("  ={1,2,3;4,5,6}\n");
            printf("\n");
            continue;
        }

        /* Parse the formula */
        g_verbose = 1;
        printf("\nFormula: %s\n", input);
        if (parse_formula_internal(input)) {
            printf("%sParse: SUCCESS%s\n", COLOR_GREEN, COLOR_RESET);
        } else {
            printf("%sParse: FAILED%s\n", COLOR_RED, COLOR_RESET);
        }
        printf("\n");
        g_verbose = 0;
    }
}

/* ============================================================================
 * HELP
 * ============================================================================ */

void print_usage(const char *program_name) {
    printf("\n");
    printf("Spreadsheet Formula Parser - Cross-Platform Test Suite\n");
    printf("======================================================\n");
    printf("\nUsage: %s [options]\n", program_name);
    printf("\nOptions:\n");
    printf("  -t, --test           Run all tests (summary mode)\n");
    printf("  -v, --verbose        Run tests with AST output\n");
    printf("  -i, --interactive    Interactive mode\n");
    printf("  -f, --formula STR    Parse a single formula\n");
    printf("  -c, --category N     Run tests for category N only\n");
    printf("  -l, --list           List all test categories\n");
    printf("  -h, --help           Show this help\n");
    printf("\nExamples:\n");
    printf("  %s --test\n", program_name);
    printf("  %s --interactive\n", program_name);
    printf("  %s --formula \"=SUM(A1:A10)\"\n", program_name);
    printf("  %s --category 6    # Run Math tests\n", program_name);
    printf("\n");
}

