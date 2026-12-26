# Review of the parser

What it does: turns the token list into a syntax tree. Each statement type has
its own function, and binary operators are handled by precedence climbing.

What was tried: "20 - 5 - 3" gives a left-nested tree. "print(1" is rejected
with a syntax error.

Possible improvement: report more than one syntax error by skipping to the next
semicolon after an error.
