#include "SortBuffer.hpp"
#include <algorithm>

SortBuffer::SortBuffer(std::size_t size)
    : data_(size ? new int[size]() : nullptr), size_(size) {}

SortBuffer::~SortBuffer() { delete[] data_; }

SortBuffer::SortBuffer(const SortBuffer& other)
    : data_(other.size_ ? new int[other.size_]() : nullptr), size_(other.size_) {
    std::copy(other.data_, other.data_ + size_, data_);
}

SortBuffer& SortBuffer::operator=(const SortBuffer& other) {
    if (this != &other) {
        int* nd = other.size_ ? new int[other.size_]() : nullptr;
        std::copy(other.data_, other.data_ + other.size_, nd);
        delete[] data_;
        data_ = nd;
        size_ = other.size_;
    }
    return *this;
}

SortBuffer::SortBuffer(SortBuffer&& other) noexcept
    : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
}

SortBuffer& SortBuffer::operator=(SortBuffer&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

int* SortBuffer::begin() noexcept { return data_; }
int* SortBuffer::end() noexcept { return data_ + size_; }
const int* SortBuffer::begin() const noexcept { return data_; }
const int* SortBuffer::end() const noexcept { return data_ + size_; }