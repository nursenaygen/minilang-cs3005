# MiniLang interpreter (CS3005)

An interpreter for MiniLang written in C11.

## Build and run
Requirements: a C11 compiler, make, and Python 3 (tests and experiments only).

    make                                   # builds ./minilang
    ./minilang program.ml                  # parse and execute
    ./minilang --tokens program.ml         # show tokens
    ./minilang --ast program.ml            # show the syntax tree
    ./minilang --check program.ml          # syntax check only
    ./minilang --max-steps 1000 program.ml # execute with a step limit
    ./minilang --help

## Tests and experiments
    python3 tests/run_tests.py             # writes tests/results.md
    python3 experiments/run_experiments.py # writes data, tables and charts

## Exit status
0 success, 1 usage, 2 file, 3 lexical, 4 syntax, 5 runtime, 6 resource limit.

## Limits
- Source file: 1 MiB
- Nesting of blocks, parentheses and unary operators: 256
- Height of one expression tree: 1000
- Execution steps: 10000000 by default (--max-steps)

## Modules (src/)
| Files | Responsibility |
|---|---|
| main.c | command-line options and program flow |
| source | reading the source file |
| lexer, token | tokens and token display |
| parser, ast | grammar, syntax tree, tree display |
| environment | variables and nested scopes |
| interpreter | execution and step limit |
| error | error messages |

## Memory ownership
- The source text belongs to Source and lives until the program ends.
- Token text belongs to the token list (token_list_free).
- AST nodes hold their own copies of names and strings (ast_free).
- Each scope owns its variable names; scope_pop releases them.
