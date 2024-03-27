#include <stdio.h>
#include <stdlib.h>
#include "bytecode.h"
#include "vm.h"
#include "opcodes.h"
#include "debug.h"

int main(int argc, char* argv[]) {
//    if (argc == 1) {
//        printf("Lumina Runtime\n");
//        printf("Usage: \n");
//        printf(" lum file.lb\n");
//        return 1;
//    }

    Bytecode bc;
    bc_init(&bc);
    bc_push(&bc, OPCODE_HALT);
    debug_dasm(&bc);
    bc_free(&bc);

    return 0;
}

