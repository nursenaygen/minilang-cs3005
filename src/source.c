#include "source.h"
#include "error.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int source_load(const char *path, Source *source)
{
    source->text = NULL;
    source->length = 0;

    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        error_report(ERR_FILE, 0, 0, "cannot open file (%s)", strerror(errno));
        return ERR_FILE;
    }

    /* One byte above the limit detects oversized files, one is for '\0'. */
    char *buffer = malloc(MAX_SOURCE_BYTES + 2);
    if (buffer == NULL) {
        fclose(file);
        error_report(ERR_RESOURCE, 0, 0, "out of memory");
        return ERR_RESOURCE;
    }

    size_t length = fread(buffer, 1, MAX_SOURCE_BYTES + 1, file);
    int failed = ferror(file);
    fclose(file);

    if (failed) {
        free(buffer);
        error_report(ERR_FILE, 0, 0, "cannot read file");
        return ERR_FILE;
    }
    if (length > MAX_SOURCE_BYTES) {
        free(buffer);
        error_report(ERR_RESOURCE, 0, 0, "source file is larger than %u bytes",
                     MAX_SOURCE_BYTES);
        return ERR_RESOURCE;
    }

    buffer[length] = '\0';
    source->text = buffer;
    source->length = length;
    return 0;
}

void source_free(Source *source)
{
    free(source->text);
    source->text = NULL;
    source->length = 0;
}
