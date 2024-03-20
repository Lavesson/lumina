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

typedef enum {
    PARSER_MODE_DEFAULT,
    PARSER_MODE_DUMP_TOKENS,
    PARSER_MODE_DUMP_AST,
} ParserMode;

typedef struct {
    enum ParseResult result;
    AST* ast;
    LexerState ls;
} ParserState;

void p_initParser(ParserState* state);
void p_clearParserState(ParserState* state);
void p_parse(const char* src, ParserState* ps, ParserMode mode);

#endif //LUMINA_PARSER_H
