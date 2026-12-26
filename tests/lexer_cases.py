# id, group, purpose, program, options, exit status, stdout, error text
HEAD = "Line Column Type Value\n"
T = ["--tokens"]

CASES = [
    ("L01", "lexical", "keywords, identifiers, numbers", "let x = 10;", T, 0,
     HEAD + "1 1 LET let\n1 5 IDENTIFIER x\n1 7 ASSIGN =\n1 9 NUMBER 10\n"
     "1 11 SEMICOLON ;\n1 12 EOF\n", ""),
    ("L02", "lexical", "two-character operators", "<= >= == != && ||", T, 0,
     HEAD + "1 1 LESS_EQUAL <=\n1 4 GREATER_EQUAL >=\n1 7 EQUAL ==\n"
     "1 10 NOT_EQUAL !=\n1 13 AND &&\n1 16 OR ||\n1 18 EOF\n", ""),
    ("L03", "lexical", "comments are skipped, lines counted",
     "// first\n_a2 // second\n3.14", T, 0,
     HEAD + "2 1 IDENTIFIER _a2\n3 1 NUMBER 3.14\n3 5 EOF\n", ""),
    ("L04", "lexical", "string escapes and // inside a string",
     r'"a\t\"b\\ // c"', T, 0,
     HEAD + r'1 1 STRING a\t\"b\\ // c' + "\n1 16 EOF\n", ""),
    ("L05", "lexical", "identifiers are case sensitive", "If if", T, 0,
     HEAD + "1 1 IDENTIFIER If\n1 4 IF if\n1 6 EOF\n", ""),
    ("L06", "error", "invalid character", "let @ = 1;", [], 3, "",
     "Lexical error: invalid character"),
    ("L07", "error", "malformed number", "let a = 2value;", [], 3, "",
     "Lexical error: malformed number"),
    ("L08", "error", "unterminated string", 'print("abc);', [], 3, "",
     "Lexical error: unterminated string"),
    ("L09", "error", "unsupported escape", r'print("\q");', [], 3, "",
     "Lexical error: unsupported escape"),
    ("L10", "error", "number out of range", "print(" + "9" * 400 + ");", [],
     3, "", "Lexical error: number is out of range"),
    ("L11", "error", "missing source file", None, [], 2, "", "File error"),
]
