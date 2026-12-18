#include "heapsort.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

namespace {

void check_sort(const std::vector<int>& input,
                void (*sort_fn)(SortBuffer&, heritage::SortMetrics&)) {
    SortBuffer buffer(input.size());
    std::copy(input.begin(), input.end(), buffer.begin());

    heritage::SortMetrics metrics;
    sort_fn(buffer, metrics);

    assert(std::is_sorted(buffer.begin(), buffer.end()));
    // Verify that sorting preserved every input value.
    std::vector<int> actual(buffer.begin(), buffer.end());
    std::vector<int> expected = input;
    std::sort(expected.begin(), expected.end());
    assert(actual == expected);
}

void test_is_max_heap() {
    const int heap[] = {10, 7, 9, 2, 5, 1};
    const int not_heap[] = {2, 10, 9};
    assert(heritage::is_max_heap(heap, 6));
    assert(!heritage::is_max_heap(not_heap, 3));
    assert(heritage::is_max_heap(nullptr, 0));
}

void test_sorting() {
    const std::vector<std::vector<int>> cases = {
        {},
        {42},
        {2, 1},
        {1, 2, 3, 4, 5},
        {5, 4, 3, 2, 1},
        {4, 1, 4, 2, 4, 0, -3},
        {0, 0, 0, 0},
        {-10, 7, -3, 2, 1, -10},
    };

    for (const auto& values : cases) {
        check_sort(values, heritage::sort);
        check_sort(values, heritage::sort_williams);
    }
}

} // namespace

int main() {
    test_is_max_heap();
    test_sorting();
    std::cout << "All heapsort tests passed.\\n";
    return 0;
}
