#include <stdbool.h>
#include <stdlib.h>
#include "scanner.h"

int main() {
    loadSource("../test-files/first.lum");

    while (true) {
        Token next = readToken();

        printToken(next);

        if (next.type == TOK_ERROR) {
            exit(1);
        }

        if (next.type == TOK_END) {
            break;
        }
    }

    return 0;
}
