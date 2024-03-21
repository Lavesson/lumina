#include <stdio.h>
#include <stdlib.h>
#include "semantics.h"

static void analyzeNode(AST *ast);
static void analyzeNodes(ASTArray* array);

void sem_analyze(char* src, SemanticAnalyzerState* sa, ParserMode mode) {
    p_parse(src, &sa->ps, mode);

    // TODO: Should probably not be a "parser mode" anymore
    if (mode == PARSER_MODE_DEFAULT) {
        analyzeNode(sa->ps.ast);
    }
}

void sem_initAnalyzer(SemanticAnalyzerState* sa) {
    p_initParser(&sa->ps);
}

void sem_clearAnalyzerState(SemanticAnalyzerState* sa) {
    p_clearParserState(&sa->ps);
}

static void analyzeNode(AST* ast) {
    switch (ast->type) {
        case AST_TOPLEVEL_STMT_LIST:
            analyzeNodes(ast->data.AST_TOPLEVEL_STMT_LIST.statements);
            break;
        case AST_FN_DEFINITION:
            analyzeNodes(ast->data.AST_FN_DEFINITION.params);
            analyzeNode(ast->data.AST_FN_DEFINITION.body);
            break;
        case AST_BODY:
            analyzeNodes(ast->data.AST_BODY.decls);
            break;
        case AST_VAR_DECL:
            // This is where things start getting interesting
            break;
        case AST_PARAM_DECL:
            break;
        case AST_LIT_FLOAT:
            break;
        case AST_LIT_INTEGER:
            break;
        case AST_LIT_STR:
            break;
        case AST_LIT_BOOL:
            break;
        case AST_BINARY_EXPR:
            break;
        case AST_UNARY_EXPR:
            break;
        case AST_FUNCTION_CALL:
            break;
        case AST_VAR_EXPR:
            break;
        case AST_TYPE_SPEC:
            break;
        default:
            printf("Missing AST node in semantic analyzer");
            exit(1);
    }
}

static void analyzeNodes(ASTArray* array) {
    for (int i = 0; i < array->count; ++i) {
        analyzeNode(array->nodes[i]);
    }
}
