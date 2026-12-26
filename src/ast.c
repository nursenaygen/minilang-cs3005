#include "ast.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Node *ast_new(NodeType type, int line, int column, const char *text)
{
    Node *node = calloc(1, sizeof *node);
    if (node == NULL) {
        return NULL;
    }
    node->type = type;
    node->line = line;
    node->column = column;
    node->height = 1;

    if (text != NULL) {
        size_t size = strlen(text) + 1;
        node->text = malloc(size);
        if (node->text == NULL) {
            free(node);
            return NULL;
        }
        memcpy(node->text, text, size);
    }
    return node;
}

int ast_add_item(Node *node, Node *item)
{
    if (node->count == node->capacity) {
        size_t capacity = node->capacity == 0 ? 8 : node->capacity * 2;
        Node **items = realloc(node->items, capacity * sizeof *items);
        if (items == NULL) {
            return 0;
        }
        node->items = items;
        node->capacity = capacity;
    }
    node->items[node->count++] = item;
    return 1;
}

static const char *operator_text(TokenType op)
{
    switch (op) {
    case TOK_PLUS:          return "+";
    case TOK_MINUS:         return "-";
    case TOK_STAR:          return "*";
    case TOK_SLASH:         return "/";
    case TOK_LESS:          return "<";
    case TOK_LESS_EQUAL:    return "<=";
    case TOK_GREATER:       return ">";
    case TOK_GREATER_EQUAL: return ">=";
    case TOK_EQUAL:         return "==";
    case TOK_NOT_EQUAL:     return "!=";
    case TOK_AND:           return "&&";
    case TOK_OR:            return "||";
    case TOK_NOT:           return "!";
    default:                return "?";
    }
}

static void print_string(const char *text)
{
    putchar('"');
    for (; *text != '\0'; text++) {
        switch (*text) {
        case '\n': fputs("\\n", stdout); break;
        case '\t': fputs("\\t", stdout); break;
        case '"':  fputs("\\\"", stdout); break;
        case '\\': fputs("\\\\", stdout); break;
        default:   putchar(*text); break;
        }
    }
    putchar('"');
}

static void print_child(const char *label, const Node *child, int indent)
{
    printf("%*s%s:\n", indent, "", label);
    ast_print(child, indent + 2);
}

void ast_print(const Node *node, int indent)
{
    printf("%*s", indent, "");

    switch (node->type) {
    case NODE_PROGRAM:  puts("Program"); break;
    case NODE_BLOCK:    puts("Block"); break;
    case NODE_PRINT:    puts("Print"); break;
    case NODE_LET:      printf("Let %s\n", node->text); break;
    case NODE_ASSIGN:   printf("Assign %s\n", node->text); break;
    case NODE_NUMBER:   printf("Number %.15g\n", node->number); break;
    case NODE_VARIABLE: printf("Variable %s\n", node->text); break;
    case NODE_UNARY:    printf("Unary %s\n", operator_text(node->op)); break;
    case NODE_BINARY:   printf("Binary %s\n", operator_text(node->op)); break;
    case NODE_STRING:
        fputs("String ", stdout);
        print_string(node->text);
        putchar('\n');
        break;
    case NODE_IF:
        puts("If");
        print_child("Condition", node->left, indent + 2);
        print_child("Then", node->right, indent + 2);
        if (node->third != NULL) {
            print_child("Else", node->third, indent + 2);
        }
        return;
    case NODE_WHILE:
        puts("While");
        print_child("Condition", node->left, indent + 2);
        print_child("Body", node->right, indent + 2);
        return;
    }

    if (node->left != NULL) {
        ast_print(node->left, indent + 2);
    }
    if (node->right != NULL) {
        ast_print(node->right, indent + 2);
    }
    for (size_t i = 0; i < node->count; i++) {
        ast_print(node->items[i], indent + 2);
    }
}

size_t ast_count(const Node *node)
{
    if (node == NULL) {
        return 0;
    }
    size_t total = 1 + ast_count(node->left) + ast_count(node->right)
                 + ast_count(node->third);
    for (size_t i = 0; i < node->count; i++) {
        total += ast_count(node->items[i]);
    }
    return total;
}

void ast_free(Node *node)
{
    if (node == NULL) {
        return;
    }
    ast_free(node->left);
    ast_free(node->right);
    ast_free(node->third);
    for (size_t i = 0; i < node->count; i++) {
        ast_free(node->items[i]);
    }
    free(node->items);
    free(node->text);
    free(node);
}
