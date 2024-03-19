#ifndef LUMINA_DEBUG_H
#define LUMINA_DEBUG_H

#include "lexer.h"
#include "parser.h"

/**
 * Dump the current token in the lexer to stdout
 * @param ls The lexer state
 */
void debug_printToken(LexerState* ls);

/**
 * Dump an AST to stdout
 * @param ast
 */
void debug_printAst(AST* ast);

#endif //LUMINA_DEBUG_H
