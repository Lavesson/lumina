#include <malloc.h>
#include <stdlib.h>
#include <assert.h>
#include "parser.h"
#include "debug.h"

static void reportError(const char* msg);
static char* lexemeName(LexerState* ls, Token token);

static AST* funcDefinition(ParserState* ps);
static AST* topLevelStmtList(ParserState* ps);
static AST* block(ParserState* ps);
static AST* decl(ParserState* ps);
static AST* varDecl(ParserState* ps);
static AST* expr(ParserState* ps);
static AST* stmt(ParserState *ps);
static AST* eqExpr(ParserState* ps);
static AST* primaryExpr(ParserState* ps);
static AST* cmpExpr(ParserState* ps);
static AST* termExpr(ParserState* ps);
static AST* factorExpr(ParserState* ps);
static AST* unaryExpr(ParserState* ps);
static AST* callExpr(ParserState* ps);
static AST* callList(ParserState* ps, AST* callNode);
static AST* paramDecl(ParserState *ps);
static AST* typeSpec(ParserState *ps);
static AST* typeName(ParserState* ps);
static AST* funcReturnTypeHint(ParserState* ps);
static AST* funcReturnType(ParserState *ps);
static AST* binaryOperatorExpr(
    ParserState* ps, const enum TokenType* allowedFollowOps, int opCount, AST* (*nextRule)(ParserState*));

static Token lookAheadToken(ParserState* ps) {
    return lex_lookaheadToken(&ps->ls);
}

static enum TokenType lookAheadType(ParserState* ps) {
    return lookAheadToken(ps).type;
}

static void reportUnexpectedToken(ParserState* ps, Token t) {
    char* name = lexemeName(&ps->ls, t);
    char error[1024];
    sprintf(
        error,
        "Syntax error: Unexpected symbol \"%s\" at location [%zu:%zu]", name, t.lex.line, t.lex.col);
    free(name);
    reportError(error);
}

static Token expectNext(ParserState* ps, enum TokenType expected) {
    Token t = lex_nextToken(&ps->ls);
    if (t.type != expected) {
        reportUnexpectedToken(ps, t);
    }

    return t;
}

static void reportError(const char* msg) {
    // Yeah, this isn't what we're supposed to do, but it'll have to do right now:
    printf("%s\n", msg);
    exit(1);
}

// <top-level-stmt-list> ::= (<fn>)*
static AST* topLevelStmtList(ParserState* ps) {
    AST* programStmtList = ast_new_node((AST) {
        .type = AST_TOPLEVEL_STMT_LIST,
        .data = {
            .AST_TOPLEVEL_STMT_LIST = {
                .statements = ast_new_array()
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
                ast_push_node(
                    programStmtList->data.AST_TOPLEVEL_STMT_LIST.statements,
                    funcDefinition(ps));
                break;
            default:
                reportError("Syntax error: Unknown top level statement");
                break;
        }
    }

    return programStmtList;
}

// <fn> ::= "fn" "ident" "(" params? ")" <block>
static AST* funcDefinition(ParserState* ps) {
    Token nameToken = expectNext(ps, TOK_IDENT);

    expectNext(ps, TOK_LPAREN);

    ASTArray* params = ast_new_array();
    if (lookAheadType(ps) != TOK_RPAREN) {
        // We've got one or more params to take care of:
        for (;;) {
            ast_push_node(params, paramDecl(ps));
            Token next = lex_nextToken(&ps->ls);

            if (next.type == TOK_RPAREN) {
                break;
            } else if (next.type == TOK_COMMA) {
                continue;
            }

            reportUnexpectedToken(ps, next);
        }
    } else {
        expectNext(ps, TOK_RPAREN);
    }

    AST* returnTypeNode = funcReturnType(ps);
    AST* blockNode = block(ps);

    return ast_new_node((AST){
        .type = AST_FN_DEFINITION,
        .data = {
            .AST_FN_DEFINITION = {
                .name = lexemeName(&ps->ls, nameToken),
                .params = params,
                .body = blockNode,
                .returnType = returnTypeNode,
            }
        },
    });
}

static AST* funcReturnType(ParserState *ps) {
    if (lookAheadToken(ps).type == TOK_ARROW) {
        return funcReturnTypeHint(ps);
    }

    return ast_new_node((AST) {
        .type = AST_TYPE_SPEC,
        .data = { .AST_TYPE_SPEC = { .typeInfo = TYPE_UNDEDUCED } }
    });
}

static AST* paramDecl(ParserState *ps) {
    Token identifier = expectNext(ps, TOK_IDENT);
    AST* typeInfo = typeSpec(ps);

    return ast_new_node((AST) {
        .type = AST_PARAM_DECL,
        .data = { .AST_PARAM_DECL = {
                .name = lexemeName(&ps->ls, identifier),
                .initial = NULL,
                .typeSpec = typeInfo
            }
        }
    });
}

// <typeSpec> ::= ":" <typeName>
static AST* typeSpec(ParserState* ps) {
    expectNext(ps, TOK_COLON);
    return typeName(ps);
}


// <returnTypeHint> ::= "->" <typeName>
static AST* funcReturnTypeHint(ParserState* ps) {
    expectNext(ps, TOK_ARROW);
    return typeName(ps);
}

// <typeName> ::= "float" | "int" | "bool" | "string" | <ident>
static AST* typeName(ParserState* ps) {
    Token t = lex_nextToken(&ps->ls);
    enum TypeInfo typeInfo;

    switch (t.type) {
        case TOK_KW_FLOAT:
            typeInfo = TYPE_FLOAT;
            break;
        case TOK_KW_INT:
            typeInfo = TYPE_INT;
            break;
        case TOK_KW_BOOL:
            typeInfo = TYPE_BOOL;
            break;
        case TOK_KW_STRING:
            typeInfo = TYPE_STRING;
            break;
        case TOK_IDENT:
            reportError("We are currently not supporting user-defined types :(");
            break;
    }

    return ast_new_node((AST) {
        .type = AST_TYPE_SPEC,
        .data = { .AST_TYPE_SPEC = { .typeInfo = typeInfo } }
    });
}

static char* lexemeName(LexerState* ls, Token token) {
    // Allocate a string long enough for a null-byte terminated string and set it to zeroes:
    Lexeme* lexContent = &token.lex;
    size_t size = lexContent->length + 1;
    char* lex = malloc(size);
    memset(lex, 0, size);

    // Copy the content from the source code to the allocated string
    strncpy(lex, ls->source + lexContent->start, lexContent->length);
    return lex;
}

// <block> ::= "{" <decl>* "}"
static AST* block(ParserState* ps) {
    ASTArray* declList = ast_new_array();
    expectNext(ps, TOK_LBRACKET);

    while (lookAheadToken(ps).type != TOK_RBRACKET) {
        AST* declNode = decl(ps);
        ast_push_node(declList, declNode);
    }

    expectNext(ps, TOK_RBRACKET);

    return ast_new_node((AST){
        .type = AST_BODY,
        .data = {
            .AST_BODY = { .decls = declList }
        }
    });
}

// <decl> ::= <var-decl> | <stmt>
static AST* decl(ParserState* ps) {
    // Assume only a declaration node of a 'let' statement right now
    Token next = lookAheadToken(ps);

    switch (next.type) {
        case TOK_KW_LET:
            return varDecl(ps);

        default:
            // Assume statement and let deeper parser rules handle error reporting if necessary:
            return stmt(ps);
//            reportUnexpectedToken(ps, next);
    }
}

static AST* returnStmt(ParserState* ps) {
    expectNext(ps, TOK_KW_RETURN);
    AST* returnExpr = expr(ps);
    expectNext(ps, TOK_SEMI);

    return ast_new_node((AST){
        .type = AST_RETURN_STMT,
        .data = {
            .AST_RETURN_STMT = {
                .expr = returnExpr,
                .typeSpec = ast_new_node((AST) {
                    .type = AST_TYPE_SPEC,
                    .data = { .AST_TYPE_SPEC = { .typeInfo = TYPE_UNDEDUCED } }
                })
            }
        }
    });
}

static AST* stmt(ParserState* ps) {
    if (lookAheadToken(ps).type == TOK_KW_RETURN) {
        return returnStmt(ps);
    } else {
        AST* expression = expr(ps);
        expectNext(ps, TOK_SEMI);
        return expression;
    }
}

// <var-decl> ::= "let" <ident> (<type-decl>)? ( "=" <expr> )? ";"
static AST* varDecl(ParserState* ps) {
    expectNext(ps, TOK_KW_LET);
    Token varName = expectNext(ps, TOK_IDENT);
    AST* initial = NULL;
    AST* typeSpecifier = NULL;

    // Optional type specifier
    if (lookAheadType(ps) == TOK_COLON) {
        typeSpecifier = typeSpec(ps);
    } else {
        typeSpecifier = ast_new_node((AST) {
            .type = AST_TYPE_SPEC,
            .data = { .AST_TYPE_SPEC = { .typeInfo = TYPE_UNDEDUCED } }
        });
    }

    // Optional variable initializer:
    if (lookAheadType(ps) != TOK_SEMI) {
         expectNext(ps, TOK_ASSIGN);
         initial = expr(ps);
    }

    expectNext(ps, TOK_SEMI);

    return ast_new_node((AST) {
        .type = AST_VAR_DECL,
        .data = {
            .AST_VAR_DECL = {
                .name = lexemeName(&ps->ls, varName),
                .initial = initial,
                .typeSpec = typeSpecifier,
            }
        }
    });
}

// Helper to extract basic type information about the literal:
static AST* numericLiteral(ParserState* ps, Token t) {
    assert(t.type == TOK_NUMBER);

    AST* node = NULL;
    char* value = lexemeName(&ps->ls, t);

    if (strchr(value, '.') != NULL) {
        // Parse as float
        node = ast_new_node((AST) {
            .type = AST_LIT_FLOAT,
            .data = { .AST_LIT_FLOAT = { .value = strtof(value, NULL) } }
        });
    } else {
        // Parse as int
        node = ast_new_node((AST) {
            .type = AST_LIT_INTEGER,
            .data = { .AST_LIT_INTEGER = { .value = (int)strtol(value, NULL, 10) } }
        });
    }

    free(value);
    return node;
}

// expr ::= eqExpr
static AST* expr(ParserState* ps) {
    // Assume only equality right now - we'll handle more cases here later on, such as if expressions etc
    return eqExpr(ps);
}

// eqExpr ::= cmpExpr ( ( "!=" | "==" ) cmpExpr )*
static AST *eqExpr(ParserState* ps) {
    enum TokenType ops[2] = {TOK_OP_NE, TOK_OP_EQ};
    return binaryOperatorExpr(ps, ops, 2, cmpExpr);
}

// cmpExpr ::= termExpr ( ( ">" | ">=" | "<" | "<=" ) termExpr )*
static AST* cmpExpr(ParserState* ps) {
    enum TokenType ops[4] = {TOK_OP_GT, TOK_OP_GE, TOK_OP_LT, TOK_OP_LE};
    return binaryOperatorExpr(ps, ops, 4, termExpr);
}

// termExpr ::= factorExpr ( ( "-" | "+" ) factorExpr )*
static AST* termExpr(ParserState* ps) {
    enum TokenType ops[2] = {TOK_MINUS, TOK_PLUS};
    return binaryOperatorExpr(ps, ops, 2, factorExpr);
}

// factorExpr ::= unaryExpr ( ( "/" | "*" ) unaryExpr )*
static AST* factorExpr(ParserState* ps) {
    enum TokenType ops[2] = {TOK_MULT, TOK_DIV};
    return binaryOperatorExpr(ps, ops, 2, unaryExpr);
}

// unary ::= ( "!" | "-" ) unary | callExpr
static AST* unaryExpr(ParserState* ps) {
    switch (lookAheadType(ps)) {
        case TOK_OP_NOT:
        case TOK_MINUS: {
            Token next = lex_nextToken(&ps->ls);
            return ast_new_node((AST) {
                .type = AST_UNARY_EXPR,
                .data = {
                    .AST_UNARY_EXPR = {.op = next.type, .expr = unaryExpr(ps)}
                }
            });
        }
        default:
            return callExpr(ps);
    }
}

// callExpr ::= primaryExpr ( callList )*
static AST* callExpr(ParserState* ps) {
    AST* expr = primaryExpr(ps);

    // Check if this is a call, or just a primary expression:
    for (;;) {
        if (lookAheadType(ps) == TOK_LPAREN) {
            expr = callList(ps, expr);
        } else {
            break;
        }
    }

    return expr;
}

// callList ::= "(" ( expr ( "," expr )* )? ")"
static AST* callList(ParserState* ps, AST* callNode) {
    expectNext(ps, TOK_LPAREN);

    ASTArray* args = ast_new_array();
    if (lookAheadType(ps) != TOK_RPAREN) {
        // We've got one or more args to take care of:
        for (;;) {
            ast_push_node(args, expr(ps));
            Token next = lex_nextToken(&ps->ls);

            if (next.type == TOK_RPAREN) {
                break;
            } else if (next.type == TOK_COMMA) {
                continue;
            }

            reportUnexpectedToken(ps, next);
        }
    } else {
        expectNext(ps, TOK_RPAREN);
    }

    return ast_new_node((AST) {
        .type = AST_FUNCTION_CALL,
        .data = { .AST_FUNCTION_CALL = {
            .callNode = callNode,
            .args = args
            }
        }
    });
}

// Generic binary op expression helper for rules on the form:
// thisRule ::= nextRule ( ( op1 | op2 | ... ) nextRule )*
static AST* binaryOperatorExpr(ParserState* ps, const enum TokenType* allowedFollowOps, int opCount, AST* (*nextRule)(ParserState*)) {
    AST* lh = nextRule(ps);

    for (;;) {
        enum TokenType nextToken = lookAheadType(ps);
        bool shouldChain = false;

        for (int i = 0; i < opCount; ++i) {
            if (allowedFollowOps[i] == nextToken) {
                shouldChain = true;
                break;
            }
        }

        if (!shouldChain) {
            break;
        }

        // Since we know this is an operator we're interested in (same as the lookahead),
        // we can just move past this token and continue parsing:
        lex_nextToken(&ps->ls);

        AST* rh = nextRule(ps);
        lh = ast_new_node((AST){
            .type = AST_BINARY_EXPR,
            .data = {
                .AST_BINARY_EXPR = {
                    .op = nextToken,
                    .lh = lh,
                    .rh = rh
                }
            }
        });
    }

    return lh;
}

static AST* primaryExpr(ParserState* ps) {
    // These are primary expressions and not *just* literals, since
    // we might have a parenthesis-enclosed expression at the same
    // level of precedence. It should probably be parsed in a new
    // rule later:
    Token next = lex_nextToken(&ps->ls);
    switch (next.type) {
        case TOK_KW_FALSE:
            return ast_new_node((AST) {
                .type = AST_LIT_BOOL,
                .data = {.AST_LIT_BOOL = {.value = false}}
            });

        case TOK_KW_TRUE:
            return ast_new_node((AST) {
                .type = AST_LIT_BOOL,
                .data = {.AST_LIT_BOOL = {.value = true}}
            });

        case TOK_NUMBER:
            return numericLiteral(ps, next);

        case TOK_STRING:
            return ast_new_node((AST){
                .type = AST_LIT_STR,
                .data = { .AST_LIT_STR = { .value = lexemeName(&ps->ls, next) } }
            });

        case TOK_IDENT:
            return ast_new_node((AST){
                .type = AST_VAR_EXPR,
                .data = { .AST_VAR_EXPR = { .name = lexemeName(&ps->ls, next) } }
            });

        default:
            reportUnexpectedToken(ps, next);
    }

    // This should never ever be possible. I just want the compiler to shut up.
    exit(1);
}

void p_parse(const char* src, ParserState* ps, ParserMode mode) {
    lex_initLexer(src, &ps->ls);

    switch (mode) {
        case PARSER_MODE_DUMP_TOKENS:
            for (;;) {
                Token t = lex_nextToken(&ps->ls);
                debug_printToken(&ps->ls);

                if (t.type == TOK_END) {
                    break;
                }
            }
            break;

        case PARSER_MODE_DUMP_AST:
            ps->ast = topLevelStmtList(ps);
            debug_printAst(ps->ast);
            break;

        case PARSER_MODE_DEFAULT:
            ps->ast = topLevelStmtList(ps);
            break;
    }
}

void p_initParser(ParserState* state) {
    state->ast = NULL;
    state->result = UNDEFINED;
}

void p_clearParserState(ParserState* state) {
    ast_free_node(state->ast);
    lex_clearLexerState(&state->ls);
    state->ast = NULL;
    state->result = UNDEFINED;
}
