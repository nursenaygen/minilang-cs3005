#ifndef PARSER_H
#define PARSER_H

#include "ast.h"
#include "token.h"

/* Maximum nesting of blocks, parentheses and unary operators together. */
#define MAX_NESTING_DEPTH 256
/* Maximum height of one expression tree, e.g. a long 1+1+1+... chain. */
#define MAX_EXPRESSION_HEIGHT 1000

/*
 * Parses a token list that ends with TOK_EOF. On success returns 0 and
 * stores the tree in *program (release it with ast_free). On failure
 * returns an ErrorCategory (already reported) and *program is NULL.
 */
int parser_parse(const TokenList *tokens, Node **program);

#endif
