# Experiment plan (written before collecting final results)

Question: how do source size and executed workload affect lexing, parsing and
execution time?

## Hypotheses
- A: lexing, parsing and execution time grow roughly linearly with the number
  of assignment statements (100, 1000, 10000).
- B: execution time and step count grow roughly linearly with the number of
  loop iterations (1000, 10000, 100000); lexing and parsing stay nearly constant.

## Variables
- Independent: statement count (A), iteration count (B).
- Measured: lexing, parsing and execution time, tokens, AST nodes, steps.
- Controlled: same computer, compiler and flags (-std=c11 -O2), same variable
  names and statement structure, no other heavy applications.

## Method
- 10 samples per condition, conditions interleaved.
- Short operations are batched inside one sample and the average is recorded.
- File reading, memory release of lexer/parser results and printing are not
  timed. The final print statement is skipped during timed execution.
- Summary: median; variation: sample standard deviation, minimum, maximum.
