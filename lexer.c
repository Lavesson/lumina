#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "lexer.h"

typedef struct {
    char* text;
    int curr;
    int col;
    int line;
    size_t length;
} SourceCode;

static SourceCode source;

static void eatLineComment();
static void eatBlockComment();
static void eatLineEnd();
static Token number();
static Token identifierOrKeyword();
static Token identifier();
static Token terminal(enum TokenType type);
static Token identifyToken(char* keyword, enum TokenType type);
static Token string();
static void eat(size_t n);
static char current();
static char next();
static bool isAlpha(char value);
static bool isNumeric(char value);
static bool isAlphaNumeric(char value);
static Token consumeToken(enum TokenType type, size_t length);
static Token createToken(enum TokenType type, size_t length);
static Token error(int length);
static void printLexeme(char* tokenName, Lexeme lexContent);

bool atEnd() {
    return source.curr + 1 >= source.length;
}

Token lex_readToken() {
    while (!atEnd()) {
        switch (current()) {
            case '(':
                return terminal(TOK_LPAREN);
            case ')':
                return terminal(TOK_RPAREN);
            case '{':
                return terminal(TOK_LBRACKET);
            case '}':
                return terminal(TOK_RBRACKET);
            case ';':
                return terminal(TOK_SEMI);
            case ',':
                return terminal(TOK_COMMA);
            case ':':
                return terminal(TOK_COLON);
            case '=':
                return terminal(TOK_ASSIGN);
            case '~':
                return terminal(TOK_TILDE);
            case '"':
                return string();
            case '\n':
                eatLineEnd();
                break;

            case ' ':
            case '\t':
                eat(1);
                break;

            default: {
                if (isNumeric(current())) {
                    return number();
                }

                if (isAlpha(current())) {
                    return identifierOrKeyword();
                }

                if (current() == '-') {
                    switch (next()) {
                        case '>':
                            return consumeToken(TOK_ARROW, 2);
                        case '=':
                            return consumeToken(TOK_MINUS_ASSIGN, 2);
                    }

                    return consumeToken(TOK_MINUS, 1);
                }

                if (current() == '+') {
                    if (next() == '=') {
                        return consumeToken(TOK_PLUS_ASSIGN, 2);
                    }

                    return consumeToken(TOK_PLUS, 1);
                }

                if (current() == '*') {
                    if (next() == '=') {
                        return consumeToken(TOK_MULT_ASSIGN, 2);
                    }

                    return consumeToken(TOK_MULT, 1);
                }

                if (current() == '/') {
                    switch (next()) {
                        case '=':
                            return consumeToken(TOK_DIV_ASSIGN, 2);
                        case '/':
                            eatLineComment();
                            continue;
                        case '*':
                            eatBlockComment();
                            continue;
                    }

                    return consumeToken(TOK_DIV, 1);
                }

                return error(1);
            }
        }
    }

    return createToken(TOK_END, 0);
}

static Token number() {
    Token token = createToken(TOK_NUMBER, 0);

    // Integer part
    while (isNumeric(current())) {
        token.lex.length++;
        eat(1);
    }

    // Decimal part
    if (current() == '.') {
        if (!isNumeric(next())) {
            token.lex.length++;
            eat(1);

            token.type = TOK_ERROR;
            return token;
        }

        // Eat the dot, like pacman:
        token.lex.length++;
        eat(1);

        // Decimal numbers
        while (isNumeric(current())) {
            token.lex.length++;
            eat(1);
        }
    }

    return token;
}

static void eatLineEnd() {
    eat(1);
    source.line++;
    source.col = 0;
}

static void eatLineComment() {
    while (current() != '\n' && !atEnd()) {
        eat(1);
    }
}

static void eatBlockComment() {
    // Eat the initial opening of the block comment
    eat(2);

    while (!atEnd() && (current() != '*' || next() != '/')) {
        if (current() == '\n') {
            eatLineEnd();
        } else {
            eat(1);
        }
    }

    if (atEnd()) {
        printf("Unexpected end of file. Non-terminated block comment.");
        exit(1);
    }

    // Eat the closing of the block comment
    eat(2);
}

void lex_loadSource(char* path) {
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
        case TOK_KW_FN:
            printLexeme("TOK_KW_FN", token.lex);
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
        case TOK_ARROW:
            printLexeme("TOK_ARROW", token.lex);
            break;
        case TOK_SEMI:
            printLexeme("TOK_SEMI", token.lex);
            break;
        case TOK_STRING:
            printLexeme("TOK_STRING", token.lex);
            break;
        case TOK_ASSIGN:
            printLexeme("TOK_ASSIGN", token.lex);
            break;
        case TOK_COLON:
            printLexeme("TOK_COLON", token.lex);
            break;
        case TOK_COMMA:
            printLexeme("TOK_COMMA", token.lex);
            break;
        case TOK_TILDE:
            printLexeme("TOK_TILDE", token.lex);
            break;
        case TOK_PLUS:
            printLexeme("TOK_PLUS", token.lex);
            break;
        case TOK_MINUS:
            printLexeme("TOK_MINUS", token.lex);
            break;
        case TOK_MULT:
            printLexeme("TOK_MULT", token.lex);
            break;
        case TOK_DIV:
            printLexeme("TOK_DIV", token.lex);
            break;
        case TOK_NUMBER:
            printLexeme("TOK_NUMBER", token.lex);
            break;
        case TOK_MULT_ASSIGN:
            printLexeme("TOK_MULT_ASSIGN", token.lex);
            break;
        case TOK_PLUS_ASSIGN:
            printLexeme("TOK_PLUS_ASSIGN", token.lex);
            break;
        case TOK_MINUS_ASSIGN:
            printLexeme("TOK_MINUS_ASSIGN", token.lex);
            break;
        case TOK_DIV_ASSIGN:
            printLexeme("TOK_DIV_ASSIGN", token.lex);
            break;
        case TOK_KW_FLOAT:
            printLexeme("TOK_KW_FLOAT", token.lex);
            break;
        case TOK_KW_INT:
            printLexeme("TOK_KW_INT", token.lex);
            break;
        case TOK_KW_LET:
            printLexeme("TOK_KW_LET", token.lex);
            break;
        case TOK_KW_PUB:
            printLexeme("TOK_KW_PUB", token.lex);
            break;
        case TOK_KW_RETURN:
            printLexeme("TOK_KW_RETURN", token.lex);
            break;
        case TOK_KW_SELF:
            printLexeme("TOK_KW_SELF", token.lex);
            break;
        case TOK_KW_STRING:
            printLexeme("TOK_KW_STRING", token.lex);
            break;
        case TOK_KW_STRUCT:
            printLexeme("TOK_KW_STRUCT", token.lex);
            break;
        case TOK_KW_VOID:
            printLexeme("TOK_KW_VOID", token.lex);
            break;
        default:
            printf("[UNKNOWN TOKEN]\n");
    }
}

static Token terminal(enum TokenType type) {
    Token token = createToken(type, 1);
    eat(1);
    return token;
}

static Token identifierOrKeyword() {
    switch (source.text[source.curr]) {
        case 'f': {
            switch (source.text[source.curr+1]) {
                case 'n': return identifyToken("fn", TOK_KW_FN);
                case 'l': return identifyToken("float", TOK_KW_FLOAT);
            }
        }

        case 'i': return identifyToken("int", TOK_KW_INT);
        case 'l': return identifyToken("let", TOK_KW_LET);
        case 'p': return identifyToken("pub", TOK_KW_PUB);
        case 'r': return identifyToken("return", TOK_KW_RETURN);

        case 's': {
            switch (source.text[source.curr+1]) {
                case 'e': return identifyToken("self", TOK_KW_SELF);
                case 't': {
                    switch (source.text[source.curr+2]) {
                        case 'r': {
                            switch (source.text[source.curr+3]) {
                                case 'i': return identifyToken("string", TOK_KW_STRING);
                                case 'u': return identifyToken("struct", TOK_KW_STRUCT);
                            }
                        }
                    }
                }
            }
        }

        case 'v': return identifyToken("void", TOK_KW_VOID);
    }

    return identifier();
}

static Token identifier() {
    Token token = createToken(TOK_IDENT, 0);

    while (isAlphaNumeric(current())) {
        token.lex.length++;
        eat(1);
    }

    return token;
}

Token identifyToken(char* keyword, enum TokenType type) {
    size_t start = source.curr;
    Token token = identifier();
    size_t kwLength = strlen(keyword);
    if (token.lex.length == kwLength && memcmp(keyword, source.text + start, kwLength) == 0) {
        // Needs more checks
        token.type = type;
    }

    return token;
}

Token error(int length) {
    Token token = createToken(TOK_ERROR, length);
    eat(length);
    return token;
}

void printLexeme(char* tokenName, Lexeme lexContent) {
    size_t size = lexContent.length + 1;
    char* lex = malloc(size);
    memset(lex, 0, size);
    strncpy(lex, source.text + lexContent.start, lexContent.length);
    printf("%s [ \"%s\", [%zu:%zu] ]\n", tokenName, lex, lexContent.line+1, lexContent.col+1);
    free(lex);
}

static void eat(size_t n) {
    source.curr += n;
    source.col += n;
}

static Token createToken(enum TokenType type, size_t length) {
    Token result;
    result.type = type;
    result.lex.start = source.curr;
    result.lex.length = length;
    result.lex.line = source.line;
    result.lex.col = source.col;
    return result;
}

static Token consumeToken(enum TokenType type, size_t length) {
    Token result = createToken(type, length);
    eat(length);
    return result;
}

static Token string() {
    Token result = createToken(TOK_STRING, 0);

    // Eat the initial quotation mark
    eat(1);

    while (current() != '"' && source.curr < source.length - 1) {
        eat(1);
    }

    // Trim quotation marks from string
    result.lex.length = source.curr - result.lex.start - 1;
    result.lex.start++;

    // Eat the end quotation mark:
    eat(1);

    return result;
}

static bool isAlpha(char value) {
    return value >= 'A' && value <= 'z';
}

static bool isNumeric(char value) {
    return value >= '0' && value <= '9';
}

static bool isAlphaNumeric(char value) {
    return isAlpha(value) || isNumeric(value);
}

static char current() {
    return source.text[source.curr];
}

static char next() {
    return source.text[source.curr+1];
}
