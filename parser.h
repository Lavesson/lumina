#ifndef LUMINA_PARSER_H
#define LUMINA_PARSER_H
#include "lexer.h"

typedef struct AST AST;

typedef struct {
    AST** nodes;
    int count;
    int capacity;
} ASTArray;

struct AST {
    enum {
        AST_TOPLEVEL_STMT_LIST,
        AST_FN_DEFINITION,
    } type;

    union {
        struct { char* name; AST* body; } AST_FN_DEFINITION;
        struct { ASTArray statements; } AST_TOPLEVEL_STMT_LIST;
    } data;
};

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

void p_initializeState(ParserState* state);
void p_parse(const char* sourceFile, ParserState* ps);

#endif //LUMINA_PARSER_H
