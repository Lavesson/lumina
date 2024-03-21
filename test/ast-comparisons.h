#ifndef LUMINA_AST_COMPARISONS_H
#define LUMINA_AST_COMPARISONS_H
#include <vector>

extern "C" {
#include "ast.h"
}

void compareArrays(ASTArray* actual, ASTArray* expected, const char* tag);
void compareNodes(AST* actual, AST* expected);
char* astStr(const char* str);
ASTArray* nodeList(const std::vector<AST*>& nodes);
AST* top(const std::vector<AST*>& rest);
AST* block(const std::vector<AST*>& rest);

#endif //LUMINA_AST_COMPARISONS_H
