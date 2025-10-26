#include <gtest/gtest.h>
#include "insertion_sort.h"
#include <vector>

TEST(InsertionSort, Empty) {
    std::vector<int> a;
    insertionSort(a);
    EXPECT_TRUE(a.empty());
}

TEST(InsertionSort, Single) {
    std::vector<int> a = {7};
    insertionSort(a);
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a[0], 7);
}

TEST(InsertionSort, Reverse) {
    std::vector<int> a = {5,4,3,2,1};
    insertionSort(a);
    EXPECT_EQ(a, (std::vector<int>{1,2,3,4,5}));
}
