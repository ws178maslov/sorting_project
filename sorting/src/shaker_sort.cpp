#include "shaker_sort.h"
#include <algorithm>

template <typename T>
void shakerSort(std::vector<T>& arr) {
    if (arr.empty()) return;

    size_t left = 0;
    size_t right = arr.size() - 1;
    bool swapped = true;

    while (swapped) {
        swapped = false;
        for (size_t i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
        --right;
        swapped = false;
        for (size_t i = right; i > left; --i) {
            if (arr[i - 1] > arr[i]) {
                std::swap(arr[i - 1], arr[i]);
                swapped = true;
            }
        }
        ++left;
    }
}

template void shakerSort<int>(std::vector<int>&);
template void shakerSort<double>(std::vector<double>&);
