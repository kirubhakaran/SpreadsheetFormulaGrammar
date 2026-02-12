/*
 * test_framework.h - Test Framework Definitions
 *
 * This file contains the test framework utilities for running
 * and reporting test results.
 */

#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>

/* ============================================================================
 * CROSS-PLATFORM COMPATIBILITY
 * ============================================================================ */

/* Platform detection */
#if defined(_WIN32) || defined(_WIN64)
    #define PLATFORM_WINDOWS 1
    #define PLATFORM_NAME "Windows"
#elif defined(__APPLE__) && defined(__MACH__)
    #define PLATFORM_MACOS 1
    #define PLATFORM_NAME "macOS"
#elif defined(__linux__)
    #define PLATFORM_LINUX 1
    #define PLATFORM_NAME "Linux"
#elif defined(__unix__)
    #define PLATFORM_UNIX 1
    #define PLATFORM_NAME "Unix"
#else
    #define PLATFORM_UNKNOWN 1
    #define PLATFORM_NAME "Unknown"
#endif

/* Console colors (disable on Windows by default for cmd.exe compatibility) */
#if defined(PLATFORM_WINDOWS)
    #define USE_COLORS 0
#else
    #define USE_COLORS 1
#endif

#if USE_COLORS
    #define COLOR_RESET   "\033[0m"
    #define COLOR_RED     "\033[31m"
    #define COLOR_GREEN   "\033[32m"
    #define COLOR_YELLOW  "\033[33m"
    #define COLOR_BLUE    "\033[34m"
    #define COLOR_CYAN    "\033[36m"
    #define COLOR_BOLD    "\033[1m"
#else
    #define COLOR_RESET   ""
    #define COLOR_RED     ""
    #define COLOR_GREEN   ""
    #define COLOR_YELLOW  ""
    #define COLOR_BLUE    ""
    #define COLOR_CYAN    ""
    #define COLOR_BOLD    ""
#endif

/* Cross-platform test result markers (ASCII for maximum compatibility) */
#define MARK_PASS "[PASS]"
#define MARK_FAIL "[FAIL]"
#define MARK_SKIP "[SKIP]"
#define MARK_INFO "[INFO]"

/* ============================================================================
 * TEST DATA STRUCTURES
 * ============================================================================ */

/* Test result counters */
typedef struct {
    int total;
    int passed;
    int failed;
    int skipped;
} TestResults;

/* Single test case */
typedef struct {
    const char *name;           /* Short test name */
    const char *formula;        /* Formula to parse */
    int expected_success;       /* 1 = should parse, 0 = should fail */
    const char *description;    /* Human-readable description */
} TestCase;

/* Test category grouping */
typedef struct {
    const char *name;           /* Category name */
    const char *description;    /* Category description */
    const TestCase *tests;      /* Array of test cases (NULL terminated) */
    int test_count;             /* Number of tests (computed at runtime) */
} TestCategory;

/* ============================================================================
 * GLOBAL STATE
 * ============================================================================ */

/* Global test results */
extern TestResults g_test_results;

/* Verbose mode flag */
extern int g_verbose;

/* ============================================================================
 * FUNCTION DECLARATIONS
 * ============================================================================ */

/* Test execution */
int run_single_test(const TestCase *test);
void run_test_category(TestCategory *category);
void run_all_tests(TestCategory *categories);

/* Result reporting */
void print_test_header(void);
void print_category_header(const char *name, const char *description);
void print_test_result(const TestCase *test, int passed);
void print_category_summary(int passed, int total);
void print_final_summary(const TestResults *results);

/* Utility functions */
void list_all_categories(TestCategory *categories);
void print_compiler_info(void);
int count_tests_in_category(const TestCase *tests);
int count_total_tests(TestCategory *categories);

/* Interactive mode */
void run_interactive_mode(void);

/* Help */
void print_usage(const char *program_name);

#endif /* TEST_FRAMEWORK_H */

