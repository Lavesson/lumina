#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "bytecode.h"

void bc_init(Bytecode* bc) {
    bc->capacity = 0;
    bc->count = 0;
    bc->ops = NULL;
}

void bc_push(Bytecode* bc, uint8_t byte) {
    const int MIN_CAPACITY = 8;

    if (bc->capacity < bc->count + 1) {
        bc->capacity = bc->capacity < MIN_CAPACITY
                          ? MIN_CAPACITY
                          : bc->capacity * 2;

        uint8_t* opsSpace = realloc(bc->ops, sizeof(uint8_t) * bc->capacity);

        if (opsSpace) {
            bc->ops = opsSpace;
        } else {
            printf("Out of memory");
            exit(1);
        }
    }

    bc->ops[bc->count++] = byte;
}

void bc_free(Bytecode* bc) {
    free(bc->ops);
}
