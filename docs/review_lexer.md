# Review of the lexer

What it does: reads the source character by character and lexerces tokens with
line and column numbers.

What was tried: "<= <" gives LESS_EQUAL and then LESS. "2value" is rejected as
a malformed number.

Possible improvement: support scientific notation, and count columns in
characters instead of bytes for non-ASCII text in strings.
