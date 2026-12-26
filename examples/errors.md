# Invalid example programs

| Command | Expected error | Exit status |
|---|---|---|
| ./minilang examples/no_such_file.ml | File error | 2 |
| ./minilang examples/bad_char.ml | Lexical error | 3 |
| ./minilang examples/missing_semicolon.ml | Syntax error | 4 |
| ./minilang examples/runtime_error.ml | Runtime error: division by zero | 5 |
| ./minilang examples/undeclared.ml | Runtime error: undeclared variable | 5 |
| ./minilang --max-steps 1000 examples/infinite_loop.ml | Resource-limit error | 6 |
