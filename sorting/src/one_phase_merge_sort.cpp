#include "one_phase_merge_sort.h"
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
std::vector<std::vector<T>> make_initial_runs(const std::vector<T>& data, std::size_t mem_run, Compare comp) {
    std::vector<std::vector<T>> runs;
    for (size_t i=0;i<data.size(); i += mem_run) {
        size_t len = std::min(mem_run, data.size() - i);
        std::vector<T> chunk(data.begin()+i, data.begin()+i+len);
        std::sort(chunk.begin(), chunk.end(), comp);
        runs.push_back(std::move(chunk));
    }
    return runs;
}

template <typename T, typename Compare>
std::vector<std::vector<T>> merge_adjacent(const std::vector<std::vector<T>>& runs, Compare comp) {
    std::vector<std::vector<T>> out;
    for (size_t i=0;i<runs.size(); i += 2) {
        if (i + 1 >= runs.size()) { out.push_back(runs[i]); break; }
        const auto& a = runs[i]; const auto& b = runs[i+1];
        std::vector<T> merged; merged.reserve(a.size()+b.size());
        size_t ia=0, ib=0;
        while (ia<a.size() && ib<b.size()) {
            if (comp(b[ib], a[ia])) merged.push_back(b[ib++]);
            else                    merged.push_back(a[ia++]);
        }
        while (ia<a.size()) merged.push_back(a[ia++]);
        while (ib<b.size()) merged.push_back(b[ib++]);
        out.push_back(std::move(merged));
    }
    return out;
}

} 

template <typename T, typename Compare>
std::vector<T> one_phase_merge_sort(const std::vector<T>& data, std::size_t mem_run, Compare comp) {
    if (data.size() <= 1) return data;

    fs::path inFile = fs::temp_directory_path() / "one_phase_in.tmp";
    fs::path outFile = fs::temp_directory_path() / "one_phase_out.tmp";

    auto runs = detail::make_initial_runs<T>(data, mem_run, comp);
    detail::write_runs<T>(runs, inFile);

    while (true) {
        auto cur = detail::read_runs<T>(inFile);
        if (cur.size() <= 1) {
            std::vector<T> result = cur.empty() ? std::vector<T>{} : cur.front();
            std::error_code ec; fs::remove(inFile, ec); fs::remove(outFile, ec);
            return result;
        }
        auto merged = detail::merge_adjacent<T>(cur, comp);
        detail::write_runs<T>(merged, outFile);
        std::error_code ec;
        fs::remove(inFile, ec);
        fs::rename(outFile, inFile, ec);
    }
}

template std::vector<int> one_phase_merge_sort<int, std::less<>>(const std::vector<int>&, std::size_t, std::less<>);
template std::vector<double> one_phase_merge_sort<double, std::less<>>(const std::vector<double>&, std::size_t, std::less<>);

} 
