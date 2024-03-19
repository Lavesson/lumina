#ifndef LUMINA_IO_H
#define LUMINA_IO_H

#include <stddef.h>
#include <stdbool.h>

typedef struct {
    char* text;
} SourceDefinition;

/**
 * Load a source file
 * @param src The source definition that will contain the loaded source
 * @param path The path to the source file
 * @return true if successful, otherwise false
 */
bool io_loadSource(SourceDefinition* src, char* path);

/**
 * Clear a loaded source file. Basically, free the string containing the source text
 * @param src The source file to clear
 */
void io_clearSource(SourceDefinition* src);

#endif //LUMINA_IO_H
