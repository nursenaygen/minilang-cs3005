#include "lexer.h"
#include "error.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *text;
    size_t length;
    size_t position;
    int line;
    int column;
    TokenList *tokens;
} Lexer;

/* ASCII-only tests; ctype.h would depend on the locale. */
static int is_digit(char c)
{
    return c >= '0' && c <= '9';
}

static int is_name_start(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static int is_name_part(char c)
{
    return is_name_start(c) || is_digit(c);
}

/* Returns '\0' past the end of the source. */
static char peek(const Lexer *lexer, size_t offset)
{
    size_t index = lexer->position + offset;
    return index < lexer->length ? lexer->text[index] : '\0';
}

static void advance(Lexer *lexer)
{
    if (lexer->text[lexer->position] == '\n') {
        lexer->line++;
        lexer->column = 1;
    } else {
        lexer->column++;
    }
    lexer->position++;
}

static char *copy_text(const char *start, size_t length)
{
    char *copy = malloc(length + 1);
    if (copy != NULL) {
        memcpy(copy, start, length);
        copy[length] = '\0';
    }
    return copy;
}

static int out_of_memory(void)
{
    error_report(ERR_RESOURCE, 0, 0, "out of memory");
    return ERR_RESOURCE;
}

/* Takes ownership of text; a NULL text means its allocation failed. */
static int add_token(Lexer *lexer, TokenType type, int line, int column,
                     char *text, double number)
{
    Token token = { type, line, column, text, number };
    if (text == NULL || !token_list_add(lexer->tokens, token)) {
        return out_of_memory();
    }
    return 0;
}

static TokenType keyword_type(const char *name)
{
    if (strcmp(name, "let") == 0)   return TOK_LET;
    if (strcmp(name, "if") == 0)    return TOK_IF;
    if (strcmp(name, "else") == 0)  return TOK_ELSE;
    if (strcmp(name, "while") == 0) return TOK_WHILE;
    if (strcmp(name, "print") == 0) return TOK_PRINT;
    return TOK_IDENTIFIER;
}

static int scan_name(Lexer *lexer)
{
    size_t start = lexer->position;
    int line = lexer->line;
    int column = lexer->column;

    while (is_name_part(peek(lexer, 0))) {
        advance(lexer);
    }

    char *text = copy_text(lexer->text + start, lexer->position - start);
    if (text == NULL) {
        return out_of_memory();
    }
    return add_token(lexer, keyword_type(text), line, column, text, 0);
}

static int scan_number(Lexer *lexer)
{
    size_t start = lexer->position;
    int line = lexer->line;
    int column = lexer->column;

    while (is_digit(peek(lexer, 0))) {
        advance(lexer);
    }
    if (peek(lexer, 0) == '.' && is_digit(peek(lexer, 1))) {
        advance(lexer);
        while (is_digit(peek(lexer, 0))) {
            advance(lexer);
        }
    }
    /* Rejects forms such as 2value, 1. and 1.2.3 */
    if (is_name_part(peek(lexer, 0)) || peek(lexer, 0) == '.') {
        error_report(ERR_LEXICAL, line, column, "malformed number");
        return ERR_LEXICAL;
    }

    char *text = copy_text(lexer->text + start, lexer->position - start);
    if (text == NULL) {
        return out_of_memory();
    }
    double value = strtod(text, NULL);
    if (!isfinite(value)) {
        free(text);
        error_report(ERR_LEXICAL, line, column, "number is out of range");
        return ERR_LEXICAL;
    }
    return add_token(lexer, TOK_NUMBER, line, column, text, value);
}

static int scan_string(Lexer *lexer)
{
    int line = lexer->line;
    int column = lexer->column;
    advance(lexer); /* opening quote */

    /* The decoded string is never longer than the rest of its line. */
    size_t limit = 0;
    while (lexer->position + limit < lexer->length
           && peek(lexer, limit) != '\n') {
        limit++;
    }
    char *buffer = malloc(limit + 1);
    if (buffer == NULL) {
        return out_of_memory();
    }

    size_t size = 0;
    for (;;) {
        char c = peek(lexer, 0);
        if (lexer->position >= lexer->length || c == '\n' || c == '\r') {
            free(buffer);
            error_report(ERR_LEXICAL, line, column, "unterminated string");
            return ERR_LEXICAL;
        }
        if (c == '"') {
            advance(lexer);
            break;
        }
        if (c == '\0') {
            free(buffer);
            error_report(ERR_LEXICAL, lexer->line, lexer->column,
                         "NUL byte inside string");
            return ERR_LEXICAL;
        }
        if (c == '\\') {
            char next = peek(lexer, 1);
            if (next == 'n') {
                c = '\n';
            } else if (next == 't') {
                c = '\t';
            } else if (next == '"' || next == '\\') {
                c = next;
            } else {
                free(buffer);
                error_report(ERR_LEXICAL, lexer->line, lexer->column,
                             "unsupported escape sequence");
                return ERR_LEXICAL;
            }
            advance(lexer);
        }
        buffer[size++] = c;
        advance(lexer);
    }
    buffer[size] = '\0';
    return add_token(lexer, TOK_STRING, line, column, buffer, 0);
}

static int scan_symbol(Lexer *lexer)
{
    /* Two-character operators come first so that <= is not read as < =. */
    static const struct {
        const char *text;
        TokenType type;
    } symbols[] = {
        {"<=", TOK_LESS_EQUAL}, {">=", TOK_GREATER_EQUAL},
        {"==", TOK_EQUAL},      {"!=", TOK_NOT_EQUAL},
        {"&&", TOK_AND},        {"||", TOK_OR},
        {"+", TOK_PLUS},        {"-", TOK_MINUS},
        {"*", TOK_STAR},        {"/", TOK_SLASH},
        {"<", TOK_LESS},        {">", TOK_GREATER},
        {"!", TOK_NOT},         {"=", TOK_ASSIGN},
        {"(", TOK_LPAREN},      {")", TOK_RPAREN},
        {"{", TOK_LBRACE},      {"}", TOK_RBRACE},
        {",", TOK_COMMA},       {";", TOK_SEMICOLON}
    };

    int line = lexer->line;
    int column = lexer->column;

    for (size_t i = 0; i < sizeof symbols / sizeof symbols[0]; i++) {
        size_t length = strlen(symbols[i].text);
        if (peek(lexer, 0) == symbols[i].text[0]
            && (length == 1 || peek(lexer, 1) == symbols[i].text[1])) {
            for (size_t j = 0; j < length; j++) {
                advance(lexer);
            }
            return add_token(lexer, symbols[i].type, line, column,
                             copy_text(symbols[i].text, length), 0);
        }
    }

    unsigned char bad = (unsigned char)peek(lexer, 0);
    if (bad >= 32 && bad < 127) {
        error_report(ERR_LEXICAL, line, column, "invalid character '%c'", bad);
    } else {
        error_report(ERR_LEXICAL, line, column, "invalid byte 0x%02X", bad);
    }
    return ERR_LEXICAL;
}

int lexer_scan(const Source *source, TokenList *tokens)
{
    Lexer lexer = { source->text, source->length, 0, 1, 1, tokens };
    int status = 0;

    while (status == 0 && lexer.position < lexer.length) {
        char c = peek(&lexer, 0);

        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            advance(&lexer);
        } else if (c == '/' && peek(&lexer, 1) == '/') {
            while (lexer.position < lexer.length && peek(&lexer, 0) != '\n') {
                advance(&lexer);
            }
        } else if (is_name_start(c)) {
            status = scan_name(&lexer);
        } else if (is_digit(c)) {
            status = scan_number(&lexer);
        } else if (c == '"') {
            status = scan_string(&lexer);
        } else {
            status = scan_symbol(&lexer);
        }
    }

    if (status == 0) {
        status = add_token(&lexer, TOK_EOF, lexer.line, lexer.column,
                           copy_text("", 0), 0);
    }
    if (status != 0) {
        token_list_free(tokens);
    }
    return status;
}
