#pragma once
#include <vector>
#include <functional>

namespace external_sort {

template <typename T, typename Compare = std::less<>>
std::vector<T> one_phase_merge_sort(const std::vector<T>& data, std::size_t mem_run = 64, Compare comp = Compare{});

} 
