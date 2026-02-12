%{
/*
 * Spreadsheet Formula Lexer - Complete Excel Coverage
 * Handles tokenization of Excel/Google Sheets formulas
 *
 * Covers:
 * - All operators (arithmetic, comparison, text, reference)
 * - Cell references (A1, R1C1, absolute/relative/mixed)
 * - Named ranges and structured references
 * - Array literals and constants
 * - All Excel error types
 * - Cross-sheet and external workbook references
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "formula.tab.h"

/* Track line and column for error reporting */
int yycolumn = 1;

#define YY_USER_ACTION \
    yylloc.first_line = yylloc.last_line = yylineno; \
    yylloc.first_column = yycolumn; \
    yylloc.last_column = yycolumn + yyleng - 1; \
    yycolumn += yyleng;

%}

%option noyywrap
%option yylineno
%option case-insensitive

/* Regular expression definitions */
DIGIT       [0-9]
ALPHA       [A-Za-z]
WHITESPACE  [ \t\r]+

/* Cell reference patterns - A1 style
 * Must be careful not to match function names like LOG10, BIN2DEC, etc.
 * A valid cell reference: optional $, then 1-3 letters, optional $, then digits
 * But we need lookahead to avoid matching if followed by (
 */
COLUMN      [A-Za-z]{1,3}
ROW         [1-9][0-9]*
CELLREF     \$?{COLUMN}\$?{ROW}

/* R1C1 style references */
R1C1REF     R(\[?-?{DIGIT}+\]?)?C(\[?-?{DIGIT}+\]?)?

/* Number patterns */
INTEGER     {DIGIT}+
DECIMAL     {DIGIT}+\.{DIGIT}*|\.{DIGIT}+
SCIENTIFIC  ({INTEGER}|{DECIMAL})[Ee][+-]?{INTEGER}
NUMBER      {SCIENTIFIC}|{DECIMAL}|{INTEGER}

/* String pattern - double quotes, with escaped quotes inside */
STRING      \"([^"\\]|\\.|\"\")*\"

/* Function and named range identifier */
IDENTIFIER  [A-Za-z_\\][A-Za-z0-9_\\.]*

/* Sheet reference for cross-sheet formulas */
SHEETREF    ('[^']+'!)|({ALPHA}[A-Za-z0-9_]*!)

/* External workbook reference */
WORKBOOKREF \[[^\]]+\]

/* Structured table reference */
TABLEREF    {IDENTIFIER}\[

%%

{WHITESPACE}    { /* Ignore whitespace */ }

    /* Formula start marker */
"="             { return EQUALS; }

    /* Arithmetic operators */
"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return MULTIPLY; }
"/"             { return DIVIDE; }
"^"             { return POWER; }
"%"             { return PERCENT; }

    /* Comparison operators */
"<>"            { return NE; }
"<="            { return LE; }
">="            { return GE; }
"<"             { return LT; }
">"             { return GT; }

    /* String concatenation */
"&"             { return CONCAT; }

    /* Reference operators */
" "             { return SPACE_OP; }  /* Intersection operator */

    /* Delimiters and brackets */
"("             { return LPAREN; }
")"             { return RPAREN; }
","             { return COMMA; }
":"             { return COLON; }
";"             { return SEMICOLON; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }
"["             { return LBRACKET; }
"]"             { return RBRACKET; }
"@"             { return AT; }
"#"             { return HASH; }

    /* Boolean literals */
"TRUE"          { yylval.bval = 1; return BOOL_TRUE; }
"FALSE"         { yylval.bval = 0; return BOOL_FALSE; }

    /* All Excel Error values */
"#NULL!"        { yylval.sval = strdup(yytext); return ERROR_NULL; }
"#DIV/0!"       { yylval.sval = strdup(yytext); return ERROR_DIV; }
"#VALUE!"       { yylval.sval = strdup(yytext); return ERROR_VALUE; }
"#REF!"         { yylval.sval = strdup(yytext); return ERROR_REF; }
"#NAME?"        { yylval.sval = strdup(yytext); return ERROR_NAME; }
"#NUM!"         { yylval.sval = strdup(yytext); return ERROR_NUM; }
"#N/A"          { yylval.sval = strdup(yytext); return ERROR_NA; }
"#GETTING_DATA" { yylval.sval = strdup(yytext); return ERROR_GETTING_DATA; }
"#SPILL!"       { yylval.sval = strdup(yytext); return ERROR_SPILL; }
"#CALC!"        { yylval.sval = strdup(yytext); return ERROR_CALC; }
"#BLOCKED!"     { yylval.sval = strdup(yytext); return ERROR_BLOCKED; }
"#UNKNOWN!"     { yylval.sval = strdup(yytext); return ERROR_UNKNOWN; }
"#FIELD!"       { yylval.sval = strdup(yytext); return ERROR_FIELD; }
"#CONNECT!"     { yylval.sval = strdup(yytext); return ERROR_CONNECT; }

    /* Structured reference keywords */
"#All"          { return STRUCT_ALL; }
"#Data"         { return STRUCT_DATA; }
"#Headers"      { return STRUCT_HEADERS; }
"#Totals"       { return STRUCT_TOTALS; }
"#This Row"     { return STRUCT_THISROW; }

    /* Lambda and LET keywords (Excel 365) */
"LAMBDA"        { yylval.sval = strdup(yytext); return LAMBDA; }
"LET"           { yylval.sval = strdup(yytext); return LET; }

    /* Function names that look like cell references - match before CELLREF
     * These must be listed explicitly to avoid being matched as cell refs
     */
"LOG10"         { yylval.sval = strdup(yytext); return IDENTIFIER; }
"LOG2"          { yylval.sval = strdup(yytext); return IDENTIFIER; }
"BIN2DEC"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"BIN2HEX"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"BIN2OCT"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"DEC2BIN"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"DEC2HEX"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"DEC2OCT"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"HEX2BIN"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"HEX2DEC"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"HEX2OCT"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"OCT2BIN"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"OCT2DEC"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"OCT2HEX"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"IMLOG10"       { yylval.sval = strdup(yytext); return IDENTIFIER; }
"IMLOG2"        { yylval.sval = strdup(yytext); return IDENTIFIER; }
"T"/"("         { yylval.sval = strdup("T"); return IDENTIFIER; }
"N"/"("         { yylval.sval = strdup("N"); return IDENTIFIER; }

    /* External workbook reference */
{WORKBOOKREF}   { yylval.sval = strdup(yytext); return WORKBOOK_REF; }

    /* Sheet reference for cross-sheet formulas */
{SHEETREF}      { yylval.sval = strdup(yytext); return SHEET_REF; }

    /* R1C1 style cell reference */
{R1C1REF}       { yylval.sval = strdup(yytext); return R1C1_REF; }

    /* A1 style cell reference - must come before IDENTIFIER
     * The grammar will handle disambiguating function calls vs cell refs
     */
{CELLREF}       { yylval.sval = strdup(yytext); return CELL_REF; }

    /* Numbers */
{NUMBER}        { yylval.dval = atof(yytext); return NUMBER; }

    /* String literals - handles doubled quotes for escaping */
{STRING}        {
                    /* Remove outer quotes and handle escaped quotes */
                    int len = strlen(yytext);
                    char *s = (char *)malloc(len);
                    char *dst = s;
                    char *src = yytext + 1;  /* Skip opening quote */
                    while (*src && !(src[0] == '"' && src[1] == '\0')) {
                        if (src[0] == '"' && src[1] == '"') {
                            *dst++ = '"';
                            src += 2;
                        } else if (src[0] == '\\' && src[1]) {
                            src++;
                            switch (*src) {
                                case 'n': *dst++ = '\n'; break;
                                case 't': *dst++ = '\t'; break;
                                case 'r': *dst++ = '\r'; break;
                                default: *dst++ = *src; break;
                            }
                            src++;
                        } else {
                            *dst++ = *src++;
                        }
                    }
                    *dst = '\0';
                    yylval.sval = s;
                    return STRING;
                }

    /* Function names and identifiers (named ranges) */
{IDENTIFIER}    { yylval.sval = strdup(yytext); return IDENTIFIER; }

    /* Newline resets column counter */
\n              { yycolumn = 1; }

    /* Unknown character - report error */
.               {
                    fprintf(stderr, "Error: Unknown character '%c' at line %d, column %d\n",
                            yytext[0], yylineno, yycolumn - 1);
                    return yytext[0];
                }

%%

