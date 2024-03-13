#ifndef LUMINA_SCANNER_H
#define LUMINA_SCANNER_H

#include <string.h>

enum TokenType {
    TOK_ERROR,
    TOK_END,
    TOK_FN,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACKET,
    TOK_RBRACKET,
    TOK_IDENT,
};

typedef struct {
    size_t start;
    size_t length;
    size_t line;
} Lexeme;

typedef struct {
    enum TokenType type;
    Lexeme lex;
} Token;

void loadSource(char* path);
void eat();
void eatN(int n);
Token readToken();
Token terminal(enum TokenType type);
Token error(int length);
void printToken(Token token);
void printLexeme(char* tokenName, Lexeme lexContent);
Token identifier();

#endif
