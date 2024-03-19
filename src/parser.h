#ifndef LUMINA_PARSER_H
#define LUMINA_PARSER_H

#include <stdbool.h>
#include "lexer.h"
#include "io.h"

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
        AST_BODY,
        AST_VAR_DECL,
        AST_LIT_FLOAT,
        AST_LIT_INTEGER,
        AST_LIT_STR,
        AST_LIT_BOOL,
        AST_BINARY_EXPR,
        AST_UNARY_EXPR,
    } type;

    union {
        struct { char* name; AST* body; } AST_FN_DEFINITION;
        struct { ASTArray* statements; } AST_TOPLEVEL_STMT_LIST;
        struct { ASTArray* decls; } AST_BODY;
        struct { char* name; AST* initial; } AST_VAR_DECL;
        struct { int value; } AST_LIT_INTEGER;
        struct { float value; } AST_LIT_FLOAT;
        struct { char* value; } AST_LIT_STR;
        struct { bool value; } AST_LIT_BOOL;
        struct { enum TokenType op; AST* lh; AST* rh; } AST_BINARY_EXPR;
        struct { enum TokenType op; AST* expr; } AST_UNARY_EXPR;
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
void p_parse(char* src, ParserState* ps);

#endif //LUMINA_PARSER_H
