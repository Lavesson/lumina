#ifndef LUMINA_VM_H
#define LUMINA_VM_H
#include <stdint.h>
#include "bytecode.h"

typedef struct {
    Bytecode* code;
    uint8_t* pc;
} VMState;

void init_vm(VMState* state);

#endif //LUMINA_VM_H
