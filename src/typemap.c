#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "typemap.h"

#define FNV_32_OFFSET_BASIS ((uint32_t)2166136261)
#define FNV_32_PRIME ((uint32_t)16777619)

// FNV-1a hashing algorithm:
uint32_t hash_str(const char* key) {
    uint32_t hash = FNV_32_OFFSET_BASIS;
    size_t len = strlen(key);

    for (int i = 0; i < len; ++i) {
        hash ^= (uint8_t)key[i];
        hash *= FNV_32_PRIME;
    }

    return hash;
}

static TypeMapping* getInsertionPoint(TypeMapState* tm, const char* key) {
    uint32_t hash = hash_str(key);
    uint32_t index = hash % tm->capacity;
    return NULL;
}

void typemap_set(TypeMapState* tm, const char* key, enum TypeInfo value) {
    TypeMapping* mapping = getInsertionPoint(tm, key);
    bool newKey = mapping->key == NULL;

    if (newKey) {
        tm->count++;
    }


    // TODO: Continue here
}

enum TypeInfo typemap_get(TypeMapState* tm, const char* name) {
    // TODO: implement
    return TYPE_UNDEDUCED;
}

void typemap_init(TypeMapState* tm) {
    tm->count = 0;
    tm->capacity = 0;
    tm->entries = NULL;
}

void typemap_clear(TypeMapState* tm) {
    free(tm->entries);
    tm->count = 0;
    tm->capacity = 0;
    tm->entries = NULL;
}
