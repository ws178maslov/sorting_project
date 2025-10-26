#include <gtest/gtest.h>
#include "exchange_sort.h"
#include <vector>

TEST(ExchangeSort, Empty) {
    std::vector<int> a;
    exchangeSort(a);
    EXPECT_TRUE(a.empty());
}

TEST(ExchangeSort, Single) {
    std::vector<int> a = {100};
    exchangeSort(a);
    EXPECT_EQ(a[0], 100);
}

TEST(ExchangeSort, Random) {
    std::vector<int> a = {3,1,4,5,2};
    exchangeSort(a);
    EXPECT_EQ(a, (std::vector<int>{1,2,3,4,5}));
}
