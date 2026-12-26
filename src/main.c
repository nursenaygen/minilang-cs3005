#include "error.h"
#include "lexer.h"
#include "source.h"
#include "token.h"

#include <stdio.h>
#include <string.h>

/* Temporary driver for step 2; parsing and execution come next. */
static void print_usage(FILE *out)
{
    fprintf(out,
            "Usage:\n"
            "  minilang --tokens program.ml   Display the tokens\n"
            "  minilang --help                Display this help\n");
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        print_usage(stdout);
        return 0;
    }
    if (argc != 3 || strcmp(argv[1], "--tokens") != 0) {
        print_usage(stderr);
        return ERR_USAGE;
    }

    const char *path = argv[2];
    error_set_source(path, NULL, 0);

    Source source;
    int status = source_load(path, &source);
    if (status != 0) {
        return status;
    }
    error_set_source(path, source.text, source.length);

    TokenList tokens = {0};
    status = lexer_scan(&source, &tokens);
    if (status == 0) {
        token_list_print(&tokens);
    }

    token_list_free(&tokens);
    source_free(&source);
    return status;
}
