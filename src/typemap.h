#ifndef LUMINA_TYPEMAP_H
#define LUMINA_TYPEMAP_H

#include "typeinfo.h"

typedef struct {
    // ...
} TypeMapState;

void typemap_init(TypeMapState* tm);
void typemap_clear(TypeMapState* tm);
void typemap_set(TypeMapState* tm, const char* name, enum TypeInfo typeInfo);
enum TypeInfo typemap_get(TypeMapState* tm, const char* name);

#endif //LUMINA_TYPEMAP_H
