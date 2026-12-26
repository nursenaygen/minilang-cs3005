# Test results

| Group | Passed | Total |
|---|---|---|
| lexical | 5 | 5 |
| error | 19 | 19 |
| parsing | 7 | 7 |
| execution | 13 | 13 |
| example | 8 | 8 |

## L01: keywords, identifiers, numbers (PASS)

Input:

~~~
let x = 10;
~~~

Expected (status, stdout, error): `(0, 'Line Column Type Value\n1 1 LET let\n1 5 IDENTIFIER x\n1 7 ASSIGN =\n1 9 NUMBER 10\n1 11 SEMICOLON ;\n1 12 EOF\n', '')`

Actual (status, stdout, stderr): `(0, 'Line Column Type Value\n1 1 LET let\n1 5 IDENTIFIER x\n1 7 ASSIGN =\n1 9 NUMBER 10\n1 11 SEMICOLON ;\n1 12 EOF\n', '')`

## L02: two-character operators (PASS)

Input:

~~~
<= >= == != && ||
~~~

Expected (status, stdout, error): `(0, 'Line Column Type Value\n1 1 LESS_EQUAL <=\n1 4 GREATER_EQUAL >=\n1 7 EQUAL ==\n1 10 NOT_EQUAL !=\n1 13 AND &&\n1 16 OR ||\n1 18 EOF\n', '')`

Actual (status, stdout, stderr): `(0, 'Line Column Type Value\n1 1 LESS_EQUAL <=\n1 4 GREATER_EQUAL >=\n1 7 EQUAL ==\n1 10 NOT_EQUAL !=\n1 13 AND &&\n1 16 OR ||\n1 18 EOF\n', '')`

## L03: comments are skipped, lines counted (PASS)

Input:

~~~
// first
_a2 // second
3.14
~~~

Expected (status, stdout, error): `(0, 'Line Column Type Value\n2 1 IDENTIFIER _a2\n3 1 NUMBER 3.14\n3 5 EOF\n', '')`

Actual (status, stdout, stderr): `(0, 'Line Column Type Value\n2 1 IDENTIFIER _a2\n3 1 NUMBER 3.14\n3 5 EOF\n', '')`

## L04: string escapes and // inside a string (PASS)

Input:

~~~
"a\t\"b\\ // c"
~~~

Expected (status, stdout, error): `(0, 'Line Column Type Value\n1 1 STRING a\\t\\"b\\\\ // c\n1 16 EOF\n', '')`

Actual (status, stdout, stderr): `(0, 'Line Column Type Value\n1 1 STRING a\\t\\"b\\\\ // c\n1 16 EOF\n', '')`

## L05: identifiers are case sensitive (PASS)

Input:

~~~
If if
~~~

Expected (status, stdout, error): `(0, 'Line Column Type Value\n1 1 IDENTIFIER If\n1 4 IF if\n1 6 EOF\n', '')`

Actual (status, stdout, stderr): `(0, 'Line Column Type Value\n1 1 IDENTIFIER If\n1 4 IF if\n1 6 EOF\n', '')`

## L06: invalid character (PASS)

Input:

~~~
let @ = 1;
~~~

Expected (status, stdout, error): `(3, '', 'Lexical error: invalid character')`

Actual (status, stdout, stderr): `(3, '', "L06.ml:1:5: Lexical error: invalid character '@'.\n    let @ = 1;\n        ^\n")`

## L07: malformed number (PASS)

Input:

~~~
let a = 2value;
~~~

Expected (status, stdout, error): `(3, '', 'Lexical error: malformed number')`

Actual (status, stdout, stderr): `(3, '', 'L07.ml:1:9: Lexical error: malformed number.\n    let a = 2value;\n            ^\n')`

## L08: unterminated string (PASS)

Input:

~~~
print("abc);
~~~

Expected (status, stdout, error): `(3, '', 'Lexical error: unterminated string')`

Actual (status, stdout, stderr): `(3, '', 'L08.ml:1:7: Lexical error: unterminated string.\n    print("abc);\n          ^\n')`

## L09: unsupported escape (PASS)

Input:

~~~
print("\q");
~~~

Expected (status, stdout, error): `(3, '', 'Lexical error: unsupported escape')`

Actual (status, stdout, stderr): `(3, '', 'L09.ml:1:8: Lexical error: unsupported escape sequence.\n    print("\\q");\n           ^\n')`

## L10: number out of range (PASS)

Input:

~~~
print(9999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999 ... (408 characters)
~~~

Expected (status, stdout, error): `(3, '', 'Lexical error: number is out of range')`

Actual (status, stdout, stderr): `(3, '', 'L10.ml:1:7: Lexical error: number is out of range.\n    print(9999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999);\n          ^\n')`

## L11: missing source file (PASS)

Input:

~~~
(missing file)
~~~

Expected (status, stdout, error): `(2, '', 'File error')`

Actual (status, stdout, stderr): `(2, '', 'L11.ml: File error: cannot open file (No such file or directory).\n')`

## P01: multiplication binds tighter (PASS)

Input:

~~~
let x = 1 + 2 * 3;
~~~

Expected (status, stdout, error): `(0, 'Program\n  Let x\n    Binary +\n      Number 1\n      Binary *\n        Number 2\n        Number 3\n', '')`

Actual (status, stdout, stderr): `(0, 'Program\n  Let x\n    Binary +\n      Number 1\n      Binary *\n        Number 2\n        Number 3\n', '')`

## P02: left associativity (PASS)

Input:

~~~
x = 20 - 5 - 3;
~~~

Expected (status, stdout, error): `(0, 'Program\n  Assign x\n    Binary -\n      Binary -\n        Number 20\n        Number 5\n      Number 3\n', '')`

Actual (status, stdout, stderr): `(0, 'Program\n  Assign x\n    Binary -\n      Binary -\n        Number 20\n        Number 5\n      Number 3\n', '')`

## P03: nested parentheses override precedence (PASS)

Input:

~~~
x = ((1 + 2)) * 3;
~~~

Expected (status, stdout, error): `(0, 'Program\n  Assign x\n    Binary *\n      Binary +\n        Number 1\n        Number 2\n      Number 3\n', '')`

Actual (status, stdout, stderr): `(0, 'Program\n  Assign x\n    Binary *\n      Binary +\n        Number 1\n        Number 2\n      Number 3\n', '')`

## P04: unary operators (PASS)

Input:

~~~
x = !-+a;
~~~

Expected (status, stdout, error): `(0, 'Program\n  Assign x\n    Unary !\n      Unary -\n        Unary +\n          Variable a\n', '')`

Actual (status, stdout, stderr): `(0, 'Program\n  Assign x\n    Unary !\n      Unary -\n        Unary +\n          Variable a\n', '')`

## P05: if with else (PASS)

Input:

~~~
if (a) { print(1); } else { }
~~~

Expected (status, stdout, error): `(0, 'Program\n  If\n    Condition:\n      Variable a\n    Then:\n      Block\n        Print\n          Number 1\n    Else:\n      Block\n', '')`

Actual (status, stdout, stderr): `(0, 'Program\n  If\n    Condition:\n      Variable a\n    Then:\n      Block\n        Print\n          Number 1\n    Else:\n      Block\n', '')`

## P06: while and print list (PASS)

Input:

~~~
while (0) { print("n", n); }
~~~

Expected (status, stdout, error): `(0, 'Program\n  While\n    Condition:\n      Number 0\n    Body:\n      Block\n        Print\n          String "n"\n          Variable n\n', '')`

Actual (status, stdout, stderr): `(0, 'Program\n  While\n    Condition:\n      Number 0\n    Body:\n      Block\n        Print\n          String "n"\n          Variable n\n', '')`

## P07: check mode does not execute (PASS)

Input:

~~~
print(1 / 0);
~~~

Expected (status, stdout, error): `(0, 'P07.ml: syntax OK\n', '')`

Actual (status, stdout, stderr): `(0, 'P07.ml: syntax OK\n', '')`

## P08: missing semicolon (PASS)

Input:

~~~
let x = 1
~~~

Expected (status, stdout, error): `(4, '', "expected ';'")`

Actual (status, stdout, stderr): `(4, '', "P08.ml:1:10: Syntax error: expected ';', found end of file.\n    let x = 1\n             ^\n")`

## P09: unmatched opening brace (PASS)

Input:

~~~
{ let x = 1;
~~~

Expected (status, stdout, error): `(4, '', "expected '}'")`

Actual (status, stdout, stderr): `(4, '', "P09.ml:1:13: Syntax error: expected '}', found end of file.\n    { let x = 1;\n                ^\n")`

## P10: unmatched closing brace (PASS)

Input:

~~~
}
~~~

Expected (status, stdout, error): `(4, '', 'expected a statement')`

Actual (status, stdout, stderr): `(4, '', "P10.ml:1:1: Syntax error: expected a statement, found '}'.\n    }\n    ^\n")`

## P11: missing parenthesis (PASS)

Input:

~~~
print((1 + 2);
~~~

Expected (status, stdout, error): `(4, '', 'Syntax error')`

Actual (status, stdout, stderr): `(4, '', "P11.ml:1:14: Syntax error: expected ',' or ')', found ';'.\n    print((1 + 2);\n                 ^\n")`

## P12: no output before a later syntax error (PASS)

Input:

~~~
print("early");
let y = ;
~~~

Expected (status, stdout, error): `(4, '', 'expected an expression')`

Actual (status, stdout, stderr): `(4, '', "P12.ml:2:9: Syntax error: expected an expression, found ';'.\n    let y = ;\n            ^\n")`

## P13: excessive nesting (PASS)

Input:

~~~
x = ((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((1))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))) ... (606 characters)
~~~

Expected (status, stdout, error): `(6, '', 'nesting limit')`

Actual (status, stdout, stderr): `(6, '', 'P13.ml:1:261: Resource-limit error: nesting limit of 256 exceeded.\n    x = ((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((1))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))));\n                                                                                                                                                                                                                                                                        ^\n')`

## P14: declaration without value (PASS)

Input:

~~~
let age;
~~~

Expected (status, stdout, error): `(4, '', "expected '='")`

Actual (status, stdout, stderr): `(4, '', "P14.ml:1:8: Syntax error: expected '=', found ';'.\n    let age;\n           ^\n")`

## R01: precedence and associativity (PASS)

Input:

~~~
print(2 + 3 * 4, (2 + 3) * 4, 20 - 5 - 3);
~~~

Expected (status, stdout, error): `(0, '14 20 12\n', '')`

Actual (status, stdout, stderr): `(0, '14 20 12\n', '')`

## R02: unary operators (PASS)

Input:

~~~
print(-5, +5, !3, !0, --2);
~~~

Expected (status, stdout, error): `(0, '-5 5 0 1 2\n', '')`

Actual (status, stdout, stderr): `(0, '-5 5 0 1 2\n', '')`

## R03: decimal arithmetic (PASS)

Input:

~~~
print(7 / 2, 0.1 + 0.2, 1.5 * 2);
~~~

Expected (status, stdout, error): `(0, '3.5 0.3 3\n', '')`

Actual (status, stdout, stderr): `(0, '3.5 0.3 3\n', '')`

## R04: true and false branches (PASS)

Input:

~~~
if (1) { print("T"); } else { print("F"); }
if (0) { print("T"); } else { print("F"); }
~~~

Expected (status, stdout, error): `(0, 'T\nF\n', '')`

Actual (status, stdout, stderr): `(0, 'T\nF\n', '')`

## R05: zero-iteration loop (PASS)

Input:

~~~
while (0) { print("never"); } print("end");
~~~

Expected (status, stdout, error): `(0, 'end\n', '')`

Actual (status, stdout, stderr): `(0, 'end\n', '')`

## R06: multi-iteration loop (PASS)

Input:

~~~
let i = 1; let s = 0; while (i <= 10) { s = s + i; i = i + 1; } print("Sum:", s);
~~~

Expected (status, stdout, error): `(0, 'Sum: 55\n', '')`

Actual (status, stdout, stderr): `(0, 'Sum: 55\n', '')`

## R07: nested loops with fresh inner scope (PASS)

Input:

~~~
let i = 0; while (i < 2) { let j = 0; while (j < 2) { print(i, j); j = j + 1; } i = i + 1; }
~~~

Expected (status, stdout, error): `(0, '0 0\n0 1\n1 0\n1 1\n', '')`

Actual (status, stdout, stderr): `(0, '0 0\n0 1\n1 0\n1 1\n', '')`

## R08: shadowing uses the outer value first (PASS)

Input:

~~~
let x = 10; { let x = x + 10; print(x); } print(x);
~~~

Expected (status, stdout, error): `(0, '20\n10\n', '')`

Actual (status, stdout, stderr): `(0, '20\n10\n', '')`

## R09: assignment to an outer variable (PASS)

Input:

~~~
let x = 10; { x = x + 5; } print(x);
~~~

Expected (status, stdout, error): `(0, '15\n', '')`

Actual (status, stdout, stderr): `(0, '15\n', '')`

## R10: short-circuit AND (PASS)

Input:

~~~
let x = 0; print(x != 0 && 10 / x > 2);
~~~

Expected (status, stdout, error): `(0, '0\n', '')`

Actual (status, stdout, stderr): `(0, '0\n', '')`

## R11: short-circuit OR (PASS)

Input:

~~~
print(1 || 1 / 0);
~~~

Expected (status, stdout, error): `(0, '1\n', '')`

Actual (status, stdout, stderr): `(0, '1\n', '')`

## R12: errors in unexecuted code are ignored (PASS)

Input:

~~~
if (0) { print(nope); } print("ok");
~~~

Expected (status, stdout, error): `(0, 'ok\n', '')`

Actual (status, stdout, stderr): `(0, 'ok\n', '')`

## R13: empty source file (PASS)

Input:

~~~

~~~

Expected (status, stdout, error): `(0, '', '')`

Actual (status, stdout, stderr): `(0, '', '')`

## R14: variable unavailable after block (PASS)

Input:

~~~
{ let y = 1; } print(y);
~~~

Expected (status, stdout, error): `(5, '', "undeclared variable 'y'")`

Actual (status, stdout, stderr): `(5, '', "R14.ml:1:22: Runtime error: undeclared variable 'y'.\n    { let y = 1; } print(y);\n                         ^\n")`

## R15: undeclared assignment (PASS)

Input:

~~~
counter = 1;
~~~

Expected (status, stdout, error): `(5, '', "undeclared variable 'counter'")`

Actual (status, stdout, stderr): `(5, '', "R15.ml:1:1: Runtime error: assignment to undeclared variable 'counter'.\n    counter = 1;\n    ^\n")`

## R16: duplicate declaration (PASS)

Input:

~~~
let x = 1; let x = 2;
~~~

Expected (status, stdout, error): `(5, '', 'already declared')`

Actual (status, stdout, stderr): `(5, '', "R16.ml:1:12: Runtime error: variable 'x' is already declared in this scope.\n    let x = 1; let x = 2;\n               ^\n")`

## R17: division by zero after output (PASS)

Input:

~~~
print(1);
print(2 / 0);
~~~

Expected (status, stdout, error): `(5, '1\n', 'division by zero')`

Actual (status, stdout, stderr): `(5, '1\n', 'R17.ml:2:9: Runtime error: division by zero.\n    print(2 / 0);\n            ^\n')`

## R18: non-finite result (PASS)

Input:

~~~
let x = 10; while (1) { x = x * x; }
~~~

Expected (status, stdout, error): `(5, '', 'not a finite')`

Actual (status, stdout, stderr): `(5, '', 'R18.ml:1:31: Runtime error: result is not a finite number.\n    let x = 10; while (1) { x = x * x; }\n                                  ^\n')`

## R19: infinite loop is stopped (PASS)

Input:

~~~
while (1) { }
~~~

Expected (status, stdout, error): `(6, '', 'step limit')`

Actual (status, stdout, stderr): `(6, '', 'R19.ml:1:1: Resource-limit error: execution-step limit reached.\n    while (1) { }\n    ^\n')`

## average: demonstration program (PASS)

Input:

~~~
// Accumulation and division
let count = 10;
let i = 1;
let sum = 0;
while (i <= count) {
    sum = sum + i;
    i = i + 1;
}
print("Sum:", sum);
print("Average:", sum / count);

~~~

Expected (status, stdout, error): `(0, 'Sum: 55\nAverage: 5.5\n', '')`

Actual (status, stdout, stderr): `(0, 'Sum: 55\nAverage: 5.5\n', '')`

## calculator: demonstration program (PASS)

Input:

~~~
// Precedence, parentheses and unary operators
print(2 + 3 * 4);
print((2 + 3) * 4);
print(-(2 + 4), +7 / 2);

~~~

Expected (status, stdout, error): `(0, '14\n20\n-6 3.5\n', '')`

Actual (status, stdout, stderr): `(0, '14\n20\n-6 3.5\n', '')`

## factorial: demonstration program (PASS)

Input:

~~~
let n = 5;
let result = 1;

while (n > 1) {
    result = result * n;
    n = n - 1;
}

print("Factorial:", result);

~~~

Expected (status, stdout, error): `(0, 'Factorial: 120\n', '')`

Actual (status, stdout, stderr): `(0, 'Factorial: 120\n', '')`

## fibonacci: demonstration program (PASS)

Input:

~~~
// Repeated assignment inside a loop
let a = 0;
let b = 1;
let i = 0;
while (i < 8) {
    print(a);
    let next = a + b;
    a = b;
    b = next;
    i = i + 1;
}

~~~

Expected (status, stdout, error): `(0, '0\n1\n1\n2\n3\n5\n8\n13\n', '')`

Actual (status, stdout, stderr): `(0, '0\n1\n1\n2\n3\n5\n8\n13\n', '')`

## grades: demonstration program (PASS)

Input:

~~~
// Comparisons and nested conditionals
let mark = 75;

if (mark >= 85) {
    print("Grade: A");
} else {
    if (mark >= 70) {
        print("Grade: B");
    } else {
        print("Grade: C or lower");
    }
}

~~~

Expected (status, stdout, error): `(0, 'Grade: B\n', '')`

Actual (status, stdout, stderr): `(0, 'Grade: B\n', '')`

## pattern: demonstration program (PASS)

Input:

~~~
// Nested loops: a triangular multiplication table
let row = 1;
while (row <= 3) {
    let col = 1;
    while (col <= row) {
        print(row, "x", col, "=", row * col);
        col = col + 1;
    }
    row = row + 1;
}

~~~

Expected (status, stdout, error): `(0, '1 x 1 = 1\n2 x 1 = 2\n2 x 2 = 4\n3 x 1 = 3\n3 x 2 = 6\n3 x 3 = 9\n', '')`

Actual (status, stdout, stderr): `(0, '1 x 1 = 1\n2 x 1 = 2\n2 x 2 = 4\n3 x 1 = 3\n3 x 2 = 6\n3 x 3 = 9\n', '')`

## scope: demonstration program (PASS)

Input:

~~~
// Shadowing, outer assignment and local variables
let x = 10;
{
    let x = 20;
    print(x);
}
print(x);
{
    let five = 5;
    x = x + five;
}
print(x);

~~~

Expected (status, stdout, error): `(0, '20\n10\n15\n', '')`

Actual (status, stdout, stderr): `(0, '20\n10\n15\n', '')`

## short_circuit: demonstration program (PASS)

Input:

~~~
// Logical operators avoid an invalid calculation
let x = 0;
if (x != 0 && 10 / x > 2) {
    print("Condition satisfied");
} else {
    print("Division avoided");
}
if (x == 0 || 10 / x > 2) {
    print("Still safe");
}

~~~

Expected (status, stdout, error): `(0, 'Division avoided\nStill safe\n', '')`

Actual (status, stdout, stderr): `(0, 'Division avoided\nStill safe\n', '')`

