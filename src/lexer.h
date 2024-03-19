#ifndef LUMINA_LEXER_H
#define LUMINA_LEXER_H

#include <string.h>
#include "io.h"

enum TokenType {
    TOK_ERROR,
    TOK_END,
    TOK_KW_FN,
    TOK_KW_INT,
    TOK_KW_FLOAT,
    TOK_KW_FALSE,
    TOK_KW_TRUE,
    TOK_KW_LET,
    TOK_KW_PUB,
    TOK_KW_RETURN,
    TOK_KW_SELF,
    TOK_KW_STRING,
    TOK_KW_STRUCT,
    TOK_KW_VOID,
    TOK_KW_BOOL,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACKET,
    TOK_RBRACKET,
    TOK_SEMI,
    TOK_NUMBER,
    TOK_COLON,
    TOK_COMMA,
    TOK_ASSIGN,
    TOK_TILDE,
    TOK_STRING,
    TOK_IDENT,
    TOK_ARROW,
    TOK_PLUS,
    TOK_PLUS_ASSIGN,
    TOK_MINUS,
    TOK_MINUS_ASSIGN,
    TOK_MULT,
    TOK_MULT_ASSIGN,
    TOK_DIV,
    TOK_DIV_ASSIGN,
    TOK_OP_NE,
    TOK_OP_EQ,
    TOK_OP_LT,
    TOK_OP_LE,
    TOK_OP_GT,
    TOK_OP_GE,
    TOK_OP_NOT,
};

typedef struct {
    size_t start;
    size_t length;
    size_t line;
    size_t col;
} Lexeme;

typedef struct {
    enum TokenType type;
    Lexeme lex;
} Token;

typedef struct {
    char* source;
    int curr;
    int col;
    int line;
    size_t length;
    Token current;
    Token lookahead;
} LexerState;

void lex_initLexer(char* src, LexerState* ls);
Token lex_nextToken(LexerState* ls);
Token lex_lookaheadToken(LexerState* ls);

#endif
