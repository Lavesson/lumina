#include <malloc.h>
#include "ast.h"

AST* p_new_ast(AST node) {
    AST* astPtr = malloc(sizeof(AST));
    if (astPtr) { *astPtr = node; }
    return astPtr;
}

void p_free_ast(AST* tree) {
    // TODO: Free memory
}

ASTArray* new_ast_array() {
    ASTArray* result = malloc(sizeof(ASTArray));
    result->capacity = 0;
    result->count = 0;
    result->nodes = NULL;
    return result;
}

void free_ast_array(ASTArray* array) {
    // TODO: Free memory
}
