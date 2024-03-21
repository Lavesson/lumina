#include <stdlib.h>
#include <stdio.h>
#include "parser.h"
#include "debug.h"
#include "io.h"
#include "semantics.h"

typedef enum {
    EXEC_FILE,
    EXEC_EVAL,
} ExecMode;

void compile(char* src, ParserMode mode);
void compileFile(char* file, ParserMode mode);
void compileExpr(char* expr, ParserMode mode);

int main(int argc, char* argv[]) {
    if (argc == 1) {
        printf("Lumina Compiler\n");
        printf("Usage: \n");
        printf(" lumc [--dump-tokens] [--dump-ast] [--eval] ( file.lum | <expression> )\n");
        exit(1);
    }

    // Default values:
    ParserMode parserMode = PARSER_MODE_DEFAULT;
    ExecMode execMode = EXEC_FILE;

    // Optional flags
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--dump-tokens") == 0) {
            parserMode = PARSER_MODE_DUMP_TOKENS;
        }

        if (strcmp(argv[i], "--dump-ast") == 0) {
            parserMode = PARSER_MODE_DUMP_AST;
        }

        if (strcmp(argv[i], "--eval") == 0) {
            execMode = EXEC_EVAL;
        }
    }

    switch (execMode) {
        case EXEC_FILE:
            compileFile(argv[argc-1], parserMode);
            break;
        case EXEC_EVAL:
            compileExpr(argv[argc-1], parserMode);
            break;
    }

    return 0;
}

void compileExpr(char* expr, ParserMode mode) {
    compile(expr, mode);
}

void compileFile(char* file, ParserMode mode) {
    SourceDefinition src;
    if (!io_loadSource(&src, file)) {
        printf("Failed to load source file (%s)\n", file);
        exit(1);
    }

    compile(src.text, mode);
    io_clearSource(&src);
}

void compile(char* src, ParserMode mode) {
    SemanticAnalyzerState sa;
    sem_initAnalyzer(&sa);
    sem_analyze(src, &sa, mode);
    sem_clearAnalyzerState(&sa);
}
