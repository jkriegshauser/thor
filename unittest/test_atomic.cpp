#include "gtest/gtest.h"

#include "../atomic_integer.h"

TEST(atomic, test_initial)
{
    typedef soetl::atomic_integer<int> atomic_int;
    atomic_int i;
    EXPECT_TRUE(i == 0);
    EXPECT_TRUE(0 == i);
    EXPECT_FALSE(i < 0);
    EXPECT_TRUE(i <= 0);
    EXPECT_TRUE(i >= 0);
    EXPECT_FALSE(i > 0);
    EXPECT_FALSE(i != 0);
    EXPECT_FALSE(0 != i);
    EXPECT_FALSE(0 > i);
    EXPECT_FALSE(0 < i);
    EXPECT_TRUE(0 >= i);
    EXPECT_TRUE(0 <= i);

    EXPECT_TRUE(++i == 1);
    EXPECT_TRUE(i++ == 1);
    EXPECT_TRUE(i == 2);
    i = 3;
    EXPECT_TRUE(i == 3);
    EXPECT_TRUE(--i == 2);
    EXPECT_TRUE(i-- == 2);
    EXPECT_TRUE(i == 1);
    atomic_int i2(4);
    atomic_int i3(i2);
    EXPECT_TRUE(i3 == 4);
    i = 4;
    EXPECT_TRUE(i == 4);
    i.set(5);
    EXPECT_TRUE(i == 5);
    EXPECT_TRUE(i.get() == 5);
    EXPECT_TRUE(i.exchange(10) == 5);
    EXPECT_TRUE(i == 10);
    EXPECT_TRUE(i.compare_exchange(5, 5) == 10);
    EXPECT_TRUE(i == 10);
    EXPECT_TRUE(i.compare_exchange(5, 10) == 10);
    EXPECT_TRUE(i == 5);
}

// TODO: Thread test