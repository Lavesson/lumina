#include "parser.h"

int main() {
    ParserState ps;
    p_initializeState(&ps);
    p_parse("../test-files/main.lum", &ps);
    return 0;
}
