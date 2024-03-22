#ifndef LUMINA_SEMANTICS_H
#define LUMINA_SEMANTICS_H

#include "ast.h"
#include "parser.h"

typedef struct {
    ParserState ps;
} SemanticAnalyzerState;

typedef struct {
    AST* ast;
    enum TypeInfo type;
} TypedNode;

void sem_initAnalyzer(SemanticAnalyzerState* sa);
void sem_clearAnalyzerState(SemanticAnalyzerState* sa);
void sem_analyze(const char* src, SemanticAnalyzerState* sa, ParserMode mode);

#endif //LUMINA_SEMANTICS_H
