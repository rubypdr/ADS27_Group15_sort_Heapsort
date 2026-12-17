#include "heapsort.hpp"
#include <cstddef>
#include <utility>

namespace heritage {

namespace {  // helpers that only this file can see

void sift_down(int* A, std::size_t i, std::size_t size, SortMetrics& m) noexcept {
    while (2 * i + 1 < size) {
        std::size_t c = 2 * i + 1;
        if (c + 1 < size) {
            ++m.comparisons;
            if (A[c + 1] > A[c]) c = c + 1;
        }
        ++m.comparisons;
        if (A[i] >= A[c]) return;
        std::swap(A[i], A[c]);
        ++m.element_swaps;
        i = c;
    }
}

void sift_up(int* A, std::size_t i, SortMetrics& m) noexcept {
    while (i > 0) {
        const std::size_t parent = (i - 1) / 2;
        ++m.comparisons;
        if (A[parent] >= A[i]) return;
        std::swap(A[parent], A[i]);
        ++m.element_swaps;
        i = parent;
    }
}
void heapsort_impl(SortBuffer& buf, SortMetrics& m, bool use_floyd) {
    ScopedTimer timer(m.elapsed_us);
    int* A = buf.begin();

    // Number of elements. Active version uses only begin()/end(), which the slides require:
    const std::size_t n = static_cast<std::size_t>(buf.end() - buf.begin());
    // Alternative (needs the extra size() member of SortBuffer):
    // const std::size_t n = buf.size();

    if (n < 2) return;



    if (use_floyd) build_floyd(A, n, m);
    else build_williams(A, n, m);

    for (std::size_t end = n - 1; end >= 1; --end) {
        std::swap(A[0], A[end]);
        ++m.element_swaps;
        sift_down(A, 0, end, m);
    }
}

}  // namespace

void build_floyd(int* A, std::size_t n, SortMetrics& m) noexcept {
    for (std::size_t i = n / 2; i > 0; --i) sift_down(A, i - 1, n, m);
}

void build_williams(int* A, std::size_t n, SortMetrics& m) noexcept {
    for (std::size_t i = 1; i < n; ++i) sift_up(A, i, m);
}

bool is_max_heap(const int* A, std::size_t size) noexcept {
    for (std::size_t j = 1; j < size; ++j)
        if (A[(j - 1) / 2] < A[j]) return false;
    return true;
}

void sort(SortBuffer& buf, SortMetrics& m) { heapsort_impl(buf, m, true); }
void sort_williams(SortBuffer& buf, SortMetrics& m) { heapsort_impl(buf, m, false); }

}  // namespace heritage