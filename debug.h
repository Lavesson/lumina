#ifndef LUMINA_DEBUG_H
#define LUMINA_DEBUG_H

#include "lexer.h"
#include "parser.h"

void debug_printToken(LexerState* ls);
void debug_printAst(AST* ast);

#endif //LUMINA_DEBUG_H
