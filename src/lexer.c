#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "lexer.h"

static void eatLineComment(LexerState* ls);
static void eatBlockComment(LexerState* ls);
static void eatLineEnd(LexerState* ls);
static Token number(LexerState* ls);
static Token identifierOrKeyword(LexerState* ls);
static Token identifier(LexerState* ls);
static Token single(LexerState* ls, enum TokenType type);
static Token identifyToken(LexerState* ls, char* keyword, enum TokenType type);
static Token string(LexerState* ls);
static void eat(LexerState* ls, size_t n);
static char current(LexerState* ls);
static char next(LexerState* ls);
static bool isAlpha(char value);
static bool isNumeric(char value);
static bool isAlphaNumeric(char value);
static Token consumeToken(LexerState* ls, enum TokenType type, size_t length);
static Token createToken(LexerState* ls, enum TokenType type, size_t length);
static Token error(LexerState* ls, int length);
Token readToken(LexerState* ls);

bool atEnd(LexerState* source) {
    return source->curr >= source->length;
}

Token readToken(LexerState* ls) {
    while (!atEnd(ls)) {
        switch (current(ls)) {
            case '(':
                return single(ls, TOK_LPAREN);
            case ')':
                return single(ls, TOK_RPAREN);
            case '{':
                return single(ls, TOK_LBRACKET);
            case '}':
                return single(ls, TOK_RBRACKET);
            case ';':
                return single(ls, TOK_SEMI);
            case ',':
                return single(ls, TOK_COMMA);
            case ':':
                return single(ls, TOK_COLON);
            case '=':
                if (next(ls) == '=') {
                    return consumeToken(ls, TOK_OP_EQ, 2);
                } else {
                    return single(ls, TOK_ASSIGN);
                }
            case '!':
                if (next(ls) == '=') {
                    return consumeToken(ls, TOK_OP_NE, 2);
                } else {
                    return single(ls, TOK_OP_NOT);
                }
            case '<': {
                if (next(ls) == '=') {
                    return consumeToken(ls, TOK_OP_LE, 2);
                } else {
                    return single(ls, TOK_OP_LT);
                }
            }
            case '>': {
                if (next(ls) == '=') {
                    return consumeToken(ls, TOK_OP_GE, 2);
                } else {
                    return single(ls, TOK_OP_GT);
                }
            }
            case '~':
                return single(ls, TOK_TILDE);
            case '"':
                return string(ls);
            case '\n':
                eatLineEnd(ls);
                break;

            case ' ':
            case '\t':
                eat(ls, 1);
                break;

            default: {
                if (isNumeric(current(ls))) {
                    return number(ls);
                }

                if (isAlpha(current(ls))) {
                    return identifierOrKeyword(ls);
                }

                if (current(ls) == '-') {
                    switch (next(ls)) {
                        case '>':
                            return consumeToken(ls, TOK_ARROW, 2);
                        case '=':
                            return consumeToken(ls, TOK_MINUS_ASSIGN, 2);
                    }

                    return consumeToken(ls, TOK_MINUS, 1);
                }

                if (current(ls) == '+') {
                    if (next(ls) == '=') {
                        return consumeToken(ls, TOK_PLUS_ASSIGN, 2);
                    }

                    return consumeToken(ls, TOK_PLUS, 1);
                }

                if (current(ls) == '*') {
                    if (next(ls) == '=') {
                        return consumeToken(ls, TOK_MULT_ASSIGN, 2);
                    }

                    return consumeToken(ls, TOK_MULT, 1);
                }

                if (current(ls) == '/') {
                    switch (next(ls)) {
                        case '=':
                            return consumeToken(ls, TOK_DIV_ASSIGN, 2);
                        case '/':
                            eatLineComment(ls);
                            continue;
                        case '*':
                            eatBlockComment(ls);
                            continue;
                    }

                    return consumeToken(ls, TOK_DIV, 1);
                }

                return error(ls, 1);
            }
        }
    }

    return createToken(ls, TOK_END, 0);
}

Token lex_lookaheadToken(LexerState* state) {
    // Keep track of where we are before the lookahead:
    int curr = state->curr;
    int line = state->line;
    int col = state->col;

    // Parse the next token:
    state->lookahead = readToken(state);

    // Restore the state:
    state->curr = curr;
    state->line = line;
    state->col = col;

    return state->lookahead;
}

Token lex_nextToken(LexerState* state) {
    state->current = readToken(state);
    return state->current;
}

static Token number(LexerState* ls) {
    Token token = createToken(ls, TOK_NUMBER, 0);

    // Integer part
    while (isNumeric(current(ls))) {
        token.lex.length++;
        eat(ls, 1);
    }

    // Decimal part
    if (current(ls) == '.') {
        if (!isNumeric(next(ls))) {
            token.lex.length++;
            eat(ls, 1);

            token.type = TOK_ERROR;
            return token;
        }

        // Eat the dot, like pacman:
        token.lex.length++;
        eat(ls, 1);

        // Decimal numbers
        while (isNumeric(current(ls))) {
            token.lex.length++;
            eat(ls, 1);
        }
    }

    return token;
}

static void eatLineEnd(LexerState* ls) {
    eat(ls, 1);
    ls->line++;
    ls->col = 0;
}

static void eatLineComment(LexerState* ls) {
    while (current(ls) != '\n' && !atEnd(ls)) {
        eat(ls, 1);
    }
}

static void eatBlockComment(LexerState* ls) {
    // Eat the initial opening of the block comment
    eat(ls, 2);

    while (!atEnd(ls) && (current(ls) != '*' || next(ls) != '/')) {
        if (current(ls) == '\n') {
            eatLineEnd(ls);
        } else {
            eat(ls, 1);
        }
    }

    if (atEnd(ls)) {
        printf("Unexpected end of file. Non-terminated block comment.");
        exit(1);
    }

    // Eat the closing of the block comment
    eat(ls, 2);
}

void lex_initLexer(const char* src, LexerState* ls) {
    // Allocate enough space for the source string, including null termination:
    ls->length = strlen(src);
    ls->source = malloc(ls->length + 1);
    strcpy(ls->source, src);
    ls->curr = 0;
    ls->line = 0;
    ls->col = 0;
}

void lex_clearLexerState(LexerState* ls) {
    free(ls->source);
    ls->source = NULL;
    ls->curr = 0;
    ls->line = 0;
    ls->length = 0;
}

static Token single(LexerState* ls, enum TokenType type) {
    return consumeToken(ls, type, 1);
}

static Token identifierOrKeyword(LexerState* ls) {
    switch (ls->source[ls->curr]) {
        case 'b': return identifyToken(ls, "bool", TOK_KW_BOOL);

        case 'f': {
            switch (ls->source[ls->curr + 1]) {
                case 'a': return identifyToken(ls, "false", TOK_KW_FALSE);
                case 'n': return identifyToken(ls, "fn", TOK_KW_FN);
                case 'l': return identifyToken(ls, "float", TOK_KW_FLOAT);
            }
        }

        case 'i': return identifyToken(ls, "int", TOK_KW_INT);
        case 'l': return identifyToken(ls, "let", TOK_KW_LET);
        case 'p': return identifyToken(ls, "pub", TOK_KW_PUB);
        case 'r': return identifyToken(ls, "return", TOK_KW_RETURN);

        case 's': {
            switch (ls->source[ls->curr + 1]) {
                case 'e': return identifyToken(ls, "self", TOK_KW_SELF);
                case 't': {
                    switch (ls->source[ls->curr + 2]) {
                        case 'r': {
                            switch (ls->source[ls->curr + 3]) {
                                case 'i': return identifyToken(ls, "string", TOK_KW_STRING);
                                case 'u': return identifyToken(ls, "struct", TOK_KW_STRUCT);
                            }
                        }
                    }
                }
            }
        }

        case 't': return identifyToken(ls, "true", TOK_KW_TRUE);
        case 'v': return identifyToken(ls, "void", TOK_KW_VOID);
    }

    return identifier(ls);
}

static Token identifier(LexerState* ls) {
    Token token = createToken(ls, TOK_IDENT, 0);

    while (isAlphaNumeric(current(ls))) {
        token.lex.length++;
        eat(ls, 1);
    }

    return token;
}

Token identifyToken(LexerState* ls, char* keyword, enum TokenType type) {
    size_t start = ls->curr;
    Token token = identifier(ls);
    size_t kwLength = strlen(keyword);
    if (token.lex.length == kwLength && memcmp(keyword, ls->source + start, kwLength) == 0) {
        token.type = type;
    }

    return token;
}

Token error(LexerState* ls, int length) {
    Token token = createToken(ls, TOK_ERROR, length);
    eat(ls, length);
    return token;
}

static void eat(LexerState* ls, size_t n) {
    ls->curr += n;
    ls->col += n;
}

static Token createToken(LexerState* ls, enum TokenType type, size_t length) {
    Token result;
    result.type = type;
    result.lex.start = ls->curr;
    result.lex.length = length;
    result.lex.line = ls->line;
    result.lex.col = ls->col;
    return result;
}

static Token consumeToken(LexerState* ls, enum TokenType type, size_t length) {
    Token result = createToken(ls, type, length);
    eat(ls, length);
    return result;
}

static Token string(LexerState* ls) {
    Token result = createToken(ls, TOK_STRING, 0);

    // Eat the initial quotation mark
    eat(ls, 1);

    while (current(ls) != '"' && ls->curr < ls->length - 1) {
        eat(ls, 1);
    }

    // Trim quotation marks from string
    result.lex.length = ls->curr - result.lex.start - 1;
    result.lex.start++;

    // Eat the end quotation mark:
    eat(ls, 1);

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

static char current(LexerState* ls) {
    return ls->source[ls->curr];
}

static char next(LexerState* ls) {
    return ls->source[ls->curr + 1];
}
