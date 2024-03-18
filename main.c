#include "parser.h"
#include "debug.h"

int main() {
    ParserState ps;
    p_initializeState(&ps);
    p_parse("../test-files/comparison.lum", &ps);
    debug_printAst(ps.ast);

    return 0;
}
