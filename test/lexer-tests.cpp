#include <gtest/gtest.h>

extern "C" {
#include <debug.h>
#include <lexer.h>
}

void expectTokens(LexerState* ls, std::vector<TokenType> expected) {
    int idx = 0;

    for (;;) {
        auto next = lex_nextToken(ls);

        if (idx >= expected.size()) {
            FAIL() << "Not enough tokens in stream";
        }

        ASSERT_EQ(next.type, expected[idx]) << "Wrong token at position " << idx;
        idx++;

        if (next.type == TOK_END) {
            break;
        }
    }
}

TEST(LexerTests, FunctionDecl) {
    LexerState ls;
    lex_initLexer("fn main() {}", &ls);
    expectTokens(&ls, { TOK_KW_FN, TOK_IDENT, TOK_LPAREN, TOK_RPAREN, TOK_LBRACKET, TOK_RBRACKET, TOK_END });
}

TEST(LexerTests, Assignment) {
    LexerState ls;
    lex_initLexer("let x = 12", &ls);
    expectTokens(&ls, { TOK_KW_LET, TOK_IDENT, TOK_ASSIGN, TOK_NUMBER, TOK_END });
}

TEST(LexerTests, ComparisonOperators) {
    LexerState ls;
    lex_initLexer("x > 5; y < 4; z <= 3; w >= 2;", &ls);
    expectTokens(&ls, {
        TOK_IDENT, TOK_OP_GT, TOK_NUMBER, TOK_SEMI,
        TOK_IDENT, TOK_OP_LT, TOK_NUMBER, TOK_SEMI,
        TOK_IDENT, TOK_OP_LE, TOK_NUMBER, TOK_SEMI,
        TOK_IDENT, TOK_OP_GE, TOK_NUMBER, TOK_SEMI,
        TOK_END
    });
}

TEST(LexerTests, EqualityOperators) {
    LexerState ls;
    lex_initLexer("x == y; y != x;", &ls);
    expectTokens(&ls, {
        TOK_IDENT, TOK_OP_EQ, TOK_IDENT, TOK_SEMI,
        TOK_IDENT, TOK_OP_NE, TOK_IDENT, TOK_SEMI,
        TOK_END
    });
}

TEST(LexerTests, TypedFloatDeclarations) {
    LexerState ls;
    lex_initLexer("let x: float = 2.0;", &ls);
    expectTokens(&ls, {
        TOK_KW_LET,
        TOK_IDENT,
        TOK_COLON,
        TOK_KW_FLOAT,
        TOK_ASSIGN,
        TOK_NUMBER,
        TOK_SEMI,
        TOK_END
    });
}

TEST(LexerTests, TypedIntDeclarations) {
    LexerState ls;
    lex_initLexer("let x: int = 2;", &ls);
    expectTokens(&ls, {
        TOK_KW_LET,
        TOK_IDENT,
        TOK_COLON,
        TOK_KW_INT,
        TOK_ASSIGN,
        TOK_NUMBER,
        TOK_SEMI,
        TOK_END
    });
}

TEST(LexerTests, TypedStringDeclarations) {
    LexerState ls;
    lex_initLexer("let x: string = \"hello\";", &ls);
    expectTokens(&ls, {
        TOK_KW_LET,
        TOK_IDENT,
        TOK_COLON,
        TOK_KW_STRING,
        TOK_ASSIGN,
        TOK_STRING,
        TOK_SEMI,
        TOK_END
    });
}

TEST(LexerTests, TypedBoolDeclarations) {
    LexerState ls;
    lex_initLexer("let x: bool = false;", &ls);
    expectTokens(&ls, {
        TOK_KW_LET,
        TOK_IDENT,
        TOK_COLON,
        TOK_KW_BOOL,
        TOK_ASSIGN,
        TOK_KW_FALSE,
        TOK_SEMI,
        TOK_END
    });
}

TEST(LexerTests, BooleanLiterals) {
    LexerState ls;
    lex_initLexer("let x = false; let y = true;", &ls);
    expectTokens(&ls, {
        TOK_KW_LET, TOK_IDENT, TOK_ASSIGN, TOK_KW_FALSE, TOK_SEMI,
        TOK_KW_LET, TOK_IDENT, TOK_ASSIGN, TOK_KW_TRUE, TOK_SEMI,
        TOK_END
    });
}

TEST(LexerTests, StructDecl) {
    LexerState ls;
    lex_initLexer(R"(
struct MyStruct {
    value: int
})", &ls);
    expectTokens(&ls, {
        TOK_KW_STRUCT, TOK_IDENT, TOK_LBRACKET,
        TOK_IDENT, TOK_COLON, TOK_KW_INT,
        TOK_RBRACKET,
        TOK_END
    });
}

TEST(LexerTests, PublicStructDecl) {
    LexerState ls;
    lex_initLexer(R"(
pub struct MyStruct {
    pub value: int
})", &ls);
    expectTokens(&ls, {
        TOK_KW_PUB, TOK_KW_STRUCT, TOK_IDENT, TOK_LBRACKET,
        TOK_KW_PUB, TOK_IDENT, TOK_COLON, TOK_KW_INT,
        TOK_RBRACKET,
        TOK_END
    });
}

TEST(LexerTests, ReturnStatementsAndValues) {
    LexerState ls;
    lex_initLexer(R"(
pub fn myFunc() -> int {
    return 2;
})", &ls);
    expectTokens(&ls, {
        TOK_KW_PUB, TOK_KW_FN, TOK_IDENT, TOK_LPAREN, TOK_RPAREN, TOK_ARROW, TOK_KW_INT, TOK_LBRACKET,
        TOK_KW_RETURN, TOK_NUMBER, TOK_SEMI,
        TOK_RBRACKET,
        TOK_END
    });
}

TEST(LexerTests, InstanceFunctions) {
    LexerState ls;
    lex_initLexer(R"(
fn myFunc(self: MyStruct) {
    return 2;
})", &ls);
    expectTokens(&ls, {
        TOK_KW_FN, TOK_IDENT, TOK_LPAREN, TOK_KW_SELF, TOK_COLON, TOK_IDENT, TOK_RPAREN, TOK_LBRACKET,
        TOK_KW_RETURN, TOK_NUMBER, TOK_SEMI,
        TOK_RBRACKET,
        TOK_END
    });
}

TEST(LexerTests, MultipleParams) {
    LexerState ls;
    lex_initLexer(R"(
fn myFunc(a: int, b: float) {
    return 2;
})", &ls);
    expectTokens(&ls, {
        TOK_KW_FN, TOK_IDENT, TOK_LPAREN, TOK_IDENT, TOK_COLON, TOK_KW_INT, TOK_COMMA, TOK_IDENT, TOK_COLON, TOK_KW_FLOAT, TOK_RPAREN, TOK_LBRACKET,
        TOK_KW_RETURN, TOK_NUMBER, TOK_SEMI,
        TOK_RBRACKET,
        TOK_END
    });
}

TEST(LexerTests, StringConcat) {
    LexerState ls;
    lex_initLexer("a ~ b", &ls);
    expectTokens(&ls, {
        TOK_IDENT, TOK_TILDE, TOK_IDENT, TOK_END
    });
}

TEST(LexerTests, BasicArithmeticOps) {
    LexerState ls;
    lex_initLexer("a + b * c - d / e", &ls);
    expectTokens(&ls, {
        TOK_IDENT, TOK_PLUS, TOK_IDENT, TOK_MULT,
        TOK_IDENT, TOK_MINUS, TOK_IDENT, TOK_DIV, TOK_IDENT,
        TOK_END
    });
}

TEST(LexerTests, MutatingArithmeticAssignmentOps) {
    LexerState ls;
    lex_initLexer("a += 1; b -= 2; c *= 3; d /= 4;", &ls);
    expectTokens(&ls, {
        TOK_IDENT, TOK_PLUS_ASSIGN, TOK_NUMBER, TOK_SEMI,
        TOK_IDENT, TOK_MINUS_ASSIGN, TOK_NUMBER, TOK_SEMI,
        TOK_IDENT, TOK_MULT_ASSIGN, TOK_NUMBER, TOK_SEMI,
        TOK_IDENT, TOK_DIV_ASSIGN, TOK_NUMBER, TOK_SEMI,
        TOK_END
    });
}

TEST(LexerTests, VoidAsType) {
    LexerState ls;
    lex_initLexer("fn func(): void {}", &ls);
    expectTokens(&ls, {
        TOK_KW_FN, TOK_IDENT, TOK_LPAREN, TOK_RPAREN, TOK_COLON, TOK_KW_VOID, TOK_LBRACKET, TOK_RBRACKET, TOK_END
    });
}
