#include "interpreter.h"
#include "environment.h"
#include "error.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    Scope *scope;
    unsigned long long steps;
    unsigned long long max_steps;
    int status;     /* 0 until the first error */
} Interpreter;

static int execute(Interpreter *in, const Node *node);

/* Reports an error at a node and returns 0 ("stop execution"). */
static int fail(Interpreter *in, const Node *node, ErrorCategory category,
                const char *message, const char *name)
{
    error_report(category, node->line, node->column, message, name);
    in->status = category;
    return 0;
}

static int runtime_error(Interpreter *in, const Node *node,
                         const char *message, const char *name)
{
    return fail(in, node, ERR_RUNTIME, message, name);
}

static int out_of_memory(Interpreter *in, const Node *node)
{
    return fail(in, node, ERR_RESOURCE, "out of memory", "");
}

static int charge_step(Interpreter *in, const Node *node)
{
    if (in->steps >= in->max_steps) {
        return fail(in, node, ERR_RESOURCE, "execution-step limit reached", "");
    }
    in->steps++;
    return 1;
}

/* Stores the value of an expression in *result. Returns 0 on error. */
static int evaluate(Interpreter *in, const Node *node, double *result)
{
    double a, b;

    if (node->type == NODE_NUMBER) {
        *result = node->number;
        return 1;
    }
    if (node->type == NODE_VARIABLE) {
        const double *value = scope_lookup(in->scope, node->text);
        if (value == NULL) {
            return runtime_error(in, node, "undeclared variable '%s'",
                                 node->text);
        }
        *result = *value;
        return 1;
    }
    if (!evaluate(in, node->left, &a)) {
        return 0;
    }
    if (node->type == NODE_UNARY) {
        *result = node->op == TOK_MINUS ? -a
                : node->op == TOK_NOT   ? (a == 0)
                : a;
        return 1;
    }

    /* Short circuit: the right side may not be evaluated at all. */
    if (node->op == TOK_AND && a == 0) {
        *result = 0;
        return 1;
    }
    if (node->op == TOK_OR && a != 0) {
        *result = 1;
        return 1;
    }
    if (!evaluate(in, node->right, &b)) {
        return 0;
    }

    switch (node->op) {
    case TOK_AND:
    case TOK_OR:            *result = b != 0; break;
    case TOK_PLUS:          *result = a + b; break;
    case TOK_MINUS:         *result = a - b; break;
    case TOK_STAR:          *result = a * b; break;
    case TOK_SLASH:
        if (b == 0) {
            return runtime_error(in, node, "division by zero", "");
        }
        *result = a / b;
        break;
    case TOK_LESS:          *result = a < b; break;
    case TOK_LESS_EQUAL:    *result = a <= b; break;
    case TOK_GREATER:       *result = a > b; break;
    case TOK_GREATER_EQUAL: *result = a >= b; break;
    case TOK_EQUAL:         *result = a == b; break;
    case TOK_NOT_EQUAL:     *result = a != b; break;
    default:
        return runtime_error(in, node, "unknown operator", "");
    }

    if (!isfinite(*result)) {
        return runtime_error(in, node, "result is not a finite number", "");
    }
    return 1;
}

static int execute_let(Interpreter *in, const Node *node)
{
    double value;
    /* The initializer runs first, so it can see an outer variable. */
    if (!evaluate(in, node->left, &value)) {
        return 0;
    }
    switch (scope_declare(in->scope, node->text, value)) {
    case DECLARE_OK:
        return 1;
    case DECLARE_DUPLICATE:
        return runtime_error(in, node,
                             "variable '%s' is already declared in this scope",
                             node->text);
    case DECLARE_NO_MEMORY:
        break;
    }
    return out_of_memory(in, node);
}

static int execute_assign(Interpreter *in, const Node *node)
{
    double value;
    if (!evaluate(in, node->left, &value)) {
        return 0;
    }
    double *target = scope_lookup(in->scope, node->text);
    if (target == NULL) {
        return runtime_error(in, node, "assignment to undeclared variable '%s'",
                             node->text);
    }
    *target = value;
    return 1;
}

/* All items are evaluated first, so a failing print writes nothing. */
static int execute_print(Interpreter *in, const Node *node)
{
    double *values = malloc(node->count * sizeof *values);
    if (values == NULL) {
        return out_of_memory(in, node);
    }
    for (size_t i = 0; i < node->count; i++) {
        if (node->items[i]->type != NODE_STRING
            && !evaluate(in, node->items[i], &values[i])) {
            free(values);
            return 0;
        }
    }
    for (size_t i = 0; i < node->count; i++) {
        if (i > 0) {
            putchar(' ');
        }
        if (node->items[i]->type == NODE_STRING) {
            fputs(node->items[i]->text, stdout);
        } else {
            /* 15 significant digits; adding 0.0 turns -0 into 0. */
            printf("%.15g", values[i] + 0.0);
        }
    }
    putchar('\n');
    free(values);
    return 1;
}

static int execute_block(Interpreter *in, const Node *block)
{
    Scope *scope = scope_push(in->scope);
    if (scope == NULL) {
        return out_of_memory(in, block);
    }
    in->scope = scope;

    int ok = 1;
    for (size_t i = 0; ok && i < block->count; i++) {
        ok = execute(in, block->items[i]);
    }

    /* The scope is removed on success and on error. */
    in->scope = scope_pop(in->scope);
    return ok;
}

static int execute_while(Interpreter *in, const Node *node)
{
    for (;;) {
        double condition;
        if (!charge_step(in, node) || !evaluate(in, node->left, &condition)) {
            return 0;
        }
        if (condition == 0) {
            return 1;
        }
        if (!execute_block(in, node->right)) {
            return 0;
        }
    }
}

static int execute(Interpreter *in, const Node *node)
{
    double condition;

    if (!charge_step(in, node)) {
        return 0;
    }
    switch (node->type) {
    case NODE_LET:    return execute_let(in, node);
    case NODE_ASSIGN: return execute_assign(in, node);
    case NODE_PRINT:  return execute_print(in, node);
    case NODE_BLOCK:  return execute_block(in, node);
    case NODE_WHILE:  return execute_while(in, node);
    case NODE_IF:
        if (!evaluate(in, node->left, &condition)) {
            return 0;
        }
        if (condition != 0) {
            return execute_block(in, node->right);
        }
        return node->third == NULL || execute_block(in, node->third);
    default:
        return runtime_error(in, node, "not a statement", "");
    }
}

int interpreter_run(const Node *program, unsigned long long max_steps,
                    unsigned long long *steps_used)
{
    Interpreter in = { scope_push(NULL), 0, max_steps, 0 };
    if (in.scope == NULL) {
        out_of_memory(&in, program);
        return in.status;
    }

    for (size_t i = 0; i < program->count; i++) {
        if (!execute(&in, program->items[i])) {
            break;
        }
    }

    scope_pop(in.scope);
    if (steps_used != NULL) {
        *steps_used = in.steps;
    }
    return in.status;
}
