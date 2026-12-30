#pragma once

#include <cstddef>
#include <stdexcept>
#include "vector.h"

namespace mystl {

// 自编位图：按 64 位字存储，支持单个位修改、计数与整体翻转。
template <std::size_t N>
class bitset {
    static constexpr std::size_t W = 64;
    vector<unsigned long long> words_;

    static std::size_t word_count() { return (N + W - 1) / W; }

public:
    bitset() : words_(word_count(), 0ULL) {}

    void clear() {
        for (std::size_t i = 0; i < words_.size(); ++i) words_[i] = 0ULL;
    }

    void set(std::size_t pos) {
        if (pos >= N) throw std::out_of_range("mystl::bitset::set");
        words_[pos / W] |= (1ULL << (pos % W));
    }
    void reset(std::size_t pos) {
        if (pos >= N) throw std::out_of_range("mystl::bitset::reset");
        words_[pos / W] &= ~(1ULL << (pos % W));
    }
    bool test(std::size_t pos) const {
        if (pos >= N) throw std::out_of_range("mystl::bitset::test");
        return (words_[pos / W] >> (pos % W)) & 1ULL;
    }
    void flip(std::size_t pos) {
        if (pos >= N) throw std::out_of_range("mystl::bitset::flip");
        words_[pos / W] ^= (1ULL << (pos % W));
    }
    void flip() {
        for (std::size_t i = 0; i < words_.size(); ++i) words_[i] = ~words_[i];
        if (N % W != 0) words_[words_.size() - 1] &= ((1ULL << (N % W)) - 1ULL);
    }
    std::size_t count() const {
        std::size_t c = 0;
        for (std::size_t i = 0; i < words_.size(); ++i) {
            unsigned long long x = words_[i];
            while (x) { x &= (x - 1); ++c; }
        }
        return c;
    }
    bool any() const { return count() != 0; }
    bool none() const { return count() == 0; }
    static constexpr std::size_t size() { return N; }
};

} // namespace mystl
