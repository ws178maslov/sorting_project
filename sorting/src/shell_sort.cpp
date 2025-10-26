#include "shell_sort.h"
#include <cstddef>
#include <utility>

template <typename T>
void shellSort(std::vector<T>& arr) {
    if (arr.size() <= 1) return;
    std::size_t n = arr.size();
    for (std::size_t gap = n / 2; gap > 0; gap /= 2) {
        for (std::size_t i = gap; i < n; ++i) {
            T temp = std::move(arr[i]);
            std::size_t j = i;
            while (j >= gap && temp < arr[j - gap]) {
                arr[j] = std::move(arr[j - gap]);
                j -= gap;
            }
            arr[j] = std::move(temp);
        }
        if (gap == 1) break; 
    }
}

template void shellSort<int>(std::vector<int>&);
template void shellSort<double>(std::vector<double>&);
