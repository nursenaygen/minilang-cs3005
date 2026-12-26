#ifndef LEXER_H
#define LEXER_H

#include "source.h"
#include "token.h"

/*
 * Converts the whole source into tokens, ending with TOK_EOF.
 * Returns 0 on success, otherwise an ErrorCategory (already reported);
 * on failure the list is left empty.
 */
int lexer_scan(const Source *source, TokenList *tokens);

#endif
