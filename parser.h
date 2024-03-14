#ifndef LUMINA_PARSER_H
#define LUMINA_PARSER_H
#include "lexer.h"

enum ParseResult {
    OK
};

typedef struct {

} ParserState;

enum ParseResult parse(ParserState* state, Token nextToken);

#endif //LUMINA_PARSER_H
