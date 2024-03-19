#include "io.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool io_loadSource(SourceDefinition* src, char* path) {
    FILE* f = fopen(path, "r");

    if (!f) {
        printf("Failed to load source (%s)", path);
        return false;
    }

    fseek(f, 0L, SEEK_END);
    size_t length = ftell(f);
    rewind(f);

    size_t nullTerminatedLength = length + 1;
    src->text = malloc(nullTerminatedLength);
    memset(src->text, 0, nullTerminatedLength);
    fread(src->text, 1, length, f);

    return true;
}

void io_clearSource(SourceDefinition* src) {
    free(src->text);
}
