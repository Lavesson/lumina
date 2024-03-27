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

static uint32_t bucket_index(const char* key) {
    return hash_str(key) % TYPEMAP_SIZE;
}

static Bucket* new_bucket(const char* key, enum TypeInfo value, Bucket* next) {
    Bucket* b = malloc(sizeof(Bucket));
    b->key = key;
    b->value = value;
    b->next = next;

    return b;
}

void typemap_set(TypeMapState* tm, const char* key, enum TypeInfo value) {
    uint32_t idx = bucket_index(key);
    tm->buckets[idx] = new_bucket(key, value, tm->buckets[idx]);
}

bool typemap_get(TypeMapState* tm, const char* key, enum TypeInfo* result) {
    uint32_t idx = bucket_index(key);

    Bucket* b;

    for (b = tm->buckets[idx]; b; b = b->next) {
        if (strcmp(b->key, key) == 0) {
            *result = b->value;
            return true;
        }
    }

    return false;
}

void typemap_init(TypeMapState* tm) {
    for (int i = 0; i < TYPEMAP_SIZE; ++i) {
        tm->buckets[i] = NULL;
    }
}

void typemap_clear(TypeMapState* tm) {
    for (int i = 0; i < TYPEMAP_SIZE; ++i) {
        free(tm->buckets[i]);
        tm->buckets[i] = NULL;
    }
}

void typemap_pop(TypeMapState* tm, const char* key) {
    uint32_t idx = bucket_index(key);
    Bucket* deadNode = tm->buckets[idx];
    free(deadNode);
    tm->buckets[idx] = tm->buckets[idx]->next;
}

