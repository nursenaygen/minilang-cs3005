# Review of the interpreter

What it does: walks the syntax tree, keeps variables in a chain of scopes and
counts execution steps.

What was tried: an inner x shadows the outer x (output 2, then 1), and
"0 && 1 / 0" prints 0 without a division error.

Possible improvement: variable lookup is linear; a hash table would be faster
for programs with many variables.
