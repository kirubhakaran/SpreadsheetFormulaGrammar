# Supported Excel Functions

This parser supports **500+ Excel functions** across all categories.

## Function Categories

| Category | Count | Examples |
|----------|-------|----------|
| Math & Trigonometry | 60+ | SUM, AVERAGE, SIN, COS, LOG |
| Statistical | 90+ | COUNT, MEDIAN, STDEV, NORM.DIST |
| Lookup & Reference | 40+ | VLOOKUP, XLOOKUP, INDEX, MATCH |
| Text | 40+ | LEFT, RIGHT, MID, CONCATENATE |
| Logical | 15+ | IF, AND, OR, NOT, IFS, SWITCH |
| Date & Time | 30+ | DATE, NOW, DATEDIF, NETWORKDAYS |
| Financial | 50+ | NPV, IRR, PMT, PV, FV |
| Information | 20+ | ISBLANK, ISERROR, TYPE, CELL |
| Database | 12 | DSUM, DAVERAGE, DCOUNT, DMAX |
| Engineering | 50+ | CONVERT, BIN2DEC, COMPLEX, ERF |
| Dynamic Arrays | 15+ | FILTER, SORT, UNIQUE, SEQUENCE |
| Lambda | 10+ | LAMBDA, LET, MAP, REDUCE, SCAN |

---

## Math & Trigonometry

### Basic Math
| Function | Syntax | Description |
|----------|--------|-------------|
| SUM | `SUM(num1, ...)` | Sum of values |
| AVERAGE | `AVERAGE(num1, ...)` | Average of values |
| PRODUCT | `PRODUCT(num1, ...)` | Product of values |
| ABS | `ABS(number)` | Absolute value |
| SIGN | `SIGN(number)` | Sign (-1, 0, 1) |
| MOD | `MOD(number, divisor)` | Remainder |
| POWER | `POWER(base, exp)` | Power |
| SQRT | `SQRT(number)` | Square root |
| QUOTIENT | `QUOTIENT(num, denom)` | Integer division |

### Conditional Math
| Function | Syntax | Description |
|----------|--------|-------------|
| SUMIF | `SUMIF(range, criteria, [sum_range])` | Conditional sum |
| SUMIFS | `SUMIFS(sum_range, range1, criteria1, ...)` | Multiple criteria sum |
| AVERAGEIF | `AVERAGEIF(range, criteria, [avg_range])` | Conditional average |
| AVERAGEIFS | `AVERAGEIFS(avg_range, range1, criteria1, ...)` | Multiple criteria average |
| SUMPRODUCT | `SUMPRODUCT(array1, ...)` | Sum of products |

### Rounding
| Function | Syntax | Description |
|----------|--------|-------------|
| ROUND | `ROUND(number, digits)` | Round to digits |
| ROUNDUP | `ROUNDUP(number, digits)` | Round up |
| ROUNDDOWN | `ROUNDDOWN(number, digits)` | Round down |
| CEILING | `CEILING(number, significance)` | Round up to multiple |
| FLOOR | `FLOOR(number, significance)` | Round down to multiple |
| TRUNC | `TRUNC(number, [digits])` | Truncate |
| INT | `INT(number)` | Round down to integer |
| MROUND | `MROUND(number, multiple)` | Round to multiple |

### Trigonometry
| Function | Syntax | Description |
|----------|--------|-------------|
| SIN | `SIN(angle)` | Sine |
| COS | `COS(angle)` | Cosine |
| TAN | `TAN(angle)` | Tangent |
| ASIN | `ASIN(number)` | Arcsine |
| ACOS | `ACOS(number)` | Arccosine |
| ATAN | `ATAN(number)` | Arctangent |
| ATAN2 | `ATAN2(x, y)` | Arctangent from x,y |
| SINH | `SINH(number)` | Hyperbolic sine |
| COSH | `COSH(number)` | Hyperbolic cosine |
| TANH | `TANH(number)` | Hyperbolic tangent |
| PI | `PI()` | Pi constant |
| DEGREES | `DEGREES(angle)` | Radians to degrees |
| RADIANS | `RADIANS(angle)` | Degrees to radians |

### Logarithms & Exponentials
| Function | Syntax | Description |
|----------|--------|-------------|
| EXP | `EXP(number)` | e raised to power |
| LN | `LN(number)` | Natural log |
| LOG | `LOG(number, [base])` | Logarithm |
| LOG10 | `LOG10(number)` | Base-10 log |

### Combinatorics
| Function | Syntax | Description |
|----------|--------|-------------|
| FACT | `FACT(number)` | Factorial |
| FACTDOUBLE | `FACTDOUBLE(number)` | Double factorial |
| COMBIN | `COMBIN(n, k)` | Combinations |
| COMBINA | `COMBINA(n, k)` | Combinations with repetition |
| PERMUT | `PERMUT(n, k)` | Permutations |

### Other Math
| Function | Syntax | Description |
|----------|--------|-------------|
| RAND | `RAND()` | Random 0-1 |
| RANDBETWEEN | `RANDBETWEEN(min, max)` | Random integer |
| GCD | `GCD(num1, ...)` | Greatest common divisor |
| LCM | `LCM(num1, ...)` | Least common multiple |
| ODD | `ODD(number)` | Round to odd |
| EVEN | `EVEN(number)` | Round to even |
| AGGREGATE | `AGGREGATE(func_num, options, ...)` | Aggregate function |
| SUBTOTAL | `SUBTOTAL(func_num, ...)` | Subtotal ignoring hidden |

### Matrix
| Function | Syntax | Description |
|----------|--------|-------------|
| MMULT | `MMULT(array1, array2)` | Matrix multiply |
| MINVERSE | `MINVERSE(array)` | Matrix inverse |
| MDETERM | `MDETERM(array)` | Matrix determinant |
| TRANSPOSE | `TRANSPOSE(array)` | Transpose |

---

## Statistical

### Count Functions
| Function | Syntax | Description |
|----------|--------|-------------|
| COUNT | `COUNT(value1, ...)` | Count numbers |
| COUNTA | `COUNTA(value1, ...)` | Count non-empty |
| COUNTBLANK | `COUNTBLANK(range)` | Count blanks |
| COUNTIF | `COUNTIF(range, criteria)` | Conditional count |
| COUNTIFS | `COUNTIFS(range1, criteria1, ...)` | Multi-criteria count |

### Min/Max
| Function | Syntax | Description |
|----------|--------|-------------|
| MAX | `MAX(num1, ...)` | Maximum |
| MAXA | `MAXA(value1, ...)` | Max including text |
| MAXIFS | `MAXIFS(range, criteria_range1, criteria1, ...)` | Conditional max |
| MIN | `MIN(num1, ...)` | Minimum |
| MINA | `MINA(value1, ...)` | Min including text |
| MINIFS | `MINIFS(range, criteria_range1, criteria1, ...)` | Conditional min |

### Central Tendency
| Function | Syntax | Description |
|----------|--------|-------------|
| MEDIAN | `MEDIAN(num1, ...)` | Median |
| MODE | `MODE(num1, ...)` | Mode |
| MODE.SNGL | `MODE.SNGL(num1, ...)` | Single mode |
| MODE.MULT | `MODE.MULT(num1, ...)` | Multiple modes |
| GEOMEAN | `GEOMEAN(num1, ...)` | Geometric mean |
| HARMEAN | `HARMEAN(num1, ...)` | Harmonic mean |
| TRIMMEAN | `TRIMMEAN(array, percent)` | Trimmed mean |

### Variance & Deviation
| Function | Syntax | Description |
|----------|--------|-------------|
| STDEV | `STDEV(num1, ...)` | Sample std dev |
| STDEV.S | `STDEV.S(num1, ...)` | Sample std dev |
| STDEV.P | `STDEV.P(num1, ...)` | Population std dev |
| VAR | `VAR(num1, ...)` | Sample variance |
| VAR.S | `VAR.S(num1, ...)` | Sample variance |
| VAR.P | `VAR.P(num1, ...)` | Population variance |
| AVEDEV | `AVEDEV(num1, ...)` | Average deviation |
| DEVSQ | `DEVSQ(num1, ...)` | Sum of squared deviations |

### Ranking & Percentiles
| Function | Syntax | Description |
|----------|--------|-------------|
| LARGE | `LARGE(array, k)` | K-th largest |
| SMALL | `SMALL(array, k)` | K-th smallest |
| RANK | `RANK(number, ref, [order])` | Rank |
| RANK.EQ | `RANK.EQ(number, ref, [order])` | Rank (ties=same) |
| RANK.AVG | `RANK.AVG(number, ref, [order])` | Rank (ties=average) |
| PERCENTILE | `PERCENTILE(array, k)` | K-th percentile |
| PERCENTRANK | `PERCENTRANK(array, x)` | Percentile rank |
| QUARTILE | `QUARTILE(array, quart)` | Quartile |

### Regression
| Function | Syntax | Description |
|----------|--------|-------------|
| CORREL | `CORREL(array1, array2)` | Correlation |
| SLOPE | `SLOPE(y_array, x_array)` | Slope |
| INTERCEPT | `INTERCEPT(y_array, x_array)` | Y-intercept |
| RSQ | `RSQ(y_array, x_array)` | R-squared |
| FORECAST | `FORECAST(x, y_array, x_array)` | Forecast |
| TREND | `TREND(y, x, new_x, [const])` | Linear trend |
| LINEST | `LINEST(y, x, [const], [stats])` | Linear regression |

### Distributions
| Function | Syntax | Description |
|----------|--------|-------------|
| NORM.DIST | `NORM.DIST(x, mean, stdev, cumulative)` | Normal distribution |
| NORM.INV | `NORM.INV(prob, mean, stdev)` | Normal inverse |
| NORM.S.DIST | `NORM.S.DIST(z, cumulative)` | Standard normal |
| T.DIST | `T.DIST(x, df, cumulative)` | T distribution |
| T.INV | `T.INV(prob, df)` | T inverse |
| F.DIST | `F.DIST(x, df1, df2, cumulative)` | F distribution |
| CHISQ.DIST | `CHISQ.DIST(x, df, cumulative)` | Chi-square |
| BINOM.DIST | `BINOM.DIST(s, n, p, cumulative)` | Binomial |
| POISSON.DIST | `POISSON.DIST(x, mean, cumulative)` | Poisson |

---

## Lookup & Reference

| Function | Syntax | Description |
|----------|--------|-------------|
| VLOOKUP | `VLOOKUP(value, table, col, [approx])` | Vertical lookup |
| HLOOKUP | `HLOOKUP(value, table, row, [approx])` | Horizontal lookup |
| XLOOKUP | `XLOOKUP(lookup, lookup_array, return_array, ...)` | Modern lookup |
| LOOKUP | `LOOKUP(value, lookup_vector, [result_vector])` | Simple lookup |
| INDEX | `INDEX(array, row, [col])` | Index into array |
| MATCH | `MATCH(value, array, [type])` | Find position |
| XMATCH | `XMATCH(value, array, [match_mode], [search_mode])` | Modern match |
| OFFSET | `OFFSET(ref, rows, cols, [height], [width])` | Offset reference |
| INDIRECT | `INDIRECT(ref_text, [a1])` | Indirect reference |
| ADDRESS | `ADDRESS(row, col, [abs], [a1], [sheet])` | Create address |
| ROW | `ROW([ref])` | Row number |
| COLUMN | `COLUMN([ref])` | Column number |
| ROWS | `ROWS(array)` | Number of rows |
| COLUMNS | `COLUMNS(array)` | Number of columns |
| CHOOSE | `CHOOSE(index, value1, ...)` | Choose by index |
| CHOOSECOLS | `CHOOSECOLS(array, col1, ...)` | Choose columns |
| CHOOSEROWS | `CHOOSEROWS(array, row1, ...)` | Choose rows |
| HYPERLINK | `HYPERLINK(url, [name])` | Create hyperlink |
| FORMULATEXT | `FORMULATEXT(ref)` | Get formula text |

---

## Text Functions

| Function | Syntax | Description |
|----------|--------|-------------|
| CONCATENATE | `CONCATENATE(text1, ...)` | Join text |
| CONCAT | `CONCAT(text1, ...)` | Join text (new) |
| TEXTJOIN | `TEXTJOIN(delim, ignore_empty, text1, ...)` | Join with delimiter |
| LEFT | `LEFT(text, [num])` | Left characters |
| RIGHT | `RIGHT(text, [num])` | Right characters |
| MID | `MID(text, start, num)` | Middle characters |
| LEN | `LEN(text)` | Length |
| FIND | `FIND(find_text, within, [start])` | Find (case-sensitive) |
| SEARCH | `SEARCH(find_text, within, [start])` | Find (case-insensitive) |
| SUBSTITUTE | `SUBSTITUTE(text, old, new, [instance])` | Replace text |
| REPLACE | `REPLACE(text, start, num, new)` | Replace by position |
| UPPER | `UPPER(text)` | Uppercase |
| LOWER | `LOWER(text)` | Lowercase |
| PROPER | `PROPER(text)` | Title case |
| TRIM | `TRIM(text)` | Remove extra spaces |
| CLEAN | `CLEAN(text)` | Remove non-printable |
| TEXT | `TEXT(value, format)` | Format as text |
| VALUE | `VALUE(text)` | Convert to number |
| CHAR | `CHAR(number)` | Character from code |
| CODE | `CODE(text)` | Code from character |
| REPT | `REPT(text, times)` | Repeat text |
| EXACT | `EXACT(text1, text2)` | Exact comparison |
| TEXTBEFORE | `TEXTBEFORE(text, delimiter, ...)` | Text before delimiter |
| TEXTAFTER | `TEXTAFTER(text, delimiter, ...)` | Text after delimiter |
| TEXTSPLIT | `TEXTSPLIT(text, col_delim, [row_delim])` | Split text |

---

## Logical Functions

| Function | Syntax | Description |
|----------|--------|-------------|
| IF | `IF(condition, true_value, [false_value])` | Conditional |
| IFS | `IFS(cond1, value1, ...)` | Multiple conditions |
| SWITCH | `SWITCH(expression, value1, result1, ..., [default])` | Switch/case |
| AND | `AND(logical1, ...)` | All true |
| OR | `OR(logical1, ...)` | Any true |
| NOT | `NOT(logical)` | Negate |
| XOR | `XOR(logical1, ...)` | Exclusive or |
| TRUE | `TRUE()` | True value |
| FALSE | `FALSE()` | False value |
| IFERROR | `IFERROR(value, value_if_error)` | Handle errors |
| IFNA | `IFNA(value, value_if_na)` | Handle #N/A |

---

## Date & Time Functions

| Function | Syntax | Description |
|----------|--------|-------------|
| NOW | `NOW()` | Current date/time |
| TODAY | `TODAY()` | Current date |
| DATE | `DATE(year, month, day)` | Create date |
| TIME | `TIME(hour, minute, second)` | Create time |
| DATEVALUE | `DATEVALUE(date_text)` | Parse date |
| TIMEVALUE | `TIMEVALUE(time_text)` | Parse time |
| YEAR | `YEAR(date)` | Extract year |
| MONTH | `MONTH(date)` | Extract month |
| DAY | `DAY(date)` | Extract day |
| HOUR | `HOUR(time)` | Extract hour |
| MINUTE | `MINUTE(time)` | Extract minute |
| SECOND | `SECOND(time)` | Extract second |
| WEEKDAY | `WEEKDAY(date, [type])` | Day of week |
| WEEKNUM | `WEEKNUM(date, [type])` | Week number |
| ISOWEEKNUM | `ISOWEEKNUM(date)` | ISO week number |
| DATEDIF | `DATEDIF(start, end, unit)` | Date difference |
| DAYS | `DAYS(end, start)` | Days between |
| DAYS360 | `DAYS360(start, end, [method])` | 360-day year |
| YEARFRAC | `YEARFRAC(start, end, [basis])` | Year fraction |
| EDATE | `EDATE(date, months)` | Add months |
| EOMONTH | `EOMONTH(date, months)` | End of month |
| WORKDAY | `WORKDAY(date, days, [holidays])` | Add workdays |
| NETWORKDAYS | `NETWORKDAYS(start, end, [holidays])` | Count workdays |

---

## Dynamic Arrays (Excel 365)

| Function | Syntax | Description |
|----------|--------|-------------|
| FILTER | `FILTER(array, include, [if_empty])` | Filter rows |
| SORT | `SORT(array, [sort_index], [order], [by_col])` | Sort array |
| SORTBY | `SORTBY(array, by_array1, [order1], ...)` | Sort by columns |
| UNIQUE | `UNIQUE(array, [by_col], [exactly_once])` | Unique values |
| SEQUENCE | `SEQUENCE(rows, [cols], [start], [step])` | Generate sequence |
| RANDARRAY | `RANDARRAY([rows], [cols], [min], [max], [integer])` | Random array |
| TAKE | `TAKE(array, rows, [cols])` | Take rows/cols |
| DROP | `DROP(array, rows, [cols])` | Drop rows/cols |
| EXPAND | `EXPAND(array, rows, [cols], [pad])` | Expand array |
| VSTACK | `VSTACK(array1, ...)` | Stack vertically |
| HSTACK | `HSTACK(array1, ...)` | Stack horizontally |
| TOCOL | `TOCOL(array, [ignore], [by_col])` | Convert to column |
| TOROW | `TOROW(array, [ignore], [by_col])` | Convert to row |

---

## Lambda Functions (Excel 365)

| Function | Syntax | Description |
|----------|--------|-------------|
| LAMBDA | `LAMBDA(param1, ..., calculation)` | Define function |
| LET | `LET(name1, value1, ..., calculation)` | Define variables |
| MAP | `MAP(array, lambda)` | Apply to each element |
| REDUCE | `REDUCE(initial, array, lambda)` | Reduce array |
| SCAN | `SCAN(initial, array, lambda)` | Running total |
| MAKEARRAY | `MAKEARRAY(rows, cols, lambda)` | Generate array |
| BYCOL | `BYCOL(array, lambda)` | Apply to columns |
| BYROW | `BYROW(array, lambda)` | Apply to rows |
| ISOMITTED | `ISOMITTED(argument)` | Check if omitted |

---

## Information Functions

| Function | Syntax | Description |
|----------|--------|-------------|
| ISBLANK | `ISBLANK(value)` | Is blank? |
| ISERROR | `ISERROR(value)` | Is any error? |
| ISERR | `ISERR(value)` | Is error (not #N/A)? |
| ISNA | `ISNA(value)` | Is #N/A? |
| ISNUMBER | `ISNUMBER(value)` | Is number? |
| ISTEXT | `ISTEXT(value)` | Is text? |
| ISLOGICAL | `ISLOGICAL(value)` | Is boolean? |
| ISREF | `ISREF(value)` | Is reference? |
| ISFORMULA | `ISFORMULA(ref)` | Is formula? |
| ISEVEN | `ISEVEN(number)` | Is even? |
| ISODD | `ISODD(number)` | Is odd? |
| TYPE | `TYPE(value)` | Value type |
| ERROR.TYPE | `ERROR.TYPE(value)` | Error type |
| CELL | `CELL(info_type, [ref])` | Cell info |
| INFO | `INFO(type_text)` | System info |
| NA | `NA()` | Return #N/A |

---

## Database Functions

| Function | Syntax | Description |
|----------|--------|-------------|
| DSUM | `DSUM(database, field, criteria)` | Sum |
| DAVERAGE | `DAVERAGE(database, field, criteria)` | Average |
| DCOUNT | `DCOUNT(database, field, criteria)` | Count numbers |
| DCOUNTA | `DCOUNTA(database, field, criteria)` | Count non-empty |
| DMAX | `DMAX(database, field, criteria)` | Maximum |
| DMIN | `DMIN(database, field, criteria)` | Minimum |
| DGET | `DGET(database, field, criteria)` | Get single value |
| DPRODUCT | `DPRODUCT(database, field, criteria)` | Product |
| DSTDEV | `DSTDEV(database, field, criteria)` | Sample std dev |
| DVAR | `DVAR(database, field, criteria)` | Sample variance |

---

## Engineering Functions

### Number Base Conversion
| Function | Syntax | Description |
|----------|--------|-------------|
| BIN2DEC | `BIN2DEC(number)` | Binary to decimal |
| BIN2HEX | `BIN2HEX(number, [places])` | Binary to hex |
| BIN2OCT | `BIN2OCT(number, [places])` | Binary to octal |
| DEC2BIN | `DEC2BIN(number, [places])` | Decimal to binary |
| DEC2HEX | `DEC2HEX(number, [places])` | Decimal to hex |
| DEC2OCT | `DEC2OCT(number, [places])` | Decimal to octal |
| HEX2BIN | `HEX2BIN(number, [places])` | Hex to binary |
| HEX2DEC | `HEX2DEC(number)` | Hex to decimal |
| HEX2OCT | `HEX2OCT(number, [places])` | Hex to octal |
| OCT2BIN | `OCT2BIN(number, [places])` | Octal to binary |
| OCT2DEC | `OCT2DEC(number)` | Octal to decimal |
| OCT2HEX | `OCT2HEX(number, [places])` | Octal to hex |

### Complex Numbers
| Function | Syntax | Description |
|----------|--------|-------------|
| COMPLEX | `COMPLEX(real, imag, [suffix])` | Create complex |
| IMABS | `IMABS(complex)` | Absolute value |
| IMAGINARY | `IMAGINARY(complex)` | Imaginary part |
| IMREAL | `IMREAL(complex)` | Real part |
| IMSUM | `IMSUM(complex1, ...)` | Sum |
| IMSUB | `IMSUB(complex1, complex2)` | Subtract |
| IMPRODUCT | `IMPRODUCT(complex1, ...)` | Product |
| IMDIV | `IMDIV(complex1, complex2)` | Divide |
| IMPOWER | `IMPOWER(complex, number)` | Power |
| IMSQRT | `IMSQRT(complex)` | Square root |

### Other Engineering
| Function | Syntax | Description |
|----------|--------|-------------|
| CONVERT | `CONVERT(number, from, to)` | Unit conversion |
| ERF | `ERF(x)` | Error function |
| ERFC | `ERFC(x)` | Complementary error |
| GESTEP | `GESTEP(number, [step])` | Greater than or equal |
| DELTA | `DELTA(number1, [number2])` | Test equality |
| BITAND | `BITAND(num1, num2)` | Bitwise AND |
| BITOR | `BITOR(num1, num2)` | Bitwise OR |
| BITXOR | `BITXOR(num1, num2)` | Bitwise XOR |
| BITLSHIFT | `BITLSHIFT(number, shift)` | Left shift |
| BITRSHIFT | `BITRSHIFT(number, shift)` | Right shift |
| BESSELI | `BESSELI(x, n)` | Modified Bessel In |
| BESSELJ | `BESSELJ(x, n)` | Bessel Jn |
| BESSELK | `BESSELK(x, n)` | Modified Bessel Kn |
| BESSELY | `BESSELY(x, n)` | Bessel Yn |

---

## Financial Functions

| Function | Syntax | Description |
|----------|--------|-------------|
| PV | `PV(rate, nper, pmt, [fv], [type])` | Present value |
| FV | `FV(rate, nper, pmt, [pv], [type])` | Future value |
| NPV | `NPV(rate, value1, ...)` | Net present value |
| XNPV | `XNPV(rate, values, dates)` | NPV with dates |
| IRR | `IRR(values, [guess])` | Internal rate of return |
| XIRR | `XIRR(values, dates, [guess])` | IRR with dates |
| MIRR | `MIRR(values, finance_rate, reinvest_rate)` | Modified IRR |
| PMT | `PMT(rate, nper, pv, [fv], [type])` | Payment |
| PPMT | `PPMT(rate, per, nper, pv, [fv], [type])` | Principal payment |
| IPMT | `IPMT(rate, per, nper, pv, [fv], [type])` | Interest payment |
| RATE | `RATE(nper, pmt, pv, [fv], [type], [guess])` | Interest rate |
| NPER | `NPER(rate, pmt, pv, [fv], [type])` | Number of periods |
| DB | `DB(cost, salvage, life, period, [month])` | Declining balance |
| DDB | `DDB(cost, salvage, life, period, [factor])` | Double declining |
| SLN | `SLN(cost, salvage, life)` | Straight-line |
| SYD | `SYD(cost, salvage, life, per)` | Sum-of-years |
| VDB | `VDB(cost, salvage, life, start, end, ...)` | Variable declining |
| EFFECT | `EFFECT(nominal, npery)` | Effective rate |
| NOMINAL | `NOMINAL(effect, npery)` | Nominal rate |
| PRICE | `PRICE(settle, maturity, rate, yield, redemption, freq, ...)` | Bond price |
| YIELD | `YIELD(settle, maturity, rate, pr, redemption, freq, ...)` | Bond yield |
| DURATION | `DURATION(settle, maturity, coupon, yield, freq, ...)` | Macaulay duration |

