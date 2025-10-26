#include <gtest/gtest.h>
#include "one_phase_merge_sort.h"
#include <vector>
#include <algorithm>

using external_sort::one_phase_merge_sort;

TEST(OnePhaseMerge, Empty) {
    std::vector<int> v;
    auto out = one_phase_merge_sort<int>(v, 3);
    EXPECT_TRUE(out.empty());
}

TEST(OnePhaseMerge, Single) {
    std::vector<double> v{3.14};
    auto out = one_phase_merge_sort<double>(v, 2);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_DOUBLE_EQ(out[0], 3.14);
}

TEST(OnePhaseMerge, ReverseAndDuplicates) {
    std::vector<int> v{7,6,5,4,3,2,1,0,0};
    auto out = one_phase_merge_sort<int>(v, 4);
    EXPECT_TRUE(std::is_sorted(out.begin(), out.end()));
    EXPECT_EQ(std::count(out.begin(), out.end(), 0), 2);
}
