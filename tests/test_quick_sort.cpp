#include <gtest/gtest.h>
#include "quick_sort.h"
#include <vector>
#include <algorithm>
#include <functional>

TEST(QuickSort, Empty) {
    std::vector<int> v;
    quickSort(v);
    EXPECT_TRUE(v.empty());
}

TEST(QuickSort, Single) {
    std::vector<double> v{3.14};
    quickSort(v);
    ASSERT_EQ(v.size(), 1u);
    EXPECT_DOUBLE_EQ(v[0], 3.14);
}

TEST(QuickSort, ReverseAndSorted) {
    std::vector<int> rev{7,6,5,4,3,2,1};
    quickSort(rev);
    EXPECT_TRUE(std::is_sorted(rev.begin(), rev.end()));

    std::vector<int> sorted{1,2,3,4,5,6,7};
    quickSort(sorted);
    EXPECT_TRUE(std::is_sorted(sorted.begin(), sorted.end()));
}

TEST(QuickSort, DuplicatesAndNegatives) {
    std::vector<int> v{3,-1,2,3,-1,0,2};
    quickSort(v);
    EXPECT_TRUE(std::is_sorted(v.begin(), v.end()));
}
