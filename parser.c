#include <malloc.h>
#include <stdlib.h>
#include "parser.h"
#include "debug.h"

static void funcDefinition(ParserState* ps);
static void paramList(ParserState* ps);
static void reportError(const char* msg);
static void block(ParserState* ps);

static void expectNext(ParserState* ps, enum TokenType expected) {
    Token t = lex_nextToken(&ps->ls);
    if (t.type != expected) {
        reportError("Syntax error: Unexpected symbol");
    }
}

static void reportError(const char* msg) {
    // Yeah, this isn't what we're supposed to do, but it'll have to do right now:
    printf("%s\n", msg);
    exit(1);
}

// <top-level-stmt> = <fn>
static void topLevelStmt(ParserState* ps) {
    Token token = lex_nextToken(&ps->ls);

    switch (token.type) {
        case TOK_KW_FN:
            funcDefinition(ps);
            break;
        case TOK_END:
            break;
        default:
            reportError("Syntax error: Unknown top level statement");
            break;
    }
}

// <fn> ::= "fn" "ident" <param-list> <block>
static void funcDefinition(ParserState* ps) {
    expectNext(ps, TOK_IDENT);
    paramList(ps);
    block(ps);
}

// <param-list> ::= "(" ")"
static void paramList(ParserState* ps) {
    expectNext(ps, TOK_LPAREN);
    // TODO: The rest of the param list
    expectNext(ps, TOK_RPAREN);
}

// <block> ::= "{" "}"
static void block(ParserState* ps) {
    expectNext(ps, TOK_LBRACKET);
    // TODO: The rest of the block
    expectNext(ps, TOK_RBRACKET);
}

void p_parse(const char* sourceFile, ParserState* ps) {
    lex_loadSource(&ps->ls, sourceFile);

    for (;;) {
//        Token next = lex_nextToken(&ps->ls);
//        debug_printToken(&ps->ls);
        topLevelStmt(ps);

        if (ps->ls.current.type == TOK_END) {
            break;
        }
    }
}

void p_initializeState(ParserState* state) {
    state->ast = malloc(sizeof(AST));
    state->result = UNDEFINED;
    state->curr = NULL;
}
