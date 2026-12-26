#include "ast.h"
#include "error.h"
#include "interpreter.h"
#include "lexer.h"
#include "parser.h"
#include "source.h"
#include "token.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { MODE_RUN, MODE_TOKENS, MODE_AST, MODE_CHECK } Mode;

static void print_usage(FILE *out)
{
    fprintf(out,
            "Usage:\n"
            "  minilang program.ml                  Parse and execute\n"
            "  minilang --tokens program.ml         Display the tokens\n"
            "  minilang --ast program.ml            Display the syntax tree\n"
            "  minilang --check program.ml          Check the syntax only\n"
            "  minilang --max-steps N program.ml    Execute with a step limit\n"
            "  minilang --help                      Display this help\n"
            "The default step limit is %llu.\n",
            DEFAULT_MAX_STEPS);
}

/* Accepts a positive decimal integer only. */
static int parse_limit(const char *text, unsigned long long *limit)
{
    if (*text == '\0' || strspn(text, "0123456789") != strlen(text)) {
        return 0;
    }
    errno = 0;
    *limit = strtoull(text, NULL, 10);
    return errno == 0 && *limit > 0;
}

static int process(const char *path, Mode mode, unsigned long long max_steps)
{
    Source source = {0};
    TokenList tokens = {0};
    Node *program = NULL;

    error_set_source(path, NULL, 0);
    int status = source_load(path, &source);
    if (status == 0) {
        error_set_source(path, source.text, source.length);
        status = lexer_scan(&source, &tokens);
    }
    if (status == 0 && mode == MODE_TOKENS) {
        token_list_print(&tokens);
    }
    if (status == 0 && mode != MODE_TOKENS) {
        status = parser_parse(&tokens, &program);
    }
    if (status == 0 && mode == MODE_AST) {
        ast_print(program, 0);
    }
    if (status == 0 && mode == MODE_CHECK) {
        printf("%s: syntax OK\n", path);
    }
    if (status == 0 && mode == MODE_RUN) {
        status = interpreter_run(program, max_steps, NULL);
    }

    ast_free(program);
    token_list_free(&tokens);
    source_free(&source);
    return status;
}

int main(int argc, char **argv)
{
    unsigned long long max_steps = DEFAULT_MAX_STEPS;

    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        print_usage(stdout);
        return 0;
    }
    if (argc == 2 && strncmp(argv[1], "--", 2) != 0) {
        return process(argv[1], MODE_RUN, max_steps);
    }
    if (argc == 3) {
        if (strcmp(argv[1], "--tokens") == 0) {
            return process(argv[2], MODE_TOKENS, max_steps);
        }
        if (strcmp(argv[1], "--ast") == 0) {
            return process(argv[2], MODE_AST, max_steps);
        }
        if (strcmp(argv[1], "--check") == 0) {
            return process(argv[2], MODE_CHECK, max_steps);
        }
    }
    if (argc == 4 && strcmp(argv[1], "--max-steps") == 0
        && parse_limit(argv[2], &max_steps)) {
        return process(argv[3], MODE_RUN, max_steps);
    }
    print_usage(stderr);
    return ERR_USAGE;
}
