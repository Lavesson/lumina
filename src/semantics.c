#include <stdio.h>
#include <stdlib.h>
#include "semantics.h"

static TypedNode analyzeNode(AST *ast);
static void analyzeNodes(ASTArray* array);

void sem_analyze(const char* src, SemanticAnalyzerState* sa, ParserMode mode) {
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

static TypedNode analyzeNode(AST* ast) {
    switch (ast->type) {
        case AST_TOPLEVEL_STMT_LIST:
            analyzeNodes(ast->data.AST_TOPLEVEL_STMT_LIST.statements);
            break;
        case AST_FN_DEFINITION:
            analyzeNodes( ast->data.AST_FN_DEFINITION.params);
            analyzeNode( ast->data.AST_FN_DEFINITION.body);
            break;
        case AST_BODY:
            analyzeNodes( ast->data.AST_BODY.decls);
            break;
        case AST_VAR_DECL: {
            TypedNode t = analyzeNode(ast->data.AST_VAR_DECL.initial);
            ast->data.AST_VAR_DECL.typeSpec->data.AST_TYPE_SPEC.typeInfo = t.type;
            break;
        }
        case AST_PARAM_DECL:
            break;
        case AST_LIT_FLOAT:
            break;
        case AST_LIT_INTEGER: {
            TypedNode t = {
                .ast = ast,
                .type = TYPE_INT
            };

            return t;
        }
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
        case AST_TYPE_SPEC: {
            TypedNode t = {
                .ast = ast,
                .type = ast->data.AST_TYPE_SPEC.typeInfo,
            };

            return t;
        }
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
