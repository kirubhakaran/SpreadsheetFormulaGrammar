/*
 * test_cases.c - Complete Test Case Definitions
 *
 * This file contains all test cases organized by category.
 * Each category tests a specific aspect of the Excel formula grammar.
 */

#include "test_cases.h"
#include <stddef.h>

/* ============================================================================
 * 1. ARITHMETIC OPERATORS
 * ============================================================================ */

static const TestCase arithmetic_tests[] = {
    {"ADD_SIMPLE", "=1+2", 1, "Simple addition"},
    {"ADD_MULTI", "=1+2+3+4+5", 1, "Multiple additions"},
    {"SUB_SIMPLE", "=10-5", 1, "Simple subtraction"},
    {"SUB_NEGATIVE", "=5-10", 1, "Subtraction with negative result"},
    {"MUL_SIMPLE", "=3*4", 1, "Simple multiplication"},
    {"MUL_MULTI", "=2*3*4*5", 1, "Multiple multiplications"},
    {"DIV_SIMPLE", "=100/4", 1, "Simple division"},
    {"DIV_DECIMAL", "=10/3", 1, "Division with decimal result"},
    {"POW_SIMPLE", "=2^3", 1, "Simple power"},
    {"POW_CHAIN", "=2^3^2", 1, "Chained power (right associative)"},
    {"PERCENT_SIMPLE", "=50%", 1, "Simple percentage"},
    {"PERCENT_CALC", "=100*10%", 1, "Percentage in calculation"},
    {"PRECEDENCE_1", "=1+2*3", 1, "Precedence: mul before add"},
    {"PRECEDENCE_2", "=(1+2)*3", 1, "Parentheses override precedence"},
    {"PRECEDENCE_3", "=2^3*4+5", 1, "Complex precedence"},
    {"PRECEDENCE_4", "=10-5-2", 1, "Left associativity"},
    {"UNARY_NEG", "=-5", 1, "Unary negation"},
    {"UNARY_POS", "=+5", 1, "Unary positive"},
    {"UNARY_DOUBLE", "=--5", 1, "Double negation"},
    {"UNARY_CELL", "=-A1", 1, "Negation of cell reference"},
    {"COMPLEX_1", "=(10+5)*(20-15)/5", 1, "Complex expression 1"},
    {"COMPLEX_2", "=((1+2)*(3+4))^2", 1, "Complex expression 2"},
    {"COMPLEX_3", "=100%+50%", 1, "Adding percentages"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 2. CELL REFERENCES
 * ============================================================================ */

static const TestCase cell_ref_tests[] = {
    {"REF_SIMPLE", "=A1", 1, "Simple cell reference"},
    {"REF_MULTI", "=A1+B2+C3", 1, "Multiple cell references"},
    {"REF_ABS_FULL", "=$A$1", 1, "Fully absolute reference"},
    {"REF_ABS_COL", "=$A1", 1, "Absolute column"},
    {"REF_ABS_ROW", "=A$1", 1, "Absolute row"},
    {"REF_MIXED", "=$A1+A$2+$B$3", 1, "Mixed references"},
    {"REF_DOUBLE", "=AA1", 1, "Two-letter column"},
    {"REF_TRIPLE", "=AAA1", 1, "Three-letter column"},
    {"REF_MAX_COL", "=XFD1", 1, "Maximum column (XFD)"},
    {"REF_MAX_ROW", "=A1048576", 1, "Maximum row"},
    {"REF_MAX_BOTH", "=XFD1048576", 1, "Maximum cell reference"},
    {"REF_WITH_OP", "=A1+B1*C1-D1/E1", 1, "References with operators"},
    {"REF_PARENS", "=(A1+B1)*(C1+D1)", 1, "References with parentheses"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 3. RANGES
 * ============================================================================ */

static const TestCase range_tests[] = {
    {"RANGE_SIMPLE", "=A1:B10", 1, "Simple range"},
    {"RANGE_ABS", "=$A$1:$B$10", 1, "Absolute range"},
    {"RANGE_MIXED", "=$A1:B$10", 1, "Mixed absolute range"},
    {"RANGE_SINGLE", "=A1:A1", 1, "Single cell range"},
    {"RANGE_COLUMN", "=A1:A100", 1, "Column range"},
    {"RANGE_ROW", "=A1:Z1", 1, "Row range"},
    {"RANGE_LARGE", "=A1:XFD1048576", 1, "Maximum range"},
    {"RANGE_IN_FUNC", "=SUM(A1:B10)", 1, "Range in function"},
    {"RANGE_MULTI_FUNC", "=SUM(A1:A10,B1:B10)", 1, "Multiple ranges in function"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 4. COMPARISON OPERATORS
 * ============================================================================ */

static const TestCase comparison_tests[] = {
    {"CMP_EQ", "=A1=B1", 1, "Equality"},
    {"CMP_NE", "=A1<>B1", 1, "Not equal"},
    {"CMP_LT", "=A1<B1", 1, "Less than"},
    {"CMP_GT", "=A1>B1", 1, "Greater than"},
    {"CMP_LE", "=A1<=B1", 1, "Less than or equal"},
    {"CMP_GE", "=A1>=B1", 1, "Greater than or equal"},
    {"CMP_NUM", "=A1>10", 1, "Compare to number"},
    {"CMP_STR", "=A1=\"test\"", 1, "Compare to string"},
    {"CMP_CHAIN", "=A1>B1>C1", 1, "Chained comparison"},
    {"CMP_COMPLEX", "=(A1+B1)>=(C1*D1)", 1, "Complex comparison"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 5. STRING OPERATIONS
 * ============================================================================ */

static const TestCase string_tests[] = {
    {"STR_LITERAL", "=\"Hello\"", 1, "String literal"},
    {"STR_EMPTY", "=\"\"", 1, "Empty string"},
    {"STR_SPACES", "=\"Hello World\"", 1, "String with spaces"},
    {"STR_CONCAT", "=\"Hello\"&\" \"&\"World\"", 1, "String concatenation"},
    {"STR_CELL_CONCAT", "=A1&B1", 1, "Cell concatenation"},
    {"STR_MIXED", "=\"Value: \"&A1", 1, "Mixed concatenation"},
    {"STR_MULTI_CONCAT", "=A1&\"-\"&B1&\"-\"&C1", 1, "Multiple concatenation"},
    {"STR_ESCAPE_QUOTE", "=\"Say \"\"Hello\"\"\"", 1, "Escaped quotes"},
    {"STR_WITH_NUM", "=\"Total: \"&SUM(A1:A10)", 1, "String with function"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 6. MATH & TRIGONOMETRY FUNCTIONS
 * ============================================================================ */

static const TestCase math_tests[] = {
    /* Basic Math */
    {"MATH_SUM", "=SUM(A1:A10)", 1, "SUM function"},
    {"MATH_SUM_MULTI", "=SUM(A1:A10,B1:B10,C1:C10)", 1, "SUM multiple ranges"},
    {"MATH_SUMIF", "=SUMIF(A1:A10,\">5\")", 1, "SUMIF function"},
    {"MATH_SUMIFS", "=SUMIFS(A1:A10,B1:B10,\">5\",C1:C10,\"<10\")", 1, "SUMIFS function"},
    {"MATH_SUMPRODUCT", "=SUMPRODUCT(A1:A10,B1:B10)", 1, "SUMPRODUCT function"},
    {"MATH_AVERAGE", "=AVERAGE(A1:A10)", 1, "AVERAGE function"},
    {"MATH_AVERAGEIF", "=AVERAGEIF(A1:A10,\">5\")", 1, "AVERAGEIF function"},
    {"MATH_AVERAGEIFS", "=AVERAGEIFS(A1:A10,B1:B10,\">5\")", 1, "AVERAGEIFS function"},
    {"MATH_PRODUCT", "=PRODUCT(A1:A10)", 1, "PRODUCT function"},

    /* Rounding */
    {"MATH_ROUND", "=ROUND(3.14159,2)", 1, "ROUND function"},
    {"MATH_ROUNDUP", "=ROUNDUP(3.14,1)", 1, "ROUNDUP function"},
    {"MATH_ROUNDDOWN", "=ROUNDDOWN(3.99,0)", 1, "ROUNDDOWN function"},
    {"MATH_CEILING", "=CEILING(2.5,1)", 1, "CEILING function"},
    {"MATH_FLOOR", "=FLOOR(2.5,1)", 1, "FLOOR function"},
    {"MATH_TRUNC", "=TRUNC(3.9)", 1, "TRUNC function"},
    {"MATH_INT", "=INT(3.9)", 1, "INT function"},
    {"MATH_MROUND", "=MROUND(10,3)", 1, "MROUND function"},

    /* Basic Operations */
    {"MATH_ABS", "=ABS(-5)", 1, "ABS function"},
    {"MATH_SIGN", "=SIGN(-5)", 1, "SIGN function"},
    {"MATH_MOD", "=MOD(10,3)", 1, "MOD function"},
    {"MATH_POWER", "=POWER(2,8)", 1, "POWER function"},
    {"MATH_SQRT", "=SQRT(16)", 1, "SQRT function"},
    {"MATH_QUOTIENT", "=QUOTIENT(10,3)", 1, "QUOTIENT function"},
    {"MATH_GCD", "=GCD(12,8)", 1, "GCD function"},
    {"MATH_LCM", "=LCM(4,6)", 1, "LCM function"},

    /* Trigonometry */
    {"MATH_PI", "=PI()", 1, "PI function"},
    {"MATH_SIN", "=SIN(PI()/2)", 1, "SIN function"},
    {"MATH_COS", "=COS(0)", 1, "COS function"},
    {"MATH_TAN", "=TAN(PI()/4)", 1, "TAN function"},
    {"MATH_ASIN", "=ASIN(1)", 1, "ASIN function"},
    {"MATH_ACOS", "=ACOS(0)", 1, "ACOS function"},
    {"MATH_ATAN", "=ATAN(1)", 1, "ATAN function"},
    {"MATH_ATAN2", "=ATAN2(1,1)", 1, "ATAN2 function"},
    {"MATH_SINH", "=SINH(1)", 1, "SINH function"},
    {"MATH_COSH", "=COSH(1)", 1, "COSH function"},
    {"MATH_TANH", "=TANH(1)", 1, "TANH function"},
    {"MATH_DEGREES", "=DEGREES(PI())", 1, "DEGREES function"},
    {"MATH_RADIANS", "=RADIANS(180)", 1, "RADIANS function"},

    /* Exponential & Logarithmic */
    {"MATH_EXP", "=EXP(1)", 1, "EXP function"},
    {"MATH_LN", "=LN(2.71828)", 1, "LN function"},
    {"MATH_LOG", "=LOG(100)", 1, "LOG function"},
    {"MATH_LOG10", "=LOG10(100)", 1, "LOG10 function"},
    {"MATH_LOG_BASE", "=LOG(8,2)", 1, "LOG with base"},

    /* Combinatorics */
    {"MATH_FACT", "=FACT(5)", 1, "FACT function"},
    {"MATH_FACTDOUBLE", "=FACTDOUBLE(7)", 1, "FACTDOUBLE function"},
    {"MATH_COMBIN", "=COMBIN(10,3)", 1, "COMBIN function"},
    {"MATH_COMBINA", "=COMBINA(10,3)", 1, "COMBINA function"},
    {"MATH_PERMUT", "=PERMUT(10,3)", 1, "PERMUT function"},
    {"MATH_PERMUTATIONA", "=PERMUTATIONA(10,3)", 1, "PERMUTATIONA function"},

    /* Random */
    {"MATH_RAND", "=RAND()", 1, "RAND function"},
    {"MATH_RANDBETWEEN", "=RANDBETWEEN(1,100)", 1, "RANDBETWEEN function"},

    /* Other */
    {"MATH_ODD", "=ODD(2)", 1, "ODD function"},
    {"MATH_EVEN", "=EVEN(3)", 1, "EVEN function"},
    {"MATH_ROMAN", "=ROMAN(2024)", 1, "ROMAN function"},
    {"MATH_ARABIC", "=ARABIC(\"MMXXIV\")", 1, "ARABIC function"},
    {"MATH_BASE", "=BASE(255,16)", 1, "BASE function"},
    {"MATH_DECIMAL", "=DECIMAL(\"FF\",16)", 1, "DECIMAL function"},
    {"MATH_AGGREGATE", "=AGGREGATE(1,6,A1:A100)", 1, "AGGREGATE function"},
    {"MATH_SUBTOTAL", "=SUBTOTAL(9,A1:A100)", 1, "SUBTOTAL function"},

    /* Matrix */
    {"MATH_MMULT", "=MMULT(A1:B2,C1:D2)", 1, "MMULT function"},
    {"MATH_MINVERSE", "=MINVERSE(A1:B2)", 1, "MINVERSE function"},
    {"MATH_MDETERM", "=MDETERM(A1:B2)", 1, "MDETERM function"},
    {"MATH_TRANSPOSE", "=TRANSPOSE(A1:D1)", 1, "TRANSPOSE function"},

    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 7. STATISTICAL FUNCTIONS
 * ============================================================================ */

static const TestCase statistical_tests[] = {
    /* Count Functions */
    {"STAT_COUNT", "=COUNT(A1:A100)", 1, "COUNT function"},
    {"STAT_COUNTA", "=COUNTA(A1:A100)", 1, "COUNTA function"},
    {"STAT_COUNTBLANK", "=COUNTBLANK(A1:A100)", 1, "COUNTBLANK function"},
    {"STAT_COUNTIF", "=COUNTIF(A1:A100,\">5\")", 1, "COUNTIF function"},
    {"STAT_COUNTIFS", "=COUNTIFS(A1:A100,\">5\",B1:B100,\"<10\")", 1, "COUNTIFS function"},

    /* Max/Min */
    {"STAT_MAX", "=MAX(A1:A100)", 1, "MAX function"},
    {"STAT_MAXA", "=MAXA(A1:A100)", 1, "MAXA function"},
    {"STAT_MAXIFS", "=MAXIFS(A1:A100,B1:B100,\">5\")", 1, "MAXIFS function"},
    {"STAT_MIN", "=MIN(A1:A100)", 1, "MIN function"},
    {"STAT_MINA", "=MINA(A1:A100)", 1, "MINA function"},
    {"STAT_MINIFS", "=MINIFS(A1:A100,B1:B100,\">5\")", 1, "MINIFS function"},

    /* Central Tendency */
    {"STAT_MEDIAN", "=MEDIAN(A1:A100)", 1, "MEDIAN function"},
    {"STAT_MODE", "=MODE(A1:A100)", 1, "MODE function"},
    {"STAT_MODE_SNGL", "=MODE.SNGL(A1:A100)", 1, "MODE.SNGL function"},
    {"STAT_MODE_MULT", "=MODE.MULT(A1:A100)", 1, "MODE.MULT function"},
    {"STAT_GEOMEAN", "=GEOMEAN(A1:A100)", 1, "GEOMEAN function"},
    {"STAT_HARMEAN", "=HARMEAN(A1:A100)", 1, "HARMEAN function"},
    {"STAT_TRIMMEAN", "=TRIMMEAN(A1:A100,0.1)", 1, "TRIMMEAN function"},

    /* Variance & Standard Deviation */
    {"STAT_STDEV", "=STDEV(A1:A100)", 1, "STDEV function"},
    {"STAT_STDEV_S", "=STDEV.S(A1:A100)", 1, "STDEV.S function"},
    {"STAT_STDEV_P", "=STDEV.P(A1:A100)", 1, "STDEV.P function"},
    {"STAT_STDEVP", "=STDEVP(A1:A100)", 1, "STDEVP function"},
    {"STAT_VAR", "=VAR(A1:A100)", 1, "VAR function"},
    {"STAT_VAR_S", "=VAR.S(A1:A100)", 1, "VAR.S function"},
    {"STAT_VAR_P", "=VAR.P(A1:A100)", 1, "VAR.P function"},
    {"STAT_VARP", "=VARP(A1:A100)", 1, "VARP function"},
    {"STAT_AVEDEV", "=AVEDEV(A1:A100)", 1, "AVEDEV function"},
    {"STAT_DEVSQ", "=DEVSQ(A1:A100)", 1, "DEVSQ function"},

    /* Ranking & Percentiles */
    {"STAT_LARGE", "=LARGE(A1:A100,3)", 1, "LARGE function"},
    {"STAT_SMALL", "=SMALL(A1:A100,3)", 1, "SMALL function"},
    {"STAT_RANK", "=RANK(A1,A1:A100)", 1, "RANK function"},
    {"STAT_RANK_EQ", "=RANK.EQ(A1,A1:A100)", 1, "RANK.EQ function"},
    {"STAT_RANK_AVG", "=RANK.AVG(A1,A1:A100)", 1, "RANK.AVG function"},
    {"STAT_PERCENTILE", "=PERCENTILE(A1:A100,0.9)", 1, "PERCENTILE function"},
    {"STAT_PERCENTILE_INC", "=PERCENTILE.INC(A1:A100,0.9)", 1, "PERCENTILE.INC function"},
    {"STAT_PERCENTILE_EXC", "=PERCENTILE.EXC(A1:A100,0.9)", 1, "PERCENTILE.EXC function"},
    {"STAT_PERCENTRANK", "=PERCENTRANK(A1:A100,50)", 1, "PERCENTRANK function"},
    {"STAT_QUARTILE", "=QUARTILE(A1:A100,2)", 1, "QUARTILE function"},

    /* Correlation & Regression */
    {"STAT_CORREL", "=CORREL(A1:A100,B1:B100)", 1, "CORREL function"},
    {"STAT_SLOPE", "=SLOPE(A1:A100,B1:B100)", 1, "SLOPE function"},
    {"STAT_INTERCEPT", "=INTERCEPT(A1:A100,B1:B100)", 1, "INTERCEPT function"},
    {"STAT_RSQ", "=RSQ(A1:A100,B1:B100)", 1, "RSQ function"},
    {"STAT_FORECAST", "=FORECAST(10,A1:A100,B1:B100)", 1, "FORECAST function"},
    {"STAT_TREND", "=TREND(A1:A10,B1:B10,C1:C10)", 1, "TREND function"},
    {"STAT_LINEST", "=LINEST(A1:A10,B1:B10)", 1, "LINEST function"},

    /* Distribution Functions */
    {"STAT_NORM_DIST", "=NORM.DIST(1,0,1,TRUE)", 1, "NORM.DIST function"},
    {"STAT_NORM_INV", "=NORM.INV(0.95,0,1)", 1, "NORM.INV function"},
    {"STAT_NORM_S_DIST", "=NORM.S.DIST(1,TRUE)", 1, "NORM.S.DIST function"},
    {"STAT_NORM_S_INV", "=NORM.S.INV(0.95)", 1, "NORM.S.INV function"},
    {"STAT_T_DIST", "=T.DIST(2,10,TRUE)", 1, "T.DIST function"},
    {"STAT_T_INV", "=T.INV(0.95,10)", 1, "T.INV function"},
    {"STAT_F_DIST", "=F.DIST(2,5,10,TRUE)", 1, "F.DIST function"},
    {"STAT_F_INV", "=F.INV(0.95,5,10)", 1, "F.INV function"},
    {"STAT_CHISQ_DIST", "=CHISQ.DIST(5,3,TRUE)", 1, "CHISQ.DIST function"},
    {"STAT_CHISQ_INV", "=CHISQ.INV(0.95,3)", 1, "CHISQ.INV function"},
    {"STAT_BINOM_DIST", "=BINOM.DIST(5,10,0.5,TRUE)", 1, "BINOM.DIST function"},
    {"STAT_POISSON_DIST", "=POISSON.DIST(3,5,TRUE)", 1, "POISSON.DIST function"},

    /* Testing */
    {"STAT_Z_TEST", "=Z.TEST(A1:A100,50)", 1, "Z.TEST function"},
    {"STAT_T_TEST", "=T.TEST(A1:A100,B1:B100,2,1)", 1, "T.TEST function"},
    {"STAT_F_TEST", "=F.TEST(A1:A100,B1:B100)", 1, "F.TEST function"},

    /* Other */
    {"STAT_SKEW", "=SKEW(A1:A100)", 1, "SKEW function"},
    {"STAT_KURT", "=KURT(A1:A100)", 1, "KURT function"},
    {"STAT_FREQUENCY", "=FREQUENCY(A1:A100,B1:B10)", 1, "FREQUENCY function"},
    {"STAT_FISHER", "=FISHER(0.5)", 1, "FISHER function"},
    {"STAT_FISHERINV", "=FISHERINV(0.5)", 1, "FISHERINV function"},
    {"STAT_STANDARDIZE", "=STANDARDIZE(10,5,2)", 1, "STANDARDIZE function"},

    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 8. LOOKUP & REFERENCE FUNCTIONS
 * ============================================================================ */

static const TestCase lookup_tests[] = {
    /* V/H Lookup */
    {"LOOK_VLOOKUP", "=VLOOKUP(A1,B1:D100,2,FALSE)", 1, "VLOOKUP exact match"},
    {"LOOK_VLOOKUP_APPROX", "=VLOOKUP(A1,B1:D100,3,TRUE)", 1, "VLOOKUP approximate"},
    {"LOOK_HLOOKUP", "=HLOOKUP(A1,A1:Z3,2,FALSE)", 1, "HLOOKUP function"},
    {"LOOK_XLOOKUP", "=XLOOKUP(A1,B1:B100,C1:C100)", 1, "XLOOKUP function"},
    {"LOOK_XLOOKUP_FULL", "=XLOOKUP(A1,B1:B100,C1:D100,\"Not Found\",0,1)", 1, "XLOOKUP with all args"},
    {"LOOK_LOOKUP", "=LOOKUP(A1,B1:B100,C1:C100)", 1, "LOOKUP function"},

    /* Index/Match */
    {"LOOK_INDEX", "=INDEX(A1:D100,5,3)", 1, "INDEX function"},
    {"LOOK_INDEX_ROW", "=INDEX(A1:D100,5,0)", 1, "INDEX entire row"},
    {"LOOK_MATCH", "=MATCH(A1,B1:B100,0)", 1, "MATCH exact"},
    {"LOOK_MATCH_LESS", "=MATCH(A1,B1:B100,1)", 1, "MATCH less than"},
    {"LOOK_XMATCH", "=XMATCH(A1,B1:B100)", 1, "XMATCH function"},
    {"LOOK_INDEX_MATCH", "=INDEX(A1:D100,MATCH(E1,A1:A100,0),3)", 1, "INDEX/MATCH combo"},

    /* Reference Functions */
    {"LOOK_OFFSET", "=OFFSET(A1,5,3)", 1, "OFFSET function"},
    {"LOOK_OFFSET_SIZE", "=OFFSET(A1,5,3,10,5)", 1, "OFFSET with size"},
    {"LOOK_INDIRECT", "=INDIRECT(\"A1\")", 1, "INDIRECT function"},
    {"LOOK_ADDRESS", "=ADDRESS(1,1)", 1, "ADDRESS function"},
    {"LOOK_ADDRESS_FULL", "=ADDRESS(1,1,4,TRUE,\"Sheet1\")", 1, "ADDRESS with all args"},

    /* Row/Column */
    {"LOOK_ROW", "=ROW()", 1, "ROW function"},
    {"LOOK_ROW_REF", "=ROW(A1)", 1, "ROW with reference"},
    {"LOOK_COLUMN", "=COLUMN()", 1, "COLUMN function"},
    {"LOOK_COLUMN_REF", "=COLUMN(A1)", 1, "COLUMN with reference"},
    {"LOOK_ROWS", "=ROWS(A1:A100)", 1, "ROWS function"},
    {"LOOK_COLUMNS", "=COLUMNS(A1:D100)", 1, "COLUMNS function"},

    /* Choose */
    {"LOOK_CHOOSE", "=CHOOSE(2,A1,B1,C1,D1)", 1, "CHOOSE function"},
    {"LOOK_CHOOSECOLS", "=CHOOSECOLS(A1:D100,1,3)", 1, "CHOOSECOLS function"},
    {"LOOK_CHOOSEROWS", "=CHOOSEROWS(A1:D100,1,5,10)", 1, "CHOOSEROWS function"},

    /* Other */
    {"LOOK_TRANSPOSE", "=TRANSPOSE(A1:D100)", 1, "TRANSPOSE function"},
    {"LOOK_HYPERLINK", "=HYPERLINK(\"http://example.com\",\"Link\")", 1, "HYPERLINK function"},
    {"LOOK_FORMULATEXT", "=FORMULATEXT(A1)", 1, "FORMULATEXT function"},
    {"LOOK_AREAS", "=AREAS(A1:B10)", 1, "AREAS function"},

    /* Excel 365 */
    {"LOOK_TAKE", "=TAKE(A1:D100,5)", 1, "TAKE function"},
    {"LOOK_DROP", "=DROP(A1:D100,5)", 1, "DROP function"},
    {"LOOK_EXPAND", "=EXPAND(A1:B5,10,5,0)", 1, "EXPAND function"},
    {"LOOK_VSTACK", "=VSTACK(A1:B5,C1:D5)", 1, "VSTACK function"},
    {"LOOK_HSTACK", "=HSTACK(A1:B5,A6:B10)", 1, "HSTACK function"},
    {"LOOK_TOCOL", "=TOCOL(A1:C3)", 1, "TOCOL function"},
    {"LOOK_TOROW", "=TOROW(A1:C3)", 1, "TOROW function"},

    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 9. TEXT FUNCTIONS
 * ============================================================================ */

static const TestCase text_tests[] = {
    /* Concatenation */
    {"TEXT_CONCATENATE", "=CONCATENATE(A1,\" \",B1)", 1, "CONCATENATE function"},
    {"TEXT_CONCAT", "=CONCAT(A1,\" \",B1)", 1, "CONCAT function"},
    {"TEXT_TEXTJOIN", "=TEXTJOIN(\", \",TRUE,A1:A10)", 1, "TEXTJOIN function"},

    /* Substring */
    {"TEXT_LEFT", "=LEFT(A1,5)", 1, "LEFT function"},
    {"TEXT_RIGHT", "=RIGHT(A1,5)", 1, "RIGHT function"},
    {"TEXT_MID", "=MID(A1,3,5)", 1, "MID function"},
    {"TEXT_LEN", "=LEN(A1)", 1, "LEN function"},

    /* Search */
    {"TEXT_FIND", "=FIND(\"x\",A1)", 1, "FIND function"},
    {"TEXT_FIND_START", "=FIND(\"x\",A1,5)", 1, "FIND with start"},
    {"TEXT_SEARCH", "=SEARCH(\"x\",A1)", 1, "SEARCH function"},

    /* Replace */
    {"TEXT_SUBSTITUTE", "=SUBSTITUTE(A1,\"old\",\"new\")", 1, "SUBSTITUTE function"},
    {"TEXT_SUBSTITUTE_N", "=SUBSTITUTE(A1,\"old\",\"new\",2)", 1, "SUBSTITUTE nth"},
    {"TEXT_REPLACE", "=REPLACE(A1,3,5,\"new\")", 1, "REPLACE function"},

    /* Case */
    {"TEXT_UPPER", "=UPPER(A1)", 1, "UPPER function"},
    {"TEXT_LOWER", "=LOWER(A1)", 1, "LOWER function"},
    {"TEXT_PROPER", "=PROPER(A1)", 1, "PROPER function"},

    /* Cleaning */
    {"TEXT_TRIM", "=TRIM(A1)", 1, "TRIM function"},
    {"TEXT_CLEAN", "=CLEAN(A1)", 1, "CLEAN function"},

    /* Conversion */
    {"TEXT_TEXT", "=TEXT(A1,\"$#,##0.00\")", 1, "TEXT function"},
    {"TEXT_VALUE", "=VALUE(\"123\")", 1, "VALUE function"},
    {"TEXT_FIXED", "=FIXED(1234.567,2)", 1, "FIXED function"},
    {"TEXT_DOLLAR", "=DOLLAR(1234.56)", 1, "DOLLAR function"},

    /* Character */
    {"TEXT_CHAR", "=CHAR(65)", 1, "CHAR function"},
    {"TEXT_CODE", "=CODE(\"A\")", 1, "CODE function"},
    {"TEXT_UNICODE", "=UNICODE(\"A\")", 1, "UNICODE function"},
    {"TEXT_UNICHAR", "=UNICHAR(65)", 1, "UNICHAR function"},

    /* Other */
    {"TEXT_REPT", "=REPT(A1,3)", 1, "REPT function"},
    {"TEXT_T", "=T(A1)", 1, "T function"},
    {"TEXT_N", "=N(A1)", 1, "N function"},
    {"TEXT_EXACT", "=EXACT(A1,B1)", 1, "EXACT function"},

    /* Excel 365 */
    {"TEXT_TEXTBEFORE", "=TEXTBEFORE(A1,\"-\")", 1, "TEXTBEFORE function"},
    {"TEXT_TEXTAFTER", "=TEXTAFTER(A1,\"-\")", 1, "TEXTAFTER function"},
    {"TEXT_TEXTSPLIT", "=TEXTSPLIT(A1,\",\")", 1, "TEXTSPLIT function"},

    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 10. LOGICAL FUNCTIONS
 * ============================================================================ */

static const TestCase logical_tests[] = {
    /* IF */
    {"LOGIC_IF", "=IF(A1>10,\"Yes\",\"No\")", 1, "IF function"},
    {"LOGIC_IF_NESTED", "=IF(A1>10,IF(A1>20,\"High\",\"Med\"),\"Low\")", 1, "Nested IF"},
    {"LOGIC_IFS", "=IFS(A1>20,\"High\",A1>10,\"Med\",TRUE,\"Low\")", 1, "IFS function"},
    {"LOGIC_SWITCH", "=SWITCH(A1,1,\"One\",2,\"Two\",3,\"Three\",\"Other\")", 1, "SWITCH function"},

    /* Boolean */
    {"LOGIC_AND", "=AND(A1>0,B1>0,C1>0)", 1, "AND function"},
    {"LOGIC_OR", "=OR(A1>0,B1>0,C1>0)", 1, "OR function"},
    {"LOGIC_NOT", "=NOT(A1>10)", 1, "NOT function"},
    {"LOGIC_XOR", "=XOR(A1>0,B1>0)", 1, "XOR function"},
    {"LOGIC_TRUE", "=TRUE()", 1, "TRUE function"},
    {"LOGIC_FALSE", "=FALSE()", 1, "FALSE function"},
    {"LOGIC_TRUE_BARE", "=TRUE", 1, "TRUE literal"},
    {"LOGIC_FALSE_BARE", "=FALSE", 1, "FALSE literal"},

    /* Error Handling */
    {"LOGIC_IFERROR", "=IFERROR(A1/B1,0)", 1, "IFERROR function"},
    {"LOGIC_IFNA", "=IFNA(VLOOKUP(A1,B1:C10,2,FALSE),\"Not found\")", 1, "IFNA function"},

    /* Lambda Related */
    {"LOGIC_BYCOL", "=BYCOL(A1:C10,LAMBDA(c,SUM(c)))", 1, "BYCOL function"},
    {"LOGIC_BYROW", "=BYROW(A1:C10,LAMBDA(r,SUM(r)))", 1, "BYROW function"},
    {"LOGIC_MAKEARRAY", "=MAKEARRAY(5,5,LAMBDA(r,c,r*c))", 1, "MAKEARRAY function"},
    {"LOGIC_MAP", "=MAP(A1:A10,LAMBDA(x,x^2))", 1, "MAP function"},
    {"LOGIC_REDUCE", "=REDUCE(0,A1:A10,LAMBDA(acc,x,acc+x))", 1, "REDUCE function"},
    {"LOGIC_SCAN", "=SCAN(0,A1:A10,LAMBDA(acc,x,acc+x))", 1, "SCAN function"},

    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 11. DATE & TIME FUNCTIONS
 * ============================================================================ */

static const TestCase datetime_tests[] = {
    /* Current */
    {"DATE_NOW", "=NOW()", 1, "NOW function"},
    {"DATE_TODAY", "=TODAY()", 1, "TODAY function"},

    /* Create */
    {"DATE_DATE", "=DATE(2024,1,15)", 1, "DATE function"},
    {"DATE_TIME", "=TIME(14,30,0)", 1, "TIME function"},
    {"DATE_DATEVALUE", "=DATEVALUE(\"2024-01-15\")", 1, "DATEVALUE function"},
    {"DATE_TIMEVALUE", "=TIMEVALUE(\"14:30:00\")", 1, "TIMEVALUE function"},

    /* Extract */
    {"DATE_YEAR", "=YEAR(A1)", 1, "YEAR function"},
    {"DATE_MONTH", "=MONTH(A1)", 1, "MONTH function"},
    {"DATE_DAY", "=DAY(A1)", 1, "DAY function"},
    {"DATE_HOUR", "=HOUR(A1)", 1, "HOUR function"},
    {"DATE_MINUTE", "=MINUTE(A1)", 1, "MINUTE function"},
    {"DATE_SECOND", "=SECOND(A1)", 1, "SECOND function"},
    {"DATE_WEEKDAY", "=WEEKDAY(A1)", 1, "WEEKDAY function"},
    {"DATE_WEEKNUM", "=WEEKNUM(A1)", 1, "WEEKNUM function"},
    {"DATE_ISOWEEKNUM", "=ISOWEEKNUM(A1)", 1, "ISOWEEKNUM function"},

    /* Difference */
    {"DATE_DATEDIF_Y", "=DATEDIF(A1,B1,\"Y\")", 1, "DATEDIF years"},
    {"DATE_DATEDIF_M", "=DATEDIF(A1,B1,\"M\")", 1, "DATEDIF months"},
    {"DATE_DATEDIF_D", "=DATEDIF(A1,B1,\"D\")", 1, "DATEDIF days"},
    {"DATE_DAYS", "=DAYS(B1,A1)", 1, "DAYS function"},
    {"DATE_DAYS360", "=DAYS360(A1,B1)", 1, "DAYS360 function"},
    {"DATE_YEARFRAC", "=YEARFRAC(A1,B1)", 1, "YEARFRAC function"},

    /* Add/Shift */
    {"DATE_EDATE", "=EDATE(A1,3)", 1, "EDATE function"},
    {"DATE_EOMONTH", "=EOMONTH(A1,3)", 1, "EOMONTH function"},

    /* Workdays */
    {"DATE_WORKDAY", "=WORKDAY(A1,10)", 1, "WORKDAY function"},
    {"DATE_NETWORKDAYS", "=NETWORKDAYS(A1,B1)", 1, "NETWORKDAYS function"},

    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 12. FINANCIAL FUNCTIONS
 * ============================================================================ */

static const TestCase financial_tests[] = {
    /* Present/Future Value */
    {"FIN_PV", "=PV(0.05/12,360,-1000)", 1, "PV function"},
    {"FIN_FV", "=FV(0.05/12,360,-1000)", 1, "FV function"},
    {"FIN_NPV", "=NPV(0.1,A1:A10)", 1, "NPV function"},
    {"FIN_XNPV", "=XNPV(0.1,A1:A10,B1:B10)", 1, "XNPV function"},

    /* Internal Rate */
    {"FIN_IRR", "=IRR(A1:A10)", 1, "IRR function"},
    {"FIN_XIRR", "=XIRR(A1:A10,B1:B10)", 1, "XIRR function"},
    {"FIN_MIRR", "=MIRR(A1:A10,0.1,0.12)", 1, "MIRR function"},

    /* Payment */
    {"FIN_PMT", "=PMT(0.05/12,360,100000)", 1, "PMT function"},
    {"FIN_PPMT", "=PPMT(0.05/12,1,360,100000)", 1, "PPMT function"},
    {"FIN_IPMT", "=IPMT(0.05/12,1,360,100000)", 1, "IPMT function"},
    {"FIN_RATE", "=RATE(360,-1000,200000)", 1, "RATE function"},
    {"FIN_NPER", "=NPER(0.05/12,-1000,200000)", 1, "NPER function"},

    /* Depreciation */
    {"FIN_DB", "=DB(100000,10000,5,2)", 1, "DB function"},
    {"FIN_DDB", "=DDB(100000,10000,5,2)", 1, "DDB function"},
    {"FIN_SLN", "=SLN(100000,10000,5)", 1, "SLN function"},
    {"FIN_SYD", "=SYD(100000,10000,5,2)", 1, "SYD function"},
    {"FIN_VDB", "=VDB(100000,10000,5,0,2)", 1, "VDB function"},

    /* Interest */
    {"FIN_EFFECT", "=EFFECT(0.12,12)", 1, "EFFECT function"},
    {"FIN_NOMINAL", "=NOMINAL(0.12,12)", 1, "NOMINAL function"},

    /* Bonds */
    {"FIN_PRICE", "=PRICE(A1,B1,0.05,0.1,100,2)", 1, "PRICE function"},
    {"FIN_YIELD", "=YIELD(A1,B1,0.05,95,100,2)", 1, "YIELD function"},
    {"FIN_DURATION", "=DURATION(A1,B1,0.05,0.1,2)", 1, "DURATION function"},

    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 13. INFORMATION FUNCTIONS
 * ============================================================================ */

static const TestCase information_tests[] = {
    /* Type Checking */
    {"INFO_ISBLANK", "=ISBLANK(A1)", 1, "ISBLANK function"},
    {"INFO_ISERROR", "=ISERROR(A1)", 1, "ISERROR function"},
    {"INFO_ISERR", "=ISERR(A1)", 1, "ISERR function"},
    {"INFO_ISNA", "=ISNA(A1)", 1, "ISNA function"},
    {"INFO_ISNUMBER", "=ISNUMBER(A1)", 1, "ISNUMBER function"},
    {"INFO_ISTEXT", "=ISTEXT(A1)", 1, "ISTEXT function"},
    {"INFO_ISLOGICAL", "=ISLOGICAL(A1)", 1, "ISLOGICAL function"},
    {"INFO_ISREF", "=ISREF(A1)", 1, "ISREF function"},
    {"INFO_ISFORMULA", "=ISFORMULA(A1)", 1, "ISFORMULA function"},
    {"INFO_ISEVEN", "=ISEVEN(A1)", 1, "ISEVEN function"},
    {"INFO_ISODD", "=ISODD(A1)", 1, "ISODD function"},

    /* Type Info */
    {"INFO_TYPE", "=TYPE(A1)", 1, "TYPE function"},
    {"INFO_ERROR_TYPE", "=ERROR.TYPE(A1)", 1, "ERROR.TYPE function"},

    /* Cell Info */
    {"INFO_CELL", "=CELL(\"address\",A1)", 1, "CELL function"},

    /* System Info */
    {"INFO_INFO", "=INFO(\"osversion\")", 1, "INFO function"},
    {"INFO_NA", "=NA()", 1, "NA function"},

    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 14. DATABASE FUNCTIONS
 * ============================================================================ */

static const TestCase database_tests[] = {
    {"DB_DSUM", "=DSUM(A1:D100,\"Sales\",E1:E2)", 1, "DSUM function"},
    {"DB_DAVERAGE", "=DAVERAGE(A1:D100,\"Sales\",E1:E2)", 1, "DAVERAGE function"},
    {"DB_DCOUNT", "=DCOUNT(A1:D100,\"Sales\",E1:E2)", 1, "DCOUNT function"},
    {"DB_DCOUNTA", "=DCOUNTA(A1:D100,\"Sales\",E1:E2)", 1, "DCOUNTA function"},
    {"DB_DMAX", "=DMAX(A1:D100,\"Sales\",E1:E2)", 1, "DMAX function"},
    {"DB_DMIN", "=DMIN(A1:D100,\"Sales\",E1:E2)", 1, "DMIN function"},
    {"DB_DGET", "=DGET(A1:D100,\"Sales\",E1:E2)", 1, "DGET function"},
    {"DB_DPRODUCT", "=DPRODUCT(A1:D100,\"Sales\",E1:E2)", 1, "DPRODUCT function"},
    {"DB_DSTDEV", "=DSTDEV(A1:D100,\"Sales\",E1:E2)", 1, "DSTDEV function"},
    {"DB_DVAR", "=DVAR(A1:D100,\"Sales\",E1:E2)", 1, "DVAR function"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 15. ENGINEERING FUNCTIONS
 * ============================================================================ */

static const TestCase engineering_tests[] = {
    /* Conversion */
    {"ENG_CONVERT", "=CONVERT(100,\"m\",\"ft\")", 1, "CONVERT function"},

    /* Number Base */
    {"ENG_BIN2DEC", "=BIN2DEC(\"1010\")", 1, "BIN2DEC function"},
    {"ENG_BIN2HEX", "=BIN2HEX(\"1010\")", 1, "BIN2HEX function"},
    {"ENG_BIN2OCT", "=BIN2OCT(\"1010\")", 1, "BIN2OCT function"},
    {"ENG_DEC2BIN", "=DEC2BIN(10)", 1, "DEC2BIN function"},
    {"ENG_DEC2HEX", "=DEC2HEX(255)", 1, "DEC2HEX function"},
    {"ENG_DEC2OCT", "=DEC2OCT(8)", 1, "DEC2OCT function"},
    {"ENG_HEX2BIN", "=HEX2BIN(\"A\")", 1, "HEX2BIN function"},
    {"ENG_HEX2DEC", "=HEX2DEC(\"FF\")", 1, "HEX2DEC function"},
    {"ENG_HEX2OCT", "=HEX2OCT(\"FF\")", 1, "HEX2OCT function"},
    {"ENG_OCT2BIN", "=OCT2BIN(\"10\")", 1, "OCT2BIN function"},
    {"ENG_OCT2DEC", "=OCT2DEC(\"77\")", 1, "OCT2DEC function"},
    {"ENG_OCT2HEX", "=OCT2HEX(\"77\")", 1, "OCT2HEX function"},

    /* Complex Numbers */
    {"ENG_COMPLEX", "=COMPLEX(3,4)", 1, "COMPLEX function"},
    {"ENG_IMABS", "=IMABS(\"3+4i\")", 1, "IMABS function"},
    {"ENG_IMAGINARY", "=IMAGINARY(\"3+4i\")", 1, "IMAGINARY function"},
    {"ENG_IMREAL", "=IMREAL(\"3+4i\")", 1, "IMREAL function"},
    {"ENG_IMSUM", "=IMSUM(\"3+4i\",\"1+2i\")", 1, "IMSUM function"},
    {"ENG_IMSUB", "=IMSUB(\"3+4i\",\"1+2i\")", 1, "IMSUB function"},
    {"ENG_IMPRODUCT", "=IMPRODUCT(\"3+4i\",\"1+2i\")", 1, "IMPRODUCT function"},
    {"ENG_IMDIV", "=IMDIV(\"3+4i\",\"1+2i\")", 1, "IMDIV function"},
    {"ENG_IMPOWER", "=IMPOWER(\"3+4i\",2)", 1, "IMPOWER function"},
    {"ENG_IMSQRT", "=IMSQRT(\"3+4i\")", 1, "IMSQRT function"},
    {"ENG_IMLOG10", "=IMLOG10(\"3+4i\")", 1, "IMLOG10 function"},
    {"ENG_IMLOG2", "=IMLOG2(\"3+4i\")", 1, "IMLOG2 function"},

    /* Error Function */
    {"ENG_ERF", "=ERF(1)", 1, "ERF function"},
    {"ENG_ERFC", "=ERFC(1)", 1, "ERFC function"},

    /* Comparison */
    {"ENG_GESTEP", "=GESTEP(5,3)", 1, "GESTEP function"},
    {"ENG_DELTA", "=DELTA(5,5)", 1, "DELTA function"},

    /* Bitwise */
    {"ENG_BITAND", "=BITAND(5,3)", 1, "BITAND function"},
    {"ENG_BITOR", "=BITOR(5,3)", 1, "BITOR function"},
    {"ENG_BITXOR", "=BITXOR(5,3)", 1, "BITXOR function"},
    {"ENG_BITLSHIFT", "=BITLSHIFT(4,2)", 1, "BITLSHIFT function"},
    {"ENG_BITRSHIFT", "=BITRSHIFT(16,2)", 1, "BITRSHIFT function"},

    /* Bessel */
    {"ENG_BESSELI", "=BESSELI(1,0)", 1, "BESSELI function"},
    {"ENG_BESSELJ", "=BESSELJ(1,0)", 1, "BESSELJ function"},
    {"ENG_BESSELK", "=BESSELK(1,0)", 1, "BESSELK function"},
    {"ENG_BESSELY", "=BESSELY(1,0)", 1, "BESSELY function"},

    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 16. DYNAMIC ARRAY FUNCTIONS (Excel 365)
 * ============================================================================ */

static const TestCase dynamic_array_tests[] = {
    {"DYN_FILTER", "=FILTER(A1:C100,B1:B100>50)", 1, "FILTER function"},
    {"DYN_FILTER_DEFAULT", "=FILTER(A1:C100,B1:B100>50,\"No results\")", 1, "FILTER with default"},
    {"DYN_SORT", "=SORT(A1:C100)", 1, "SORT function"},
    {"DYN_SORT_COL", "=SORT(A1:C100,2,-1)", 1, "SORT by column desc"},
    {"DYN_SORTBY", "=SORTBY(A1:C100,B1:B100)", 1, "SORTBY function"},
    {"DYN_UNIQUE", "=UNIQUE(A1:A100)", 1, "UNIQUE function"},
    {"DYN_UNIQUE_COLS", "=UNIQUE(A1:A100,FALSE,TRUE)", 1, "UNIQUE by columns"},
    {"DYN_SEQUENCE", "=SEQUENCE(10)", 1, "SEQUENCE single"},
    {"DYN_SEQUENCE_2D", "=SEQUENCE(5,3)", 1, "SEQUENCE 2D"},
    {"DYN_SEQUENCE_FULL", "=SEQUENCE(5,3,10,2)", 1, "SEQUENCE with start/step"},
    {"DYN_RANDARRAY", "=RANDARRAY(5,3)", 1, "RANDARRAY function"},
    {"DYN_RANDARRAY_FULL", "=RANDARRAY(5,3,1,100,TRUE)", 1, "RANDARRAY with params"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 17. LAMBDA & LET (Excel 365)
 * ============================================================================ */

static const TestCase lambda_tests[] = {
    {"LAMBDA_LET", "=LET(x,10,y,20,x+y)", 1, "LET function"},
    {"LAMBDA_LET_COMPLEX", "=LET(data,A1:A100,total,SUM(data),avg,AVERAGE(data),total/avg)", 1, "LET complex"},
    {"LAMBDA_BASIC", "=LAMBDA(x,x^2)", 1, "LAMBDA definition"},
    {"LAMBDA_INVOKE", "=LAMBDA(x,x^2)(5)", 1, "LAMBDA invocation"},
    {"LAMBDA_TWO_ARG", "=LAMBDA(x,y,x+y)(3,4)", 1, "LAMBDA two args"},
    {"LAMBDA_MAP", "=MAP(A1:A10,LAMBDA(x,x*2))", 1, "MAP with LAMBDA"},
    {"LAMBDA_REDUCE", "=REDUCE(0,A1:A10,LAMBDA(acc,x,acc+x))", 1, "REDUCE with LAMBDA"},
    {"LAMBDA_SCAN", "=SCAN(0,A1:A10,LAMBDA(acc,x,acc+x))", 1, "SCAN with LAMBDA"},
    {"LAMBDA_MAKEARRAY", "=MAKEARRAY(3,3,LAMBDA(r,c,r*c))", 1, "MAKEARRAY with LAMBDA"},
    {"LAMBDA_BYCOL", "=BYCOL(A1:C10,LAMBDA(col,SUM(col)))", 1, "BYCOL with LAMBDA"},
    {"LAMBDA_BYROW", "=BYROW(A1:C10,LAMBDA(row,AVERAGE(row)))", 1, "BYROW with LAMBDA"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 18. ERROR VALUES
 * ============================================================================ */

static const TestCase error_tests[] = {
    {"ERR_NULL", "=#NULL!", 1, "#NULL! error"},
    {"ERR_DIV", "=#DIV/0!", 1, "#DIV/0! error"},
    {"ERR_VALUE", "=#VALUE!", 1, "#VALUE! error"},
    {"ERR_REF", "=#REF!", 1, "#REF! error"},
    {"ERR_NAME", "=#NAME?", 1, "#NAME? error"},
    {"ERR_NUM", "=#NUM!", 1, "#NUM! error"},
    {"ERR_NA", "=#N/A", 1, "#N/A error"},
    {"ERR_SPILL", "=#SPILL!", 1, "#SPILL! error"},
    {"ERR_CALC", "=#CALC!", 1, "#CALC! error"},
    {"ERR_IN_FORMULA", "=IFERROR(A1/0,#N/A)", 1, "Error in formula"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 19. ARRAY LITERALS
 * ============================================================================ */

static const TestCase array_tests[] = {
    {"ARR_SIMPLE", "={1,2,3}", 1, "Simple array"},
    {"ARR_2D", "={1,2,3;4,5,6}", 1, "2D array"},
    {"ARR_3X3", "={1,2,3;4,5,6;7,8,9}", 1, "3x3 array"},
    {"ARR_STRING", "={\"a\",\"b\",\"c\"}", 1, "String array"},
    {"ARR_BOOL", "={TRUE,FALSE,TRUE}", 1, "Boolean array"},
    {"ARR_MIXED", "={1,\"a\",TRUE}", 1, "Mixed array"},
    {"ARR_IN_FUNC", "=SUM({1,2,3,4,5})", 1, "Array in function"},
    {"ARR_MMULT", "=MMULT({1,2;3,4},{5,6;7,8})", 1, "Array in MMULT"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 20. COMPLEX FORMULAS
 * ============================================================================ */

static const TestCase complex_tests[] = {
    {"CPX_MULTI_FUNC", "=SUM(A1:A10)+AVERAGE(B1:B10)*2", 1, "Multiple functions"},
    {"CPX_NESTED_IF", "=IF(AND(A1>0,B1<100),SUM(C1:C10),0)", 1, "Nested IF with AND"},
    {"CPX_PERCENT_CALC", "=(A1+B1)/(C1-D1)*100%", 1, "Percentage calculation"},
    {"CPX_INDEX_MATCH", "=INDEX(A1:D100,MATCH(E1,A1:A100,0),MATCH(F1,A1:D1,0))", 1, "INDEX/MATCH 2D"},
    {"CPX_SUMPRODUCT", "=SUMPRODUCT((A1:A100=\"X\")*(B1:B100>10)*(C1:C100))", 1, "SUMPRODUCT criteria"},
    {"CPX_IFERROR_CHAIN", "=IFERROR(VLOOKUP(A1,B1:C100,2,FALSE),VLOOKUP(A1,D1:E100,2,FALSE))", 1, "Chained IFERROR"},
    {"CPX_DEEP_NEST", "=IF(A1>0,IF(B1>0,IF(C1>0,SUM(D1:D10),0),0),0)", 1, "Deeply nested IFs"},
    {"CPX_MATH_CHAIN", "=ROUND(SQRT(ABS(A1-B1)^2+ABS(C1-D1)^2),2)", 1, "Math chain"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * 21. EDGE CASES
 * ============================================================================ */

static const TestCase edge_case_tests[] = {
    {"EDGE_JUST_NUM", "=1", 1, "Just a number"},
    {"EDGE_JUST_STR", "=\"test\"", 1, "Just a string"},
    {"EDGE_JUST_BOOL", "=TRUE", 1, "Just a boolean"},
    {"EDGE_JUST_CELL", "=A1", 1, "Just a cell reference"},
    {"EDGE_LARGE_NUM", "=9999999999999999", 1, "Large number"},
    {"EDGE_SMALL_NUM", "=0.000000000001", 1, "Small decimal"},
    {"EDGE_SCIENTIFIC", "=1.5E10", 1, "Scientific notation"},
    {"EDGE_NEG_SCIENTIFIC", "=-1.5E-10", 1, "Negative scientific"},
    {"EDGE_IMPLICIT", "=@A1:A100", 1, "Implicit intersection"},
    {"EDGE_NO_EQUALS", "1+2", 1, "Without equals sign"},
    {"EDGE_DEEP_PARENS", "=(((((1+2)))))", 1, "Deep parentheses"},
    {NULL, NULL, 0, NULL}
};

/* ============================================================================
 * TEST CATEGORIES ARRAY
 * ============================================================================ */

static TestCategory g_all_categories[] = {
    {"Arithmetic Operators", "Basic math operations", arithmetic_tests, 0},
    {"Cell References", "A1-style cell references", cell_ref_tests, 0},
    {"Ranges", "Cell range references", range_tests, 0},
    {"Comparison Operators", "Comparison and equality", comparison_tests, 0},
    {"String Operations", "String literals and concatenation", string_tests, 0},
    {"Math & Trigonometry", "Mathematical functions", math_tests, 0},
    {"Statistical", "Statistical functions", statistical_tests, 0},
    {"Lookup & Reference", "Lookup functions", lookup_tests, 0},
    {"Text Functions", "Text manipulation", text_tests, 0},
    {"Logical Functions", "Logical operations", logical_tests, 0},
    {"Date & Time", "Date/time functions", datetime_tests, 0},
    {"Financial", "Financial functions", financial_tests, 0},
    {"Information", "Information functions", information_tests, 0},
    {"Database", "Database functions", database_tests, 0},
    {"Engineering", "Engineering functions", engineering_tests, 0},
    {"Dynamic Arrays", "Excel 365 dynamic arrays", dynamic_array_tests, 0},
    {"Lambda & LET", "Excel 365 lambda functions", lambda_tests, 0},
    {"Error Values", "Excel error values", error_tests, 0},
    {"Array Literals", "Array constants", array_tests, 0},
    {"Complex Formulas", "Nested and complex formulas", complex_tests, 0},
    {"Edge Cases", "Edge cases and special syntax", edge_case_tests, 0},
    {NULL, NULL, NULL, 0}
};

/* ============================================================================
 * PUBLIC FUNCTIONS
 * ============================================================================ */

TestCategory *get_all_test_categories(void) {
    return g_all_categories;
}

int get_category_count(void) {
    int count = 0;
    while (g_all_categories[count].name != NULL) {
        count++;
    }
    return count;
}

