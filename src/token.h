#ifndef TOKEN_H
#define TOKEN_H

#include <stddef.h>

typedef enum {
    TOK_LET, TOK_IF, TOK_ELSE, TOK_WHILE, TOK_PRINT,
    TOK_IDENTIFIER, TOK_NUMBER, TOK_STRING,
    TOK_PLUS, TOK_MINUS, TOK_STAR, TOK_SLASH,
    TOK_LESS, TOK_LESS_EQUAL, TOK_GREATER, TOK_GREATER_EQUAL,
    TOK_EQUAL, TOK_NOT_EQUAL,
    TOK_AND, TOK_OR, TOK_NOT, TOK_ASSIGN,
    TOK_LPAREN, TOK_RPAREN, TOK_LBRACE, TOK_RBRACE,
    TOK_COMMA, TOK_SEMICOLON,
    TOK_EOF
} TokenType;

typedef struct {
    TokenType type;
    int line;       /* 1-based */
    int column;     /* 1-based, counted in bytes */
    char *text;     /* owned lexeme; decoded contents for strings */
    double number;  /* value of TOK_NUMBER */
} Token;

typedef struct {
    Token *items;
    size_t count;
    size_t capacity;
} TokenList;

const char *token_type_name(TokenType type);

/* Takes ownership of token.text. Returns 0 if memory runs out. */
int token_list_add(TokenList *list, Token token);

void token_list_print(const TokenList *list);
void token_list_free(TokenList *list);

#endif
