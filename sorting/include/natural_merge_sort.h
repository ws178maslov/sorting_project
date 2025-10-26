#pragma once
#include <vector>
#include <functional>

namespace external_sort {

template <typename T, typename Compare = std::less<>>
std::vector<T> natural_merge_sort(const std::vector<T>& data, std::size_t mem_cap = 64, Compare comp = Compare{});

} 
