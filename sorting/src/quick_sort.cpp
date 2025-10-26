#include "quick_sort.h"
#include <cstddef>
#include <utility>
#include <algorithm>

namespace {
    template <typename T>
    inline void insertionSortSmall(std::vector<T>& a, std::size_t lo, std::size_t hi) {
        for (std::size_t i = lo + 1; i <= hi; ++i) {
            T key = std::move(a[i]);
            std::size_t j = i;
            while (j > lo && key < a[j - 1]) {
                a[j] = std::move(a[j - 1]);
                --j;
            }
            a[j] = std::move(key);
        }
    }

    template <typename T>
    inline std::size_t medianOfThree(std::vector<T>& a, std::size_t i, std::size_t j, std::size_t k) {
        const T& A = a[i], &B = a[j], &C = a[k];
        if (A < B) {
            if (B < C) return j;
            return (A < C) ? k : i;
        } else {
            if (A < C) return i;
            return (B < C) ? k : j;
        }
    }

    template <typename T>
    void quickSortImpl(std::vector<T>& a, std::size_t lo, std::size_t hi) {
        const std::size_t INSERTION_CUTOFF = 16;
        while (hi > lo) {
            if (hi - lo + 1 <= INSERTION_CUTOFF) { insertionSortSmall(a, lo, hi); return; }

            std::size_t mid = lo + (hi - lo)/2;
            std::size_t pivIdx = medianOfThree(a, lo, mid, hi);
            T pivot = a[pivIdx];

            std::size_t i = lo;
            std::size_t j = hi;
            while (true) {
                while (a[i] < pivot) ++i;
                while (pivot < a[j]) --j;
                if (i >= j) break;
                std::swap(a[i], a[j]);
                ++i; --j;
            }

            if (j - lo < hi - (j + 1)) {
                if (j > lo) quickSortImpl(a, lo, j);
                lo = j + 1;
            } else {
                if (j + 1 < hi) quickSortImpl(a, j + 1, hi);
                if (j == 0) break;
                hi = j;
            }
        }
    }
}

template <typename T>
void quickSort(std::vector<T>& arr) {
    if (arr.size() <= 1) return;
    quickSortImpl(arr, 0, arr.size() - 1);
}

template void quickSort<int>(std::vector<int>&);
template void quickSort<double>(std::vector<double>&);
