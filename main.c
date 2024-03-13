#include <stdbool.h>
#include "scanner.h"

int main() {
    loadSource("../test-files/first.lum");

    while (true) {
        Token next = readToken();
        printToken(next);

        if (next.type == TOK_END) {
            break;
        }
    }

    return 0;
}
