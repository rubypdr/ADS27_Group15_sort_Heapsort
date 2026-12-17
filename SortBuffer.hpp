#pragma once
#include <cstddef>

class SortBuffer {
public:
    explicit SortBuffer(std::size_t size);
    ~SortBuffer();

    SortBuffer(const SortBuffer& other);
    SortBuffer& operator=(const SortBuffer& other);
    SortBuffer(SortBuffer&& other) noexcept;
    SortBuffer& operator=(SortBuffer&& other) noexcept;

    int* begin() noexcept;
    int* end() noexcept;
    const int* begin() const noexcept;
    const int* end() const noexcept;

    std::size_t size() const noexcept { return size_; }

private:
    int* data_;
    std::size_t size_;
};