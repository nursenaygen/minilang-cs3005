# id, group, purpose, program, options, exit status, stdout, error text
A = ["--ast"]

CASES = [
    ("P01", "parsing", "multiplication binds tighter", "let x = 1 + 2 * 3;",
     A, 0, "Program\n  Let x\n    Binary +\n      Number 1\n      Binary *\n"
     "        Number 2\n        Number 3\n", ""),
    ("P02", "parsing", "left associativity", "x = 20 - 5 - 3;", A, 0,
     "Program\n  Assign x\n    Binary -\n      Binary -\n        Number 20\n"
     "        Number 5\n      Number 3\n", ""),
    ("P03", "parsing", "nested parentheses override precedence",
     "x = ((1 + 2)) * 3;", A, 0,
     "Program\n  Assign x\n    Binary *\n      Binary +\n        Number 1\n"
     "        Number 2\n      Number 3\n", ""),
    ("P04", "parsing", "unary operators", "x = !-+a;", A, 0,
     "Program\n  Assign x\n    Unary !\n      Unary -\n        Unary +\n"
     "          Variable a\n", ""),
    ("P05", "parsing", "if with else", "if (a) { print(1); } else { }", A, 0,
     "Program\n  If\n    Condition:\n      Variable a\n    Then:\n"
     "      Block\n        Print\n          Number 1\n    Else:\n"
     "      Block\n", ""),
    ("P06", "parsing", "while and print list",
     'while (0) { print("n", n); }', A, 0,
     "Program\n  While\n    Condition:\n      Number 0\n    Body:\n"
     '      Block\n        Print\n          String "n"\n'
     "          Variable n\n", ""),
    ("P07", "parsing", "check mode does not execute", "print(1 / 0);",
     ["--check"], 0, "P07.ml: syntax OK\n", ""),
    ("P08", "error", "missing semicolon", "let x = 1", [], 4, "",
     "expected ';'"),
    ("P09", "error", "unmatched opening brace", "{ let x = 1;", [], 4, "",
     "expected '}'"),
    ("P10", "error", "unmatched closing brace", "}", [], 4, "",
     "expected a statement"),
    ("P11", "error", "missing parenthesis", "print((1 + 2);", [], 4, "",
     "Syntax error"),
    ("P12", "error", "no output before a later syntax error",
     'print("early");\nlet y = ;', [], 4, "", "expected an expression"),
    ("P13", "error", "excessive nesting",
     "x = " + "(" * 300 + "1" + ")" * 300 + ";", [], 6, "",
     "nesting limit"),
    ("P14", "error", "declaration without value", "let age;", [], 4, "",
     "expected '='"),
]
