#pragma once
#include "SortBuffer.hpp"
#include "ADS_metrics.hpp"
#include <cstddef>

namespace heritage {

void build_floyd(int* A, std::size_t n, SortMetrics& m) noexcept;
void build_williams(int* A, std::size_t n, SortMetrics& m) noexcept;

// ADD THESE TWO LINES:
bool is_max_heap(const int* A, std::size_t size) noexcept;
void sort_williams(SortBuffer& buf, SortMetrics& m);

void sort(SortBuffer& buf, SortMetrics& m);

} 