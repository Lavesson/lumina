#ifndef LUMINA_TYPEMAP_H
#define LUMINA_TYPEMAP_H

#include "typeinfo.h"
#define TYPEMAP_SIZE 100

typedef struct Bucket Bucket;

struct Bucket {
    const char* key;
    enum TypeInfo value;
    Bucket* next;
};

typedef struct {
    Bucket* buckets[TYPEMAP_SIZE];
} TypeMapState;

void typemap_init(TypeMapState* tm);
void typemap_clear(TypeMapState* tm);
void typemap_set(TypeMapState* tm, const char* key, enum TypeInfo value);
bool typemap_get(TypeMapState* tm, const char* key, enum TypeInfo* result);
void typemap_pop(TypeMapState* tm, const char* key);

#endif //LUMINA_TYPEMAP_H
