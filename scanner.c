#include <stdio.h>
#include <malloc.h>
#include <stdbool.h>
#include <stdlib.h>
#include "scanner.h"

typedef struct {
    char* text;
    int curr;
    int line;
    size_t length;
} SourceCode;

static SourceCode source;

Token readToken() {
    if (source.curr + 1 >= source.length) {
        Token t;
        t.type = TOK_END;
        return t;
    }

    while (true) {
        switch (source.text[source.curr]) {
            case '(':
                return terminal(TOK_LPAREN);

            case ')':
                return terminal(TOK_RPAREN);

            case '{':
                return terminal(TOK_LBRACKET);

            case '}':
                return terminal(TOK_RBRACKET);

            case '\n':
                source.line++;
            case ' ':
            case '\t':
                eat();
                break;

            default: {
                char next = source.text[source.curr];
                if (next >= 'A' && next <= 'z') {
                    // A bit too simple:
                    return identifier();
                }

                return error(1);
            }
        }
    }
}

void eat() {
    source.curr++;
}

void loadSource(char* path) {
    FILE* f = fopen(path, "r");

    if (!f) {
        printf("Failed to load source (%s)", path);
        exit(1);
    }

    fseek(f, 0L, SEEK_END);
    source.length = ftell(f);
    rewind(f);

    source.text = malloc(source.length + 1);
    memset(source.text, 0, source.length+1);
    fread(source.text, 1, source.length, f);
    source.curr = 0;
    source.line = 0;
}

void printToken(Token token) {
    switch (token.type) {
        case TOK_ERROR:
            printLexeme("TOK_ERROR", token.lex);
            break;
        case TOK_END:
            printLexeme("TOK_END", token.lex);
            break;
        case TOK_FN:
            printLexeme("TOK_FN", token.lex);
            break;
        case TOK_LPAREN:
            printLexeme("TOK_LPAREN", token.lex);
            break;
        case TOK_RPAREN:
            printLexeme("TOK_RPAREN", token.lex);
            break;
        case TOK_LBRACKET:
            printLexeme("TOK_LBRACKET", token.lex);
            break;
        case TOK_RBRACKET:
            printLexeme("TOK_RBRACKET", token.lex);
            break;
        case TOK_IDENT:
            printLexeme("TOK_IDENT", token.lex);
            break;
    }
}

Token terminal(enum TokenType type) {
    Token token;
    token.type = type;
    token.lex.start = source.curr;
    token.lex.length = 1;
    token.lex.line = source.line;
    eat();

    return token;
}

Token identifier() {
    Token token;
    token.type = TOK_IDENT;
    token.lex.start = source.curr;
    token.lex.length = 0;
    token.lex.line = source.line;

    char next = source.text[source.curr];

    while (next > 'A' && next < 'z') {
        token.lex.length++;
        eat();
        next = source.text[source.curr];
    }

    return token;
}

Token error(int length) {
    Token token;
    token.lex.start = source.curr;
    token.lex.length = length;
    token.lex.line = source.line;
    token.type = TOK_ERROR;
    eatN(length);

    return token;
}

void printLexeme(char* tokenName, Lexeme lexContent) {
    size_t size = lexContent.length + 1;
    char* lex = malloc(size);
    memset(lex, 0, size);
    strncpy(lex, source.text + lexContent.start, lexContent.length);
    printf("%s [ %s, line %zu ]\n", tokenName, lex, lexContent.line);
    free(lex);
}

void eatN(int n) {
    source.curr += n;
}
