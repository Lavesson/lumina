#include "parser.h"
#include "debug.h"

enum ParseResult parse(const char* sourceFile) {
    LexerState ls;
    lex_loadSource(&ls, sourceFile);

    for (;;) {
        Token next = lex_nextToken(&ls);
        debug_printToken(&ls);

        if (next.type == TOK_END) {
            break;
        }
    }

    return OK;
}
