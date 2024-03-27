#ifndef LUMINA_DEBUG_H
#define LUMINA_DEBUG_H

#include "lexer.h"
#include "parser.h"
#include "bytecode.h"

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

/**
 * Disassemble a chunk of bytecode and dump the result
 * @param bc bytecode to disassemble
 */
void debug_dasm(Bytecode* bc);

#endif //LUMINA_DEBUG_H
