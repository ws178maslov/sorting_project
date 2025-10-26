#include <gtest/gtest.h>
#include "optimized_bubble_sort.h"
#include <vector>

TEST(OptBubbleSort, Empty) {
    std::vector<int> a;
    optimizedBubbleSort(a);
    EXPECT_TRUE(a.empty());
}

TEST(OptBubbleSort, Single) {
    std::vector<int> a = {0};
    optimizedBubbleSort(a);
    EXPECT_EQ(a[0], 0);
}

TEST(OptBubbleSort, NearlySorted) {
    std::vector<int> a = {1,2,4,3,5};
    optimizedBubbleSort(a);
    EXPECT_EQ(a, (std::vector<int>{1,2,3,4,5}));
}
