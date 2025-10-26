#include <gtest/gtest.h>
#include "shell_sort.h"
#include <vector>
#include <algorithm>

TEST(ShellSort, Empty) {
    std::vector<int> v;
    shellSort(v);
    EXPECT_TRUE(v.empty());
}

TEST(ShellSort, Single) {
    std::vector<double> v{42.0};
    shellSort(v);
    ASSERT_EQ(v.size(), 1u);
    EXPECT_DOUBLE_EQ(v[0], 42.0);
}

TEST(ShellSort, ReverseAndSorted) {
    std::vector<int> rev{5,4,3,2,1};
    shellSort(rev);
    EXPECT_TRUE(std::is_sorted(rev.begin(), rev.end()));

    std::vector<int> sorted{1,2,3,4,5};
    shellSort(sorted);
    EXPECT_TRUE(std::is_sorted(sorted.begin(), sorted.end()));
}

TEST(ShellSort, DuplicatesAndNegatives) {
    std::vector<int> v{3,-1,2,3,-1,0,2};
    shellSort(v);
    EXPECT_TRUE(std::is_sorted(v.begin(), v.end()));
}
