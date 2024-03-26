#include <gtest/gtest.h>

extern "C" {
#include "typemap.h"
}

TEST(TypemapTests, CanInsertValue) {
    TypeMapState state;
    typemap_init(&state);
}