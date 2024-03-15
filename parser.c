#include <malloc.h>
#include "parser.h"
#include "debug.h"

ParserState p_parse(const char* sourceFile, ParserState* ps) {
    LexerState ls;
    lex_loadSource(&ls, sourceFile);

    for (;;) {
        Token next = lex_nextToken(&ls);

        debug_printToken(&ls);

        if (next.type == TOK_END) {
            break;
        }
    }
}

void p_initializeState(ParserState* state) {
    state->ast = malloc(sizeof(AST));
    state->result = UNDEFINED;
    state->curr = NULL;
}
