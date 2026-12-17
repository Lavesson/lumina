#include <gtest/gtest.h>
#include "ast-comparisons.h"

extern "C" {
#include "parser.h"
#include "debug.h"
}

static void expectTree(const char* source, AST* expected) {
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
           block({}),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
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
           }),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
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
           }),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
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
           }),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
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
           }),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
       )
    }));
}

TEST(ParserTests, FunctionsDefinitionsWithReturnStatements) {
    expectTree(R"(
fn get_num() {
    return 1.0;
})", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("get_num"),
           nodeList({}),
           block({
               AST_NODE(AST_RETURN_STMT, AST_NODE(AST_LIT_FLOAT, 1.0f), AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED) )
           }),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
       )
    }));
}

TEST(ParserTests, FunctionsDefinitionsWithTypeHints) {
    expectTree(R"(
fn get_num() -> float {
    return 1.0;
})", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("get_num"),
           nodeList({}),
           block({
               AST_NODE(AST_RETURN_STMT, AST_NODE(AST_LIT_FLOAT, 1.0f), AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED) )
           }),
           AST_NODE(AST_TYPE_SPEC, TYPE_FLOAT)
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
           }),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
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
           block({}),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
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
           }),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
       )
    }));
}

TEST(ParserTests, assignmentFromOtherVar) {
    expectTree(R"(fn myFunc() { let x = y; })", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("myFunc"),
           nodeList({}),
           block({
               AST_NODE(AST_VAR_DECL, astStr("x"), AST_NODE(AST_VAR_EXPR, astStr("y")), AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)),
           }),
           AST_NODE(AST_TYPE_SPEC, TYPE_UNDEDUCED)
       )
    }));
}

// TODO: Write a test, making sure we can have type specifiers on ordinary var declarations too