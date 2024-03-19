#ifndef LUMINA_PARSER_H
#define LUMINA_PARSER_H

#include <stdbool.h>
#include "lexer.h"
#include "io.h"
#include "ast.h"

enum ParseResult {
    UNDEFINED,
    OK,
    ERROR
};

typedef struct {
    enum ParseResult result;
    AST* ast;
    LexerState ls;
} ParserState;

void p_initParser(ParserState* state);
void p_clearParserState(ParserState* state);
void p_parse(char* src, ParserState* ps);

#endif //LUMINA_PARSER_H
