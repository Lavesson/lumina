#include <malloc.h>
#include <stdlib.h>
#include "parser.h"

static AST* funcDefinition(ParserState* ps);
static AST* topLevelStmtList(ParserState* ps);
static void paramList(ParserState* ps);
static void reportError(const char* msg);
static void block(ParserState* ps);
static char* lexemeName(LexerState* ls, Token current);
static ASTArray init_ast_array();
static void push_ast_node(ASTArray* array, AST* node);

AST* new_ast(AST node) {
    AST* astPtr = malloc(sizeof(AST));
    if (astPtr) { *astPtr = node; }
    return astPtr;
}

static Token expectNext(ParserState* ps, enum TokenType expected) {
    Token t = lex_nextToken(&ps->ls);
    if (t.type != expected) {
        reportError("Syntax error: Unexpected symbol");
    }

    return t;
}

static void reportError(const char* msg) {
    // Yeah, this isn't what we're supposed to do, but it'll have to do right now:
    printf("%s\n", msg);
    exit(1);
}

// <top-level-stmt-list> ::= <fn>
static AST* topLevelStmtList(ParserState* ps) {
    AST* programStmtList = new_ast((AST) {
        .type = AST_TOPLEVEL_STMT_LIST,
        .data = {
            .AST_TOPLEVEL_STMT_LIST = {
                .statements = init_ast_array()
            }
        }
    });

    for (;;) {
        Token token = lex_nextToken(&ps->ls);

        if (token.type == TOK_END) {
            break;
        }

        switch (token.type) {
            case TOK_KW_FN:
                push_ast_node(
                    &programStmtList->data.AST_TOPLEVEL_STMT_LIST.statements,
                    funcDefinition(ps));
                break;
            default:
                reportError("Syntax error: Unknown top level statement");
                break;
        }
    }

    return programStmtList;
}

static void push_ast_node(ASTArray* array, AST* node) {
    const int MIN_CAPACITY = 8;

    if (array->capacity < array->count + 1) {
        array->capacity = array->capacity < MIN_CAPACITY
            ? MIN_CAPACITY
            : array->capacity * 2;

        AST** newNodeSpace = realloc(array->nodes, sizeof(AST*) * array->capacity);
        if (newNodeSpace) {
            array->nodes = newNodeSpace;
        } else {
            printf("Out of memory");
            exit(1);
        }
    }

    array->nodes[array->count++] = node;
}

static ASTArray* new_ast_array() {
    return NULL;
}

// <fn> ::= "fn" "ident" <param-list> <block>
static AST* funcDefinition(ParserState* ps) {
    Token nameToken = expectNext(ps, TOK_IDENT);
    paramList(ps);
    block(ps);
    return new_ast((AST){
        .type = AST_FN_DEFINITION,
        .data = {
            .AST_FN_DEFINITION = { .name = lexemeName(&ps->ls, nameToken), .body = NULL }
        }
    });
}

static char* lexemeName(LexerState* ls, Token current) {
    // Allocate a string long enough for a null-byte terminated string and set it to zeroes:
    Lexeme* lexContent = &current.lex;
    size_t size = lexContent->length + 1;
    char* lex = malloc(size);
    memset(lex, 0, size);

    // Copy the content from the source code to the allocated string
    strncpy(lex, ls->source + lexContent->start, lexContent->length);
    return lex;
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

ASTArray init_ast_array() {
    ASTArray result;
    result.capacity = 0;
    result.count = 0;
    result.nodes = NULL;
    return result;
}

void p_parse(const char* sourceFile, ParserState* ps) {
    lex_loadSource(&ps->ls, sourceFile);
    ps->ast = topLevelStmtList(ps);
}

void p_initializeState(ParserState* state) {
    state->ast = NULL;
    state->result = UNDEFINED;
}
