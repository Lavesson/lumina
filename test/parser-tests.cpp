#include <gtest/gtest.h>

extern "C" {
#include "ast.h"
#include "parser.h"
#include "debug.h"
}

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

void compareArrays(ASTArray* actual, ASTArray* expected, const char* tag);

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
            ASSERT_EQ(a.typeInfo, e.typeInfo) << "AST_VAR_DECL: Names differ";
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

void expectTree(const char* source, AST* expected) {
    // Parse the source code:
    ParserState ps;
    p_parse(source, &ps, PARSER_MODE_DEFAULT);

    // Compare the two trees
    compareNodes(ps.ast, expected);

    // Parser cleanup:
    p_clearParserState(&ps);

    // Free the expected tree
    ast_free_node(expected);
}

TEST(ParserTests, FunctionDefinitions) {
    expectTree("fn main() {}", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("main"),
           nodeList({}),
           block({})
       )
    }));
}

TEST(ParserTests, FunctionWithSimpleDeclarationInBody) {
    expectTree(R"(
fn main() {
    let x;
})", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("main"),
           nodeList({}),
           block({
               AST_NODE(AST_VAR_DECL, astStr("x"), nullptr, AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED))
           })
       )
    }));
}

TEST(ParserTests, FunctionWithDeclarationAndInitializerInBody) {
    expectTree(R"(
fn main() {
    let x = 2;
})", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("main"),
           nodeList({}),
           block({
               AST_NODE(AST_VAR_DECL, astStr("x"),
                    AST_NODE(AST_LIT_INTEGER, 2), AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED))
           })
       )
    }));
}

TEST(ParserTests, CalculatedVarInitializer) {
    expectTree(R"(
fn main() {
    let x = 1 + 2 * 3;
})", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("main"),
           nodeList({}),
           block({
               AST_NODE(AST_VAR_DECL, astStr("x"),
                    AST_NODE(AST_BINARY_EXPR, TOK_PLUS,
                         AST_NODE(AST_LIT_INTEGER, 1),
                         AST_NODE(AST_BINARY_EXPR, TOK_MULT,
                              AST_NODE(AST_LIT_INTEGER, 2),
                              AST_NODE(AST_LIT_INTEGER, 3))),
                              AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED))
           })
       )
    }));
}

TEST(ParserTests, FunctionCallsWithoutArgs) {
    expectTree(R"(
fn main() {
    myFunc();
})", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("main"),
           nodeList({}),
           block({
               AST_NODE(AST_FUNCTION_CALL,
                    AST_NODE(AST_VAR_EXPR, astStr("myFunc")),
                    nodeList({}))
           })
       )
    }));
}

TEST(ParserTests, FunctionCallsWithArgs) {
    expectTree(R"(
fn main() {
    myFunc(1, 2.0, "arg", x, y());
})", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("main"),
           nodeList({}),
           block({
               AST_NODE(AST_FUNCTION_CALL,
                    AST_NODE(AST_VAR_EXPR, astStr("myFunc")),
                    nodeList({
                        AST_NODE(AST_LIT_INTEGER, 1),
                        AST_NODE(AST_LIT_FLOAT, 2.0f),
                        AST_NODE(AST_LIT_STR, astStr("arg")),
                        AST_NODE(AST_VAR_EXPR, astStr("x")),
                        AST_NODE(AST_FUNCTION_CALL,
                            AST_NODE(AST_VAR_EXPR, astStr("y")), nodeList({})),
                    }))
           })
       )
    }));
}

TEST(ParserTests, FunctionDefinitionsWithParams) {
    expectTree(R"(fn myFunc(x: string, y: int) {})", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("myFunc"),
           nodeList({
               AST_NODE(AST_PARAM_DECL, astStr("x"), nullptr, AST_NODE(AST_TYPE_SPEC, TYPE_STRING)),
               AST_NODE(AST_PARAM_DECL, astStr("y"), nullptr, AST_NODE(AST_TYPE_SPEC, TYPE_INT)),
           }),
           block({})
       )
    }));
}

TEST(ParserTests, VariableDeclarationsWithParams) {
    expectTree(R"(fn myFunc() { let x: int = 2; })", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("myFunc"),
           nodeList({}),
           block({
               AST_NODE(AST_VAR_DECL, astStr("x"), AST_NODE(AST_LIT_INTEGER, 2), AST_NODE(AST_TYPE_SPEC, TYPE_INT))
           })
       )
    }));
}

// TODO: Write a test, making sure we can have type specifiers on ordinary var declarations too