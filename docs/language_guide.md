# MiniLang language guide

## Basics
Case-sensitive. Identifiers start with an ASCII letter or underscore and
continue with letters, digits or underscores. Keywords: let, if, else, while,
print. Comments start with // and run to the end of the line.

## Values
All numbers are C doubles. Literals: 0, 42, 3.14 (no scientific notation).
Zero is false, any other value is true. Comparisons and logical operators give
0 or 1.

## Statements
    let x = 1;
    x = x + 1;
    print("x is", x);
    if (x > 1) { print("yes"); } else { print("no"); }
    while (x < 5) { x = x + 1; }
    { let y = 2; }

Bodies of if and while must use braces. Assignment is not an expression.

## Operators (highest first)
1. parentheses
2. unary + - ! (right to left)
3. * /
4. + -
5. < <= > >=
6. == !=
7. &&
8. ||

Binary operators are left associative. && and || use short-circuit evaluation.

## Scope
Each block creates a new scope, including every loop iteration. Lookup starts
in the innermost scope. Assignment updates the nearest declaration. A block may
shadow an outer variable. Declaring a name twice in one scope is an error. The
initializer is evaluated before the new variable is added.

## Output
print separates items with one space and ends with a newline. Strings are
allowed only as print items. Escapes: \n \t \" \\. Numbers use up to 15
significant digits, so 14 prints as 14 and very large or small values use
exponent form (1e+15). All items are evaluated before anything is printed.

## Floating point
Equality compares stored doubles exactly. Because of rounding, 0.1 + 0.2 is
displayed as 0.3 but 0.1 + 0.2 == 0.3 gives 0.

## Errors
Lexical and syntax errors anywhere stop the program before it runs. Runtime
errors (undeclared or duplicate variable, division by zero, non-finite result)
are reported only for code that is executed. The first error stops processing.

## Limitations
No for, break, continue, functions, arrays or string variables. Variables are
stored in a dynamic array per scope: simple and compact, but lookup is linear,
so very many variables would be slow. A hash table would improve this.
