#include <gtest/gtest.h>

extern "C" {
#include <debug.h>
#include <lexer.h>
}

void expectTokens(LexerState* ls, std::vector<TokenType> expected) {
    int idx = 0;

    for (;;) {
        auto next = lex_nextToken(ls);

        ASSERT_EQ(next.type, expected[idx]) << "Wrong token at position " << idx;
        idx++;

        if (next.type == TOK_END) {
            break;
        }
    }
}

TEST(LexerTests, InitialTest) {
    LexerState ls;
    lex_initLexer("fn main() {}", &ls);
    expectTokens(&ls, { TOK_KW_FN, TOK_IDENT, TOK_LPAREN, TOK_RPAREN, TOK_LBRACKET, TOK_RBRACKET, TOK_END });
}