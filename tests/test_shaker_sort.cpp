#include <gtest/gtest.h>
#include "shaker_sort.h"
#include <vector>

TEST(ShakerSort, Empty) {
    std::vector<int> arr;
    shakerSort(arr);
    EXPECT_TRUE(arr.empty());
}

TEST(ShakerSort, OneElement) {
    std::vector<int> arr = { 42 };
    shakerSort(arr);
    EXPECT_EQ(arr[0], 42);
}

TEST(ShakerSort, ReverseOrder) {
    std::vector<int> arr = { 5,4,3,2,1 };
    shakerSort(arr);
    EXPECT_EQ(arr, (std::vector<int>{1, 2, 3, 4, 5}));
}
