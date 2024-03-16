#ifndef LUMINA_PARSER_H
#define LUMINA_PARSER_H
#include "lexer.h"

typedef struct {
    enum {
        AST_FN_DEFINITION,
    } type;

    union {
        struct {
            char* name;
        } AST_FN_DEFINITION;
    };
} AST;

enum ParseResult {
    UNDEFINED,
    OK,
    ERROR
};

typedef struct {
    enum ParseResult result;
    AST* ast;
    AST* curr;
    LexerState ls;
} ParserState;

void p_initializeState(ParserState* state);
void p_parse(const char* sourceFile, ParserState* ps);

#endif //LUMINA_PARSER_H
