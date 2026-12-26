#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <stddef.h>

typedef struct {
    char *name;     /* owned by the scope */
    double value;
} Variable;

/* Scopes form a linked chain from the innermost to the global scope. */
typedef struct Scope {
    Variable *items;
    size_t count;
    size_t capacity;
    struct Scope *parent;
} Scope;

typedef enum {
    DECLARE_OK,
    DECLARE_DUPLICATE,
    DECLARE_NO_MEMORY
} DeclareResult;

/* Returns the new innermost scope, or NULL if memory runs out. */
Scope *scope_push(Scope *parent);

/* Releases the innermost scope and returns its parent. */
Scope *scope_pop(Scope *scope);

/* Declares a variable in this scope only. */
DeclareResult scope_declare(Scope *scope, const char *name, double value);

/*
 * Searches from this scope outwards. Returns NULL if not found. The
 * pointer is valid until the next declaration or pop.
 */
double *scope_lookup(Scope *scope, const char *name);

#endif
