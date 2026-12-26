/* Times lexing, parsing and execution of one program; prints one CSV row. */
#if !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif

#include "../src/ast.h"
#include "../src/interpreter.h"
#include "../src/lexer.h"
#include "../src/parser.h"
#include "../src/source.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC_RAW, &t);
    return (double)t.tv_sec * 1e3 + (double)t.tv_nsec / 1e6;
}

static void require(int ok)
{
    if (!ok) {
        fputs("benchmark failed\n", stderr);
        exit(1);
    }
}

int main(int argc, char **argv)
{
    Source source = {0};
    require(argc == 2 && source_load(argv[1], &source) == 0);

    TokenList first = {0};
    require(lexer_scan(&source, &first) == 0);
    size_t token_count = first.count;
    size_t batch = 500000 / token_count + 1;

    /* Lexing: results are released after the clock stops. */
    TokenList *lists = calloc(batch, sizeof *lists);
    require(lists != NULL);
    double start = now_ms();
    for (size_t i = 0; i < batch; i++) {
        require(lexer_scan(&source, &lists[i]) == 0);
    }
    double lex_ms = (now_ms() - start) / (double)batch;
    for (size_t i = 0; i < batch; i++) {
        token_list_free(&lists[i]);
    }
    free(lists);

    /* Parsing */
    Node **trees = calloc(batch, sizeof *trees);
    require(trees != NULL);
    start = now_ms();
    for (size_t i = 0; i < batch; i++) {
        require(parser_parse(&first, &trees[i]) == 0);
    }
    double parse_ms = (now_ms() - start) / (double)batch;
    Node *program = trees[0];
    for (size_t i = 1; i < batch; i++) {
        ast_free(trees[i]);
    }
    free(trees);
    size_t node_count = ast_count(program);

    /* Execution: skip a trailing print so that no output is timed. */
    size_t all = program->count;
    if (all > 0 && program->items[all - 1]->type == NODE_PRINT) {
        program->count = all - 1;
    }
    unsigned long long steps = 0;
    require(interpreter_run(program, DEFAULT_MAX_STEPS, &steps) == 0);
    size_t runs = (size_t)(1000000 / (steps + 1)) + 1;
    start = now_ms();
    for (size_t i = 0; i < runs; i++) {
        require(interpreter_run(program, DEFAULT_MAX_STEPS, NULL) == 0);
    }
    double exec_ms = (now_ms() - start) / (double)runs;
    program->count = all;

    printf("%zu,%zu,%llu,%.6f,%.6f,%.6f\n", token_count, node_count, steps,
           lex_ms, parse_ms, exec_ms);

    ast_free(program);
    token_list_free(&first);
    source_free(&source);
    return 0;
}
