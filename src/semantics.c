#include <stdio.h>
#include <stdlib.h>
#include "semantics.h"

static TypedNode analyzeNode(SemanticAnalyzerState* sa, AST *ast);
static void analyzeNodes(SemanticAnalyzerState* sa, ASTArray* array);

void sem_analyze(const char* src, SemanticAnalyzerState* sa, ParserMode mode) {
    p_parse(src, &sa->ps, mode);

    // TODO: Should probably not be a "parser mode" anymore
    if (mode == PARSER_MODE_DEFAULT) {
        analyzeNode(sa, sa->ps.ast);
    }
}

void sem_initAnalyzer(SemanticAnalyzerState* sa) {
    p_initParser(&sa->ps);
    typemap_init(&sa->typeEnv);
}

void sem_clearAnalyzerState(SemanticAnalyzerState* sa) {
    typemap_clear(&sa->typeEnv);
    p_clearParserState(&sa->ps);
}

static TypedNode analyzeNode(SemanticAnalyzerState* sa, AST* ast) {
    switch (ast->type) {
        case AST_TOPLEVEL_STMT_LIST:
            analyzeNodes(sa, ast->data.AST_TOPLEVEL_STMT_LIST.statements);
            break;
        case AST_FN_DEFINITION:
            analyzeNodes(sa, ast->data.AST_FN_DEFINITION.params);
            analyzeNode(sa, ast->data.AST_FN_DEFINITION.body);
            break;
        case AST_BODY:
            analyzeNodes(sa, ast->data.AST_BODY.decls);
            break;
        case AST_VAR_DECL: {
            TypedNode t = analyzeNode(sa, ast->data.AST_VAR_DECL.initial);
            typemap_set(&sa->typeEnv, ast->data.AST_VAR_DECL.name, t.type);
            ast->data.AST_VAR_DECL.typeSpec->data.AST_TYPE_SPEC.typeInfo = t.type;
            break;
        }
        case AST_PARAM_DECL:
            break;
        case AST_LIT_FLOAT:
            TypedNode litFloat = {
                .ast = ast,
                .type = TYPE_FLOAT
            };

            return litFloat;
        case AST_LIT_INTEGER: {
            TypedNode litInt = {
                .ast = ast,
                .type = TYPE_INT
            };

            return litInt;
        }
        case AST_LIT_STR:
            break;
        case AST_LIT_BOOL:
            TypedNode litBool = {
                .ast = ast,
                .type = TYPE_BOOL,
            };

            return litBool;
        case AST_BINARY_EXPR:
            TypedNode binaryExprBool = {
                .ast = ast,
                .type = TYPE_BOOL,
            };

            return binaryExprBool;
        case AST_UNARY_EXPR:
            TypedNode unaryExprBool = {
                .ast = ast,
                .type = TYPE_BOOL,
            };

            return unaryExprBool;
        case AST_FUNCTION_CALL:
            break;
        case AST_VAR_EXPR: {
            enum TypeInfo type;
            typemap_get(&sa->typeEnv, ast->data.AST_VAR_DECL.name, &type);

            TypedNode t = {
                .ast = ast,
                .type = type,
            };

            return t;
        }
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

static void analyzeNodes(SemanticAnalyzerState* sa, ASTArray* array) {
    for (int i = 0; i < array->count; ++i) {
        analyzeNode(sa, array->nodes[i]);
    }
}
