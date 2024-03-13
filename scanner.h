#ifndef LUMINA_SCANNER_H
#define LUMINA_SCANNER_H

#include <string.h>

enum TokenType {
    TOK_ERROR,
    TOK_END,
    TOK_KW_FN,
    TOK_KW_INT,
    TOK_KW_FLOAT,
    TOK_KW_LET,
    TOK_KW_PUB,
    TOK_KW_RETURN,
    TOK_KW_SELF,
    TOK_KW_STRING,
    TOK_KW_STRUCT,
    TOK_KW_VOID,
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
Token string();
Token error(int length);
void printToken(Token token);
void printLexeme(char* tokenName, Lexeme lexContent);

#endif
