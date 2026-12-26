#include "token.h"

#include <stdio.h>
#include <stdlib.h>

const char *token_type_name(TokenType type)
{
    static const char *names[] = {
        "LET", "IF", "ELSE", "WHILE", "PRINT",
        "IDENTIFIER", "NUMBER", "STRING",
        "PLUS", "MINUS", "STAR", "SLASH",
        "LESS", "LESS_EQUAL", "GREATER", "GREATER_EQUAL",
        "EQUAL", "NOT_EQUAL",
        "AND", "OR", "NOT", "ASSIGN",
        "LPAREN", "RPAREN", "LBRACE", "RBRACE",
        "COMMA", "SEMICOLON",
        "EOF"
    };
    return names[type];
}

int token_list_add(TokenList *list, Token token)
{
    if (list->count == list->capacity) {
        size_t capacity = list->capacity == 0 ? 64 : list->capacity * 2;
        Token *items = realloc(list->items, capacity * sizeof *items);
        if (items == NULL) {
            free(token.text);
            return 0;
        }
        list->items = items;
        list->capacity = capacity;
    }
    list->items[list->count++] = token;
    return 1;
}

/* Writes special characters as escapes so each token stays on one line. */
static void print_value(const char *text)
{
    for (; *text != '\0'; text++) {
        switch (*text) {
        case '\n': fputs("\\n", stdout); break;
        case '\t': fputs("\\t", stdout); break;
        case '"':  fputs("\\\"", stdout); break;
        case '\\': fputs("\\\\", stdout); break;
        default:   putchar(*text); break;
        }
    }
}

void token_list_print(const TokenList *list)
{
    printf("Line Column Type Value\n");
    for (size_t i = 0; i < list->count; i++) {
        const Token *token = &list->items[i];
        printf("%d %d %s", token->line, token->column,
               token_type_name(token->type));
        if (token->type != TOK_EOF) {
            putchar(' ');
            print_value(token->text);
        }
        putchar('\n');
    }
}

void token_list_free(TokenList *list)
{
    for (size_t i = 0; i < list->count; i++) {
        free(list->items[i].text);
    }
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}
