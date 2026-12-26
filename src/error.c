#include "error.h"

#include <stdarg.h>
#include <stdio.h>

static const char *source_name = "minilang";
static const char *source_text = NULL;
static size_t source_length = 0;

void error_set_source(const char *filename, const char *text, size_t length)
{
    source_name = filename;
    source_text = text;
    source_length = length;
}

static const char *category_name(ErrorCategory category)
{
    switch (category) {
    case ERR_USAGE:    return "Usage error";
    case ERR_FILE:     return "File error";
    case ERR_LEXICAL:  return "Lexical error";
    case ERR_SYNTAX:   return "Syntax error";
    case ERR_RUNTIME:  return "Runtime error";
    case ERR_RESOURCE: return "Resource-limit error";
    }
    return "Error";
}

/* Shows the offending source line with a caret under the column. */
static void print_context(int line, int column)
{
    size_t start = 0;
    int current = 1;

    while (current < line && start < source_length) {
        if (source_text[start++] == '\n') {
            current++;
        }
    }
    if (current != line) {
        return;
    }

    size_t end = start;
    while (end < source_length && source_text[end] != '\n'
           && source_text[end] != '\r' && source_text[end] != '\0') {
        end++;
    }

    if (end == start) {
        return; /* nothing to show on an empty line */
    }

    fprintf(stderr, "    %.*s\n    ", (int)(end - start), source_text + start);
    for (int i = 1; i < column; i++) {
        size_t position = start + (size_t)(i - 1);
        fputc(position < end && source_text[position] == '\t' ? '\t' : ' ',
              stderr);
    }
    fputs("^\n", stderr);
}

void error_report(ErrorCategory category, int line, int column,
                  const char *format, ...)
{
    va_list args;

    /* Keep program output before the diagnostic when both are captured. */
    fflush(stdout);

    if (line > 0) {
        fprintf(stderr, "%s:%d:%d: %s: ", source_name, line, column,
                category_name(category));
    } else {
        fprintf(stderr, "%s: %s: ", source_name, category_name(category));
    }

    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fputs(".\n", stderr);

    if (line > 0 && source_text != NULL) {
        print_context(line, column);
    }
}
