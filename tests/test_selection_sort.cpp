#include <gtest/gtest.h>
#include "selection_sort.h"
#include <vector>

TEST(SelectionSort, Empty) {
    std::vector<int> a;
    selectionSort(a);
    EXPECT_TRUE(a.empty());
}

TEST(SelectionSort, Single) {
    std::vector<int> a = {42};
    selectionSort(a);
    EXPECT_EQ(a[0], 42);
}

TEST(SelectionSort, Sorted) {
    std::vector<int> a = {1,2,3,4,5};
    selectionSort(a);
    EXPECT_EQ(a, (std::vector<int>{1,2,3,4,5}));
}
