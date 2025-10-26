#include <gtest/gtest.h>
#include "natural_merge_sort.h"
#include <vector>
#include <algorithm>

using external_sort::natural_merge_sort;

TEST(NaturalMerge, Empty) {
    std::vector<int> v;
    auto out = natural_merge_sort<int>(v, 64);
    EXPECT_TRUE(out.empty());
}

TEST(NaturalMerge, Single) {
    std::vector<double> v{9.81};
    auto out = natural_merge_sort<double>(v, 64);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_DOUBLE_EQ(out[0], 9.81);
}

TEST(NaturalMerge, AlreadyHasNaturalRuns) {
    std::vector<int> v{1,2,3,  2,3,4,  0,  5,6};
    auto out = natural_merge_sort<int>(v, 64);
    EXPECT_TRUE(std::is_sorted(out.begin(), out.end()));
}
