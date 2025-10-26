#include <gtest/gtest.h>
#include "binary_insertion_sort.h"
#include <vector>

TEST(BinaryInsertionSort, Empty) {
    std::vector<int> arr;
    binaryInsertionSort(arr);
    EXPECT_TRUE(arr.empty());
}

TEST(BinaryInsertionSort, OneElement) {
    std::vector<int> arr = { 7 };
    binaryInsertionSort(arr);
    EXPECT_EQ(arr[0], 7);
}

TEST(BinaryInsertionSort, ReverseOrder) {
    std::vector<int> arr = { 5,4,3,2,1 };
    binaryInsertionSort(arr);
    EXPECT_EQ(arr, (std::vector<int>{1, 2, 3, 4, 5}));
}
