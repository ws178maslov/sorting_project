#include "binary_insertion_sort.h"

template <typename T>
size_t binarySearch(const std::vector<T>& arr, T key, size_t start, size_t end) {
    while (start < end) {
        size_t mid = start + (end - start) / 2;
        if (arr[mid] < key)
            start = mid + 1;
        else
            end = mid;
    }
    return start;
}

template <typename T>
void binaryInsertionSort(std::vector<T>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        T key = arr[i];
        size_t insertPos = binarySearch(arr, key, 0, i);
        for (size_t j = i; j > insertPos; --j)
            arr[j] = arr[j - 1];
        arr[insertPos] = key;
    }
}

template void binaryInsertionSort<int>(std::vector<int>&);
template void binaryInsertionSort<double>(std::vector<double>&);
