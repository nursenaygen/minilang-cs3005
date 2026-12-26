#ifndef ERROR_H
#define ERROR_H

#include <stddef.h>

/* The value of each category is also the process exit status. */
typedef enum {
    ERR_USAGE = 1,
    ERR_FILE = 2,
    ERR_LEXICAL = 3,
    ERR_SYNTAX = 4,
    ERR_RUNTIME = 5,
    ERR_RESOURCE = 6
} ErrorCategory;

/* Tells the reporter which file is being processed (text is borrowed). */
void error_set_source(const char *filename, const char *text, size_t length);

/* Prints one diagnostic to stderr. Use line 0 when there is no position. */
void error_report(ErrorCategory category, int line, int column,
                  const char *format, ...);

#endif
