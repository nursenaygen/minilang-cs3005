#include "parser.h"
#include "error.h"

typedef struct {
    const TokenList *tokens;
    size_t position;
    int depth;
    int status;     /* 0 until the first error */
} Parser;

static Node *parse_expression(Parser *parser);
static Node *parse_statement(Parser *parser);

static const Token *current(const Parser *parser)
{
    return &parser->tokens->items[parser->position];
}

/* Returns the current token and moves on; never passes TOK_EOF. */
static const Token *take(Parser *parser)
{
    const Token *token = current(parser);
    if (token->type != TOK_EOF) {
        parser->position++;
    }
    return token;
}

static int check(const Parser *parser, TokenType type)
{
    return current(parser)->type == type;
}

static int match(Parser *parser, TokenType type)
{
    if (!check(parser, type)) {
        return 0;
    }
    take(parser);
    return 1;
}

static Node *syntax_error(Parser *parser, const char *expected)
{
    const Token *token = current(parser);
    if (token->type == TOK_EOF) {
        error_report(ERR_SYNTAX, token->line, token->column,
                     "expected %s, found end of file", expected);
    } else if (token->type == TOK_STRING) {
        error_report(ERR_SYNTAX, token->line, token->column,
                     "expected %s, found a string", expected);
    } else {
        error_report(ERR_SYNTAX, token->line, token->column,
                     "expected %s, found '%s'", expected, token->text);
    }
    parser->status = ERR_SYNTAX;
    return NULL;
}

static int expect(Parser *parser, TokenType type, const char *expected)
{
    if (match(parser, type)) {
        return 1;
    }
    syntax_error(parser, expected);
    return 0;
}

static Node *memory_error(Parser *parser)
{
    error_report(ERR_RESOURCE, 0, 0, "out of memory");
    parser->status = ERR_RESOURCE;
    return NULL;
}

static Node *new_node(Parser *parser, NodeType type, const Token *token,
                      const char *text)
{
    Node *node = ast_new(type, token->line, token->column, text);
    if (node == NULL) {
        return memory_error(parser);
    }
    return node;
}

/* Every recursive construct passes through here to bound the recursion. */
static int enter(Parser *parser)
{
    if (parser->depth >= MAX_NESTING_DEPTH) {
        const Token *token = current(parser);
        error_report(ERR_RESOURCE, token->line, token->column,
                     "nesting limit of %d exceeded", MAX_NESTING_DEPTH);
        parser->status = ERR_RESOURCE;
        return 0;
    }
    parser->depth++;
    return 1;
}

/* Builds a unary (right == NULL) or binary node; takes the children. */
static Node *new_operator(Parser *parser, const Token *op, Node *left,
                          Node *right)
{
    Node *node = new_node(parser, right ? NODE_BINARY : NODE_UNARY, op, NULL);
    if (node == NULL) {
        ast_free(left);
        ast_free(right);
        return NULL;
    }
    node->op = op->type;
    node->left = left;
    node->right = right;

    int height = left->height;
    if (right != NULL && right->height > height) {
        height = right->height;
    }
    node->height = height + 1;

    if (node->height > MAX_EXPRESSION_HEIGHT) {
        error_report(ERR_RESOURCE, op->line, op->column,
                     "expression is deeper than %d", MAX_EXPRESSION_HEIGHT);
        parser->status = ERR_RESOURCE;
        ast_free(node);
        return NULL;
    }
    return node;
}

static Node *parse_primary(Parser *parser)
{
    const Token *token = current(parser);

    if (match(parser, TOK_NUMBER)) {
        Node *node = new_node(parser, NODE_NUMBER, token, NULL);
        if (node != NULL) {
            node->number = token->number;
        }
        return node;
    }
    if (match(parser, TOK_IDENTIFIER)) {
        return new_node(parser, NODE_VARIABLE, token, token->text);
    }
    if (check(parser, TOK_LPAREN)) {
        if (!enter(parser)) {
            return NULL;
        }
        take(parser);
        Node *node = parse_expression(parser);
        if (node != NULL && !expect(parser, TOK_RPAREN, "')'")) {
            ast_free(node);
            node = NULL;
        }
        parser->depth--;
        return node;
    }
    return syntax_error(parser, "an expression");
}

static Node *parse_unary(Parser *parser)
{
    const Token *op = current(parser);
    if (op->type != TOK_NOT && op->type != TOK_MINUS && op->type != TOK_PLUS) {
        return parse_primary(parser);
    }
    if (!enter(parser)) {
        return NULL;
    }
    take(parser);
    Node *operand = parse_unary(parser);
    parser->depth--;
    return operand == NULL ? NULL : new_operator(parser, op, operand, NULL);
}

/* Larger number binds tighter; 0 means "not a binary operator". */
static int precedence(TokenType type)
{
    switch (type) {
    case TOK_OR:            return 1;
    case TOK_AND:           return 2;
    case TOK_EQUAL:
    case TOK_NOT_EQUAL:     return 3;
    case TOK_LESS:
    case TOK_LESS_EQUAL:
    case TOK_GREATER:
    case TOK_GREATER_EQUAL: return 4;
    case TOK_PLUS:
    case TOK_MINUS:         return 5;
    case TOK_STAR:
    case TOK_SLASH:         return 6;
    default:                return 0;
    }
}

/*
 * One function covers the grammar levels logicalOr .. factor.
 * Asking the right side for "level + 1" makes operators left associative.
 */
static Node *parse_binary(Parser *parser, int minimum)
{
    Node *left = parse_unary(parser);

    while (left != NULL) {
        const Token *op = current(parser);
        int level = precedence(op->type);
        if (level == 0 || level < minimum) {
            break;
        }
        take(parser);
        Node *right = parse_binary(parser, level + 1);
        if (right == NULL) {
            ast_free(left);
            return NULL;
        }
        left = new_operator(parser, op, left, right);
    }
    return left;
}

static Node *parse_expression(Parser *parser)
{
    return parse_binary(parser, 1);
}

/* Adds child to parent; on any failure both are released. */
static int append(Parser *parser, Node *parent, Node *child)
{
    if (child != NULL && ast_add_item(parent, child)) {
        return 1;
    }
    if (child != NULL) {
        ast_free(child);
        memory_error(parser);
    }
    ast_free(parent);
    return 0;
}

static Node *parse_block(Parser *parser)
{
    const Token *brace = current(parser);
    if (!check(parser, TOK_LBRACE)) {
        return syntax_error(parser, "'{'");
    }
    if (!enter(parser)) {
        return NULL;
    }
    take(parser);

    Node *block = new_node(parser, NODE_BLOCK, brace, NULL);
    if (block == NULL) {
        return NULL;
    }
    while (!check(parser, TOK_RBRACE) && !check(parser, TOK_EOF)) {
        if (!append(parser, block, parse_statement(parser))) {
            return NULL;
        }
    }
    if (!expect(parser, TOK_RBRACE, "'}'")) {
        ast_free(block);
        return NULL;
    }
    parser->depth--;
    return block;
}

/* Handles both "let name = value;" and "name = value;". */
static Node *parse_store(Parser *parser, NodeType type)
{
    const Token *start = current(parser);
    if (type == NODE_LET) {
        take(parser);
    }
    const Token *name = current(parser);
    if (!expect(parser, TOK_IDENTIFIER, "a variable name")
        || !expect(parser, TOK_ASSIGN, "'='")) {
        return NULL;
    }
    Node *node = new_node(parser, type, start, name->text);
    if (node == NULL) {
        return NULL;
    }
    node->left = parse_expression(parser);
    if (node->left == NULL || !expect(parser, TOK_SEMICOLON, "';'")) {
        ast_free(node);
        return NULL;
    }
    return node;
}

static Node *parse_print(Parser *parser)
{
    const Token *keyword = take(parser);
    if (!expect(parser, TOK_LPAREN, "'('")) {
        return NULL;
    }
    Node *node = new_node(parser, NODE_PRINT, keyword, NULL);
    if (node == NULL) {
        return NULL;
    }
    do {
        const Token *token = current(parser);
        Node *item = match(parser, TOK_STRING)
                   ? new_node(parser, NODE_STRING, token, token->text)
                   : parse_expression(parser);
        if (!append(parser, node, item)) {
            return NULL;
        }
    } while (match(parser, TOK_COMMA));

    if (!expect(parser, TOK_RPAREN, "',' or ')'")
        || !expect(parser, TOK_SEMICOLON, "';'")) {
        ast_free(node);
        return NULL;
    }
    return node;
}

/* Handles "if (c) {..} [else {..}]" and "while (c) {..}". */
static Node *parse_conditional(Parser *parser, NodeType type)
{
    const Token *keyword = take(parser);
    if (!expect(parser, TOK_LPAREN, "'('")) {
        return NULL;
    }
    Node *node = new_node(parser, type, keyword, NULL);
    if (node == NULL) {
        return NULL;
    }
    node->left = parse_expression(parser);
    if (node->left == NULL || !expect(parser, TOK_RPAREN, "')'")) {
        ast_free(node);
        return NULL;
    }
    node->right = parse_block(parser);
    if (node->right == NULL) {
        ast_free(node);
        return NULL;
    }
    if (type == NODE_IF && match(parser, TOK_ELSE)) {
        node->third = parse_block(parser);
        if (node->third == NULL) {
            ast_free(node);
            return NULL;
        }
    }
    return node;
}

static Node *parse_statement(Parser *parser)
{
    switch (current(parser)->type) {
    case TOK_LET:        return parse_store(parser, NODE_LET);
    case TOK_IDENTIFIER: return parse_store(parser, NODE_ASSIGN);
    case TOK_PRINT:      return parse_print(parser);
    case TOK_IF:         return parse_conditional(parser, NODE_IF);
    case TOK_WHILE:      return parse_conditional(parser, NODE_WHILE);
    case TOK_LBRACE:     return parse_block(parser);
    default:             return syntax_error(parser, "a statement");
    }
}

int parser_parse(const TokenList *tokens, Node **program)
{
    Parser parser = { tokens, 0, 0, 0 };
    *program = NULL;

    Node *root = new_node(&parser, NODE_PROGRAM, current(&parser), NULL);
    if (root == NULL) {
        return parser.status;
    }
    while (!check(&parser, TOK_EOF)) {
        if (!append(&parser, root, parse_statement(&parser))) {
            return parser.status;
        }
    }
    *program = root;
    return 0;
}
