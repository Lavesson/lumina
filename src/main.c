#include <stdlib.h>
#include <stdio.h>
#include "parser.h"
#include "debug.h"
#include "io.h"

int main() {
    SourceDefinition src;

    if (!io_loadSource(&src, "../test-files/unary-ops.lum")) {
        printf("Failed to load source file");
        exit(1);
    }

    ParserState ps;
    p_initParser(&ps);
    p_parse(src.text, &ps);
    debug_printAst(ps.ast);
    p_clearParserState(&ps);

    return 0;
}