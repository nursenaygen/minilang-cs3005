#include "environment.h"

#include <stdlib.h>
#include <string.h>

Scope *scope_push(Scope *parent)
{
    Scope *scope = calloc(1, sizeof *scope);
    if (scope != NULL) {
        scope->parent = parent;
    }
    return scope;
}

Scope *scope_pop(Scope *scope)
{
    Scope *parent = scope->parent;
    for (size_t i = 0; i < scope->count; i++) {
        free(scope->items[i].name);
    }
    free(scope->items);
    free(scope);
    return parent;
}

static Variable *find_local(Scope *scope, const char *name)
{
    for (size_t i = 0; i < scope->count; i++) {
        if (strcmp(scope->items[i].name, name) == 0) {
            return &scope->items[i];
        }
    }
    return NULL;
}

DeclareResult scope_declare(Scope *scope, const char *name, double value)
{
    if (find_local(scope, name) != NULL) {
        return DECLARE_DUPLICATE;
    }
    if (scope->count == scope->capacity) {
        size_t capacity = scope->capacity == 0 ? 4 : scope->capacity * 2;
        Variable *items = realloc(scope->items, capacity * sizeof *items);
        if (items == NULL) {
            return DECLARE_NO_MEMORY;
        }
        scope->items = items;
        scope->capacity = capacity;
    }

    size_t size = strlen(name) + 1;
    char *copy = malloc(size);
    if (copy == NULL) {
        return DECLARE_NO_MEMORY;
    }
    memcpy(copy, name, size);

    scope->items[scope->count].name = copy;
    scope->items[scope->count].value = value;
    scope->count++;
    return DECLARE_OK;
}

double *scope_lookup(Scope *scope, const char *name)
{
    for (; scope != NULL; scope = scope->parent) {
        Variable *variable = find_local(scope, name);
        if (variable != NULL) {
            return &variable->value;
        }
    }
    return NULL;
}
