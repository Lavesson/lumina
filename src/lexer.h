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

/**
 * Initialize the lexer state
 * @param src The source code to scan
 * @param ls The lexer state to initialize
 */
void lex_initLexer(const char* src, LexerState* ls);

/**
 * Read and consume the next token
 *
 * This will consume/read the next token from the current state and move
 * to the next token in the lexer. It will also place the read token in
 * ls->current for convenience.
 *
 * @param ls The lexer state to read from
 * @return The token that was consumed
 */
Token lex_nextToken(LexerState* ls);

/**
 * Read one token ahead, without consuming it
 *
 * This will read the next token without consuming it, keeping the state
 * at the same location as before. It will also place the read token in
 * ls->lookahead for convenience.
 *
 * @param ls The lexer state to read from
 * @return The token that was read
 */
Token lex_lookaheadToken(LexerState* ls);

/**
 * Clear the given lexer state.
 *
 * NOTE: It will free resources held by the state, such as allocated strings for
 * lexemes. It won't, however, free the structure itself, since it's assumed to
 * be a stack allocation. If it's not, it's up to the caller to free it properly.
 *
 * @param ls The state to clear
 */
void lex_clearLexerState(LexerState* ls);

#endif
