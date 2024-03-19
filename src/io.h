#ifndef LUMINA_IO_H
#define LUMINA_IO_H

#include <stddef.h>
#include <stdbool.h>

typedef struct {
    char* text;
} SourceDefinition;

bool io_loadSource(SourceDefinition* src, char* path);

#endif //LUMINA_IO_H
