#include <gtest/gtest.h>

extern "C" {
#include "typemap.h"
}

TEST(TypemapTests, CanCheckIfValueExists) {
    TypeMapState state;
    typemap_init(&state);
    typemap_set(&state, "my-value", TYPE_BOOL);

    TypeInfo t;
    ASSERT_TRUE(typemap_get(&state, "my-value", &t));
    typemap_clear(&state);
}

TEST(TypemapTests, ReturnsCorrectValue) {
    TypeMapState state;
    typemap_init(&state);
    typemap_set(&state, "my-value", TYPE_BOOL);

    TypeInfo t;
    typemap_get(&state, "my-value", &t);
    ASSERT_EQ(t, TYPE_BOOL);
    typemap_clear(&state);
}

TEST(TypemapTests, CanScopeKey) {
    TypeMapState state;
    typemap_init(&state);
    typemap_set(&state, "my-value", TYPE_BOOL);
    typemap_set(&state, "my-value", TYPE_FLOAT);

    TypeInfo t;
    typemap_get(&state, "my-value", &t);
    ASSERT_EQ(t, TYPE_FLOAT);
    typemap_clear(&state);
}

TEST(TypemapTests, CanPopScopedKey) {
    TypeMapState state;
    typemap_init(&state);
    typemap_set(&state, "my-value", TYPE_BOOL);
    typemap_set(&state, "my-value", TYPE_FLOAT);
    typemap_pop(&state, "my-value");

    TypeInfo t;
    typemap_get(&state, "my-value", &t);
    ASSERT_EQ(t, TYPE_BOOL);
    typemap_clear(&state);
}