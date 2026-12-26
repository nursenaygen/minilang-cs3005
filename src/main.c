#include "ast.h"
#include "error.h"
#include "lexer.h"
#include "parser.h"
#include "source.h"
#include "token.h"

#include <stdio.h>
#include <string.h>

/* Temporary driver for step 3; execution comes next. */
typedef enum { MODE_TOKENS, MODE_AST, MODE_CHECK } Mode;

static void print_usage(FILE *out)
{
    fprintf(out,
            "Usage:\n"
            "  minilang --tokens program.ml   Display the tokens\n"
            "  minilang --ast program.ml      Display the syntax tree\n"
            "  minilang --check program.ml    Check the syntax\n"
            "  minilang --help                Display this help\n");
}

static int process(const char *path, Mode mode)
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

    ast_free(program);
    token_list_free(&tokens);
    source_free(&source);
    return status;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        print_usage(stdout);
        return 0;
    }
    if (argc == 3) {
        if (strcmp(argv[1], "--tokens") == 0) {
            return process(argv[2], MODE_TOKENS);
        }
        if (strcmp(argv[1], "--ast") == 0) {
            return process(argv[2], MODE_AST);
        }
        if (strcmp(argv[1], "--check") == 0) {
            return process(argv[2], MODE_CHECK);
        }
    }
    print_usage(stderr);
    return ERR_USAGE;
}
