#include <gtest/gtest.h>
#include "ast-comparisons.h"

extern "C" {
#include "semantics.h"
}

static void expectTree(const char* source, AST* expected) {
    // Parse and analyze the code:
    SemanticAnalyzerState sa;
    sem_initAnalyzer(&sa);

    sem_analyze(source, &sa, PARSER_MODE_DEFAULT);

    // Compare the two trees
    compareNodes(sa.ps.ast, expected);

    // Parser cleanup:
    sem_clearAnalyzerState(&sa);

    // Free the expected tree
    ast_free_node(expected);
}


TEST(SemanticAnalysisTests, DoesTypeDeductionOnAssignment) {
    expectTree(R"(fn myFunc() { let x = 2; })", top({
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

TEST(SemanticAnalysisTests, DoesTypeDeductionOnVariableAssignments) {
    expectTree(R"(
fn myFunc() {
    let x = 2;
    let y = x;
})", top({
       AST_NODE(
           AST_FN_DEFINITION,
           astStr("myFunc"),
           nodeList({}),
           block({
               AST_NODE(
                   AST_VAR_DECL, astStr("x"),
                   AST_NODE(AST_LIT_INTEGER, 2),
                   AST_NODE(AST_TYPE_SPEC, TYPE_INT)),
               AST_NODE(
                   AST_VAR_DECL, astStr("y"),
                   AST_NODE(AST_VAR_EXPR, astStr("x")),
                   AST_NODE(AST_TYPE_SPEC, TYPE_INT))
           })
       )
    }));
}