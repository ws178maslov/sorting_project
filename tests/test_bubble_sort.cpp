#include <gtest/gtest.h>
#include "bubble_sort.h"
#include <vector>

TEST(BubbleSort, Empty) {
    std::vector<int> a;
    bubbleSort(a);
    EXPECT_TRUE(a.empty());
}

TEST(BubbleSort, Single) {
    std::vector<int> a = {-1};
    bubbleSort(a);
    EXPECT_EQ(a[0], -1);
}

TEST(BubbleSort, Reverse) {
    std::vector<int> a = {9,7,5,3,1};
    bubbleSort(a);
    EXPECT_EQ(a, (std::vector<int>{1,3,5,7,9}));
}
