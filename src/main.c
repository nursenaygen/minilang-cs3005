#include "error.h"
#include "source.h"

#include <stdio.h>

/* Temporary driver for step 1; replaced when the lexer is added. */
int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: minilang program.ml\n");
        return ERR_USAGE;
    }

    error_set_source(argv[1], NULL, 0);

    Source source;
    int status = source_load(argv[1], &source);
    if (status != 0) {
        return status;
    }

    printf("Read %zu bytes from %s\n", source.length, argv[1]);
    source_free(&source);
    return 0;
}
