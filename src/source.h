#ifndef SOURCE_H
#define SOURCE_H

#include <stddef.h>

/* Largest accepted source file: 1 MiB. */
#define MAX_SOURCE_BYTES (1024u * 1024u)

typedef struct {
    char *text;     /* owned; always ends with an extra '\0' */
    size_t length;  /* number of bytes read from the file */
} Source;

/* Returns 0 on success, otherwise an ErrorCategory (already reported). */
int source_load(const char *path, Source *source);

void source_free(Source *source);

#endif
