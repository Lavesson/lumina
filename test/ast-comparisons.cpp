#include <cstdlib>
#include "ast-comparisons.h"
#include <gtest/gtest.h>

// Since strings are allocated dynamically in the AST and
// cleaned up on exit, we need to do the same here, to avoid
// trying to delete stack-allocated resources:
char* astStr(const char* str) {
    const auto size = sizeof(char)*strlen(str) + 1;
    char* mem = (char*)malloc(size);
    memset(mem, 0, size);
    strcpy(mem, str);
    return mem;
}

void compareNodes(AST* actual, AST* expected) {
    if (actual == nullptr && expected == nullptr) {
        return;
    }

    if (actual->type != expected->type) {
        FAIL() << "AST node types differ";
    }

    switch (actual->type) {
        case AST_TOPLEVEL_STMT_LIST: {
            auto a = actual->data.AST_TOPLEVEL_STMT_LIST.statements;
            auto e = expected->data.AST_TOPLEVEL_STMT_LIST.statements;
            compareArrays(a, e, "AST_TOPLEVEL_STMT_LIST");
            break;
        }
        case AST_FN_DEFINITION: {
            auto a = actual->data.AST_FN_DEFINITION;
            auto e = expected->data.AST_FN_DEFINITION;
            EXPECT_STREQ(a.name, e.name) << "AST_FN_DEFINITION: Names differ";
            compareArrays(a.params, e.params, "AST_FN_DEFINITION");
            compareNodes(a.body, e.body);
            compareNodes(a.returnType, e.returnType);
            break;
        }
        case AST_BODY: {
            auto a = actual->data.AST_BODY.decls;
            auto e = expected->data.AST_BODY.decls;
            compareArrays(a ,e, "AST_BODY");
            break;
        }
        case AST_VAR_DECL: {
            auto a = actual->data.AST_VAR_DECL;
            auto e = expected->data.AST_VAR_DECL;
            ASSERT_STREQ(a.name, e.name) << "AST_VAR_DECL: Names differ";
            compareNodes(a.typeSpec, e.typeSpec);
            compareNodes(a.initial, e.initial);
            break;
        }
        case AST_TYPE_SPEC: {
            auto a = actual->data.AST_TYPE_SPEC;
            auto e = expected->data.AST_TYPE_SPEC;
            ASSERT_EQ(a.typeInfo, e.typeInfo) << "AST_TYPE_SPEC: Types differ";
            break;
        }
        case AST_LIT_FLOAT: {
            auto a = actual->data.AST_LIT_FLOAT;
            auto e = expected->data.AST_LIT_FLOAT;
            ASSERT_EQ(a.value, e.value) << "AST_LIT_FLOAT: Values differ";
            break;
        }
        case AST_LIT_INTEGER: {
            auto a = actual->data.AST_LIT_INTEGER;
            auto e = expected->data.AST_LIT_INTEGER;
            ASSERT_EQ(a.value, e.value) << "AST_LIT_INTEGER: Values differ";
            break;
        }
        case AST_LIT_STR: {
            auto a = actual->data.AST_LIT_STR;
            auto e = expected->data.AST_LIT_STR;
            ASSERT_STREQ(a.value, e.value) << "AST_LIT_STR: Values differ";
            break;
        }
        case AST_LIT_BOOL: {
            auto a = actual->data.AST_LIT_BOOL;
            auto e = expected->data.AST_LIT_BOOL;
            ASSERT_TRUE(a.value == e.value) << "AST_LIT_BOOL: Values differ";
            break;
        }
        case AST_BINARY_EXPR: {
            auto a = actual->data.AST_BINARY_EXPR;
            auto e = expected->data.AST_BINARY_EXPR;
            ASSERT_EQ(a.op, e.op) << "AST_BINARY_EXPR: Operator differs";
            compareNodes(a.lh, e.lh);
            compareNodes(a.rh, e.rh);
            break;
        }
        case AST_UNARY_EXPR: {
            auto a = actual->data.AST_UNARY_EXPR;
            auto e = expected->data.AST_UNARY_EXPR;
            ASSERT_EQ(a.op, e.op) << "AST_UNARY_EXPR: Operator differs";
            compareNodes(a.expr, e.expr);
            break;
        }
        case AST_FUNCTION_CALL: {
            auto a = actual->data.AST_FUNCTION_CALL;
            auto e = expected->data.AST_FUNCTION_CALL;
            compareNodes(a.callNode, e.callNode);
            compareArrays(a.args, e.args, "AST_FUNCTION_CALL");
            break;
        }
        case AST_VAR_EXPR: {
            auto a = actual->data.AST_VAR_EXPR;
            auto e = expected->data.AST_VAR_EXPR;
            ASSERT_STREQ(a.name, e.name);
            break;
        }
        case AST_PARAM_DECL: {
            auto a = actual->data.AST_PARAM_DECL;
            auto e = expected->data.AST_PARAM_DECL;
            ASSERT_STREQ(a.name, e.name);
            compareNodes(a.typeSpec, e.typeSpec);
            compareNodes(a.initial, e.initial);
            break;
        }
        case AST_RETURN_STMT: {
            auto a = actual->data.AST_RETURN_STMT;
            auto e = expected->data.AST_RETURN_STMT;
            compareNodes(a.typeSpec, e.typeSpec);
            compareNodes(a.expr, e.expr);
            break;
        }
        default:
            FAIL() << "Missing type in compareNodes";
    }
}

void compareArrays(ASTArray* actual, ASTArray* expected, const char* tag) {
    EXPECT_EQ(actual->count, expected->count) << tag << ": " << "Arrays differ in length";

    for (int i = 0; i < actual->count; ++i) {
        compareNodes(actual->nodes[i], expected->nodes[i]);
    }
}

// Helper to turn a C++ vector into an ASTArray
ASTArray* nodeList(const std::vector<AST*>& nodes) {
    auto array = ast_new_array();

    for (const auto node: nodes) {
        ast_push_node(array, node);
    }

    return array;
}

// Helper to wrap a list of AST nodes in a top level statement list,
// in order to make hand-rolled ASTs in the tests a bit easier to read
AST* top(const std::vector<AST*>& rest) {
    return AST_NODE(AST_TOPLEVEL_STMT_LIST, nodeList(rest));
}

// Corresponding helper for blocks
AST* block(const std::vector<AST*>& rest) {
    return AST_NODE(AST_BODY, nodeList(rest));
}
