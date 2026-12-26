#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "ast.h"

#define DEFAULT_MAX_STEPS 10000000ULL

/*
 * Runs a parsed program. One step is charged when a statement begins and
 * each time a while condition is evaluated. The blocks that form the body
 * of if/while are not charged separately.
 * Returns 0 on success, otherwise an ErrorCategory (already reported).
 * steps_used may be NULL.
 */
int interpreter_run(const Node *program, unsigned long long max_steps,
                    unsigned long long *steps_used);

#endif
