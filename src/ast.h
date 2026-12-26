#ifndef AST_H
#define AST_H

#include "token.h"

#include <stddef.h>

typedef enum {
    NODE_PROGRAM, NODE_BLOCK, NODE_LET, NODE_ASSIGN,
    NODE_PRINT, NODE_IF, NODE_WHILE,
    NODE_NUMBER, NODE_STRING, NODE_VARIABLE,
    NODE_UNARY, NODE_BINARY
} NodeType;

/*
 * A node owns its text, its children and its items array.
 *   LET, ASSIGN : text = name, left = value
 *   IF          : left = condition, right = then block, third = else block
 *   WHILE       : left = condition, right = body
 *   UNARY       : op, left
 *   BINARY      : op, left, right
 *   PROGRAM, BLOCK, PRINT : items[0 .. count-1]
 */
typedef struct Node {
    NodeType type;
    int line;
    int column;
    int height;       /* height of an expression tree, 1 for a leaf */
    TokenType op;
    double number;
    char *text;
    struct Node *left;
    struct Node *right;
    struct Node *third;
    struct Node **items;
    size_t count;
    size_t capacity;
} Node;

/* text is copied (may be NULL). Returns NULL if memory runs out. */
Node *ast_new(NodeType type, int line, int column, const char *text);

/* Takes ownership of item only on success. Returns 0 if memory runs out. */
int ast_add_item(Node *node, Node *item);

void ast_print(const Node *node, int indent);
size_t ast_count(const Node *node);
void ast_free(Node *node);

#endif
