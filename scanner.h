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
    TOK_SEMI,
    TOK_COLON,
    TOK_COMMA,
    TOK_ASSIGN,
    TOK_TILDE,
    TOK_STRING,
    TOK_IDENT,
    TOK_ARROW,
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

void loadSource(char* path);
void eat(size_t n);
char current();
char next();
bool isAlpha(char value);
bool isNumeric(char value);
bool isAlphaNumeric(char value);
Token consumeToken(enum TokenType type, size_t length);
Token createToken(enum TokenType type, size_t length);
Token readToken();
Token terminal(enum TokenType type);
Token string();
Token error(int length);
void printToken(Token token);
void printLexeme(char* tokenName, Lexeme lexContent);
Token identifier();

#endif
