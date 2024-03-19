#include <stdlib.h>
#include <stdio.h>
#include "parser.h"
#include "debug.h"
#include "io.h"

int main(int argc, char* argv[]) {
    if (argc == 1) {
        printf("Lumina Compiler\n");
        printf("Usage: \n");
        printf(" lumc [--dump-tokens] [--dump-ast] file.lum\n");
        exit(1);
    }

    ParserMode mode = PARSER_MODE_DEFAULT;

    // Optional flags
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--dump-tokens") == 0) {
            mode = PARSER_MODE_DUMP_TOKENS;
        }

        if (strcmp(argv[i], "--dump-ast") == 0) {
            mode = PARSER_MODE_DUMP_AST;
        }
    }

    SourceDefinition src;
    if (!io_loadSource(&src, argv[argc-1])) {
        printf("Failed to load source file (%s)\n", argv[argc-1]);
        exit(1);
    }

    ParserState ps;
    p_initParser(&ps);
    p_parse(src.text, &ps, mode);
    p_clearParserState(&ps);
    io_clearSource(&src);

    return 0;
}