/*
 * test_cases.h - Test Case Definitions
 *
 * This file contains declarations for all test categories.
 */

#ifndef TEST_CASES_H
#define TEST_CASES_H

#include "test_framework.h"

/* ============================================================================
 * TEST CATEGORY DECLARATIONS
 * ============================================================================ */

/* Get the array of all test categories */
TestCategory *get_all_test_categories(void);

/* Get total number of categories */
int get_category_count(void);

#endif /* TEST_CASES_H */

