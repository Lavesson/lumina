#ifndef LUMINA_AST_H
#define LUMINA_AST_H
#include "lexer.h"
#include "typeinfo.h"

typedef struct AST AST;

typedef struct {
    AST** nodes;
    int count;
    int capacity;
} ASTArray;

typedef enum {
    AST_TOPLEVEL_STMT_LIST,
    AST_FN_DEFINITION,
    AST_BODY,
    AST_VAR_DECL,
    AST_PARAM_DECL,
    AST_LIT_FLOAT,
    AST_LIT_INTEGER,
    AST_LIT_STR,
    AST_LIT_BOOL,
    AST_BINARY_EXPR,
    AST_UNARY_EXPR,
    AST_FUNCTION_CALL,
    AST_VAR_EXPR,
    AST_TYPE_SPEC,
    AST_RETURN_STMT,
} AstType;


struct AST {
    AstType type;

    union {
        struct { char* name; ASTArray* params; AST* body; AST* returnType; } AST_FN_DEFINITION;
        struct { ASTArray* statements; } AST_TOPLEVEL_STMT_LIST;
        struct { ASTArray* decls; } AST_BODY;
        struct { char* name; AST* initial; AST* typeSpec; } AST_VAR_DECL;
        struct { char* name; AST* initial; AST* typeSpec; } AST_PARAM_DECL;
        struct { int value; } AST_LIT_INTEGER;
        struct { float value; } AST_LIT_FLOAT;
        struct { char* value; } AST_LIT_STR;
        struct { bool value; } AST_LIT_BOOL;
        struct { enum TokenType op; AST* lh; AST* rh; } AST_BINARY_EXPR;
        struct { enum TokenType op; AST* expr; } AST_UNARY_EXPR;
        struct { AST* callNode; ASTArray* args; } AST_FUNCTION_CALL;
        struct { char* name; } AST_VAR_EXPR;
        struct { enum TypeInfo typeInfo; } AST_TYPE_SPEC;
        struct { AST* expr; AST* typeSpec; } AST_RETURN_STMT;
    } data;
};

/**
 * Create a new AST node
 * @param node The content of the new node
 * @return an allocated pointer containing the node data
 */
AST* ast_new_node(AST node);

/**
 * Recursively frees the memory of an AST
 * @param node the root node of an AST to free
 */
void ast_free_node(AST* node);

/**
 * Create a new dynamic array of AST nodes. The array will grow
 * dynamically by doubling it size at each boundary
 * @return A new (dynamic) AST node array
 */
ASTArray* ast_new_array();

/**
 * Free the memory of an array that was previously allocated using ast_new_array
 *
 * IMPORTANT NOTE: If this is part of an AST, you don't need to call this function
 * as long as you're using ast_free_node to free the AST. In that case, ast_free_node
 * will call this function when necessary, and ast_free_array will recursively call
 * back into ast_free_node for each node in the array
 *
 * @param array The array to free
 */
void ast_free_array(ASTArray* array);

/**
 * Push a new node to a dynamic AST array, potentially growing the array
 * @param array The array to push to
 * @param node The new node to push to the end of the array
 */
void ast_push_node(ASTArray* array, AST* node);

#define AST_NODE(t, ...) \
    ast_new_node((AST) { \
        .type = t, \
        .data = { .t = { __VA_ARGS__ } } })

#endif //LUMINA_AST_H
