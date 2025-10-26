#include "natural_merge_sort.h"
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <system_error>

namespace fs = std::filesystem;

namespace external_sort {
namespace detail {

template <typename T>
void write_runs(const std::vector<std::vector<T>>& runs, const fs::path& file) {
    std::ofstream out(file);
    out << runs.size() << "\n";
    for (auto const& run : runs) {
        out << run.size() << "\n";
        for (auto const& x : run) out << x << "\n";
    }
}

template <typename T>
std::vector<std::vector<T>> read_runs(const fs::path& file) {
    std::ifstream in(file);
    size_t rcount = 0; in >> rcount;
    std::vector<std::vector<T>> runs; runs.reserve(rcount);
    for (size_t r=0;r<rcount;++r) {
        size_t len=0; in >> len;
        std::vector<T> run(len);
        for (size_t i=0;i<len;++i) in >> run[i];
        runs.push_back(std::move(run));
    }
    return runs;
}

template <typename T, typename Compare>
std::vector<std::vector<T>> split_natural_runs(const std::vector<T>& data, Compare comp) {
    std::vector<std::vector<T>> runs;
    if (data.empty()) return runs;
    std::vector<T> cur;
    cur.push_back(data[0]);
    for (size_t i=1;i<data.size();++i) {
        if (!comp(data[i], data[i-1])) {
            cur.push_back(data[i]);
        } else {
            runs.push_back(std::move(cur));
            cur.clear();
            cur.push_back(data[i]);
        }
    }
    runs.push_back(std::move(cur));
    return runs;
}

template <typename T, typename Compare>
std::vector<std::vector<T>> merge_pairwise(const std::vector<std::vector<T>>& A,
                                           const std::vector<std::vector<T>>& B,
                                           Compare comp) {
    std::vector<std::vector<T>> out;
    size_t n = std::max(A.size(), B.size());
    out.reserve(n);
    for (size_t i=0;i<n;++i) {
        const std::vector<T>* r1 = (i < A.size()? &A[i] : nullptr);
        const std::vector<T>* r2 = (i < B.size()? &B[i] : nullptr);
        if (!r1 && !r2) break;
        if (r1 && !r2) { out.push_back(*r1); continue; }
        if (!r1 && r2) { out.push_back(*r2); continue; }
        std::vector<T> merged;
        merged.reserve(r1->size()+r2->size());
        size_t i1=0,i2=0;
        while (i1<r1->size() && i2<r2->size()) {
            if (comp((*r2)[i2], (*r1)[i1])) merged.push_back((*r2)[i2++]);
            else                              merged.push_back((*r1)[i1++]);
        }
        while (i1<r1->size()) merged.push_back((*r1)[i1++]);
        while (i2<r2->size()) merged.push_back((*r2)[i2++]);
        out.push_back(std::move(merged));
    }
    return out;
}

} 

template <typename T, typename Compare>
std::vector<T> natural_merge_sort(const std::vector<T>& data, std::size_t /*mem_cap*/, Compare comp) {
    if (data.size() <= 1) return data;

    fs::path fA = fs::temp_directory_path() / "natural_A.tmp";
    fs::path fB = fs::temp_directory_path() / "natural_B.tmp";

    auto runs = detail::split_natural_runs<T>(data, comp);
    std::vector<std::vector<T>> A_runs, B_runs;
    for (size_t i=0;i<runs.size();++i) {
        (i % 2 == 0 ? A_runs : B_runs).push_back(std::move(runs[i]));
    }
    detail::write_runs<T>(A_runs, fA);
    detail::write_runs<T>(B_runs, fB);

    auto curA = detail::read_runs<T>(fA);
    auto curB = detail::read_runs<T>(fB);

    while (true) {
        auto merged = detail::merge_pairwise<T>(curA, curB, comp);
        if (merged.size() <= 1) {
            std::vector<T> result = merged.empty() ? std::vector<T>{} : merged.front();
            std::error_code ec; fs::remove(fA, ec); fs::remove(fB, ec);
            return result;
        }
        std::vector<std::vector<T>> A2, B2;
        for (size_t i=0;i<merged.size();++i) {
            (i % 2 == 0 ? A2 : B2).push_back(std::move(merged[i]));
        }
        detail::write_runs<T>(A2, fA);
        detail::write_runs<T>(B2, fB);
        curA = detail::read_runs<T>(fA);
        curB = detail::read_runs<T>(fB);
    }
}

template std::vector<int> natural_merge_sort<int, std::less<>>(const std::vector<int>&, std::size_t, std::less<>);
template std::vector<double> natural_merge_sort<double, std::less<>>(const std::vector<double>&, std::size_t, std::less<>);

} 
