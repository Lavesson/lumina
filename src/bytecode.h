#ifndef LUMINA_BYTECODE_H
#define LUMINA_BYTECODE_H

#include <stdint.h>

typedef struct {
    uint8_t* ops;
    int count;
    int capacity;
} Bytecode;

void bc_init(Bytecode* bc);
void bc_push(Bytecode* bc, uint8_t byte);
void bc_free(Bytecode* ptr);

#endif //LUMINA_BYTECODE_H
