#include <gtest/gtest.h>

extern "C"
{
    #include "add.h"
}

TEST(AddTests, ExampleTest)
{
    EXPECT_EQ(example_add(1u, 2u), 3u);
}

