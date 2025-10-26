#include <gtest/gtest.h>
#include "two_phase_merge_sort.h"
#include <vector>
#include <algorithm>

using external_sort::two_phase_merge_sort;

TEST(TwoPhaseMerge, Empty) {
    std::vector<int> v;
    auto out = two_phase_merge_sort<int>(v, 3);
    EXPECT_TRUE(out.empty());
}

TEST(TwoPhaseMerge, Single) {
    std::vector<double> v{42.5};
    auto out = two_phase_merge_sort<double>(v, 2);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_DOUBLE_EQ(out[0], 42.5);
}

TEST(TwoPhaseMerge, ReverseAndDuplicates) {
    std::vector<int> v{5,4,3,2,1,1,2,3};
    auto out = two_phase_merge_sort<int>(v, 3);
    EXPECT_TRUE(std::is_sorted(out.begin(), out.end()));
    EXPECT_EQ(std::count(out.begin(), out.end(), 1), 2);
}
