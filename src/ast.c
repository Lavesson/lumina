#include <malloc.h>
#include <stdlib.h>
#include "ast.h"

AST* ast_new_node(AST node) {
    AST* astPtr = malloc(sizeof(AST));
    if (astPtr) { *astPtr = node; }
    return astPtr;
}

void ast_free_node(AST* node) {
    if (node == NULL) {
        return;
    }

    switch (node->type) {
        case AST_TOPLEVEL_STMT_LIST:
            for (int i = 0; i < node->data.AST_TOPLEVEL_STMT_LIST.statements->count; ++i) {
                ast_free_node(node->data.AST_TOPLEVEL_STMT_LIST.statements->nodes[i]);
            }

            free(node);
            break;

        case AST_FN_DEFINITION:
            free(node->data.AST_FN_DEFINITION.name);
            ast_free_node(node->data.AST_FN_DEFINITION.body);
            free(node);
            break;

        case AST_BODY:
            ast_free_array(node->data.AST_BODY.decls);
            free(node);
            break;

        case AST_VAR_DECL:
            free(node->data.AST_VAR_DECL.name);
            ast_free_node(node->data.AST_VAR_DECL.initial);
            free(node);
            break;

        case AST_BINARY_EXPR:
            ast_free_node(node->data.AST_BINARY_EXPR.lh);
            ast_free_node(node->data.AST_BINARY_EXPR.rh);
            free(node);
            break;

        case AST_UNARY_EXPR:
            ast_free_node(node->data.AST_UNARY_EXPR.expr);
            free(node);
            break;

        case AST_LIT_STR:
            free(node->data.AST_LIT_STR.value);
            free(node);
            break;

        case AST_FUNCTION_CALL:
            ast_free_array(node->data.AST_FUNCTION_CALL.args);
            ast_free_node(node->data.AST_FUNCTION_CALL.callNode);
            free(node);
            break;

        case AST_VAR_EXPR:
            free(node->data.AST_VAR_EXPR.name);
            free(node);
            break;

        case AST_RETURN_STMT:
            ast_free_node(node->data.AST_RETURN_STMT.expr);
            break;

        // Simple cases where all we need to do is free the node itself:
        case AST_LIT_BOOL:
        case AST_LIT_FLOAT:
        case AST_LIT_INTEGER:
            free(node);
            break;



        // In case we forget to add anything to the switch, hopefully this will catch it:
        default: {
            printf("Could not free AST node from memory");
            exit(1);
        }
    }
}

ASTArray* ast_new_array() {
    ASTArray* result = malloc(sizeof(ASTArray));
    result->capacity = 0;
    result->count = 0;
    result->nodes = NULL;
    return result;
}

void ast_free_array(ASTArray* array) {
    for (int i = 0; i < array->count; ++i) {
        ast_free_node(array->nodes[i]);
    }

    free(array);
    array = NULL;
}

void ast_push_node(ASTArray* array, AST* node) {
    const int MIN_CAPACITY = 8;

    if (array->capacity < array->count + 1) {
        array->capacity = array->capacity < MIN_CAPACITY
                          ? MIN_CAPACITY
                          : array->capacity * 2;

        AST** newNodeSpace = realloc(array->nodes, sizeof(AST*) * array->capacity);
        if (newNodeSpace) {
            array->nodes = newNodeSpace;
        } else {
            printf("Out of memory");
            exit(1);
        }
    }

    array->nodes[array->count++] = node;
}
