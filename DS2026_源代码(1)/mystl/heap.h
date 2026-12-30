#pragma once

#include <cstddef>
#include <stdexcept>
#include "vector.h"
#include "util.h"

namespace mystl {

// 自编完全二叉堆优先队列。
// Compare(a,b) 为 true 表示 a 的优先级低于 b（与 std::less 语义一致时为大顶堆）。
template <typename T, typename Compare = less<T>>
class priority_queue {
    vector<T> heap_;
    Compare comp_;

    void sift_up(std::size_t i) {
        while (i > 0) {
            std::size_t p = (i - 1) / 2;
            if (!comp_(heap_[p], heap_[i])) break;
            mystl::swap(heap_[p], heap_[i]);
            i = p;
        }
    }

    void sift_down(std::size_t i) {
        std::size_t n = heap_.size();
        while (true) {
            std::size_t l = i * 2 + 1;
            std::size_t r = l + 1;
            std::size_t best = i;
            if (l < n && comp_(heap_[best], heap_[l])) best = l;
            if (r < n && comp_(heap_[best], heap_[r])) best = r;
            if (best == i) break;
            mystl::swap(heap_[i], heap_[best]);
            i = best;
        }
    }

public:
    priority_queue() = default;
    explicit priority_queue(const Compare& c) : comp_(c) {}

    bool empty() const { return heap_.empty(); }
    std::size_t size() const { return heap_.size(); }
    void clear() { heap_.clear(); }

    const T& top() const {
        if (heap_.empty()) throw std::out_of_range("mystl::priority_queue::top");
        return heap_[0];
    }

    void push(const T& v) {
        heap_.push_back(v);
        sift_up(heap_.size() - 1);
    }
    void push(T&& v) {
        heap_.push_back(static_cast<T&&>(v));
        sift_up(heap_.size() - 1);
    }

    void pop() {
        if (heap_.empty()) throw std::out_of_range("mystl::priority_queue::pop");
        std::size_t n = heap_.size() - 1;
        if (n > 0) {
            heap_[0] = static_cast<T&&>(heap_[n]);
        }
        heap_.pop_back();
        if (n > 0) sift_down(0);
    }
};

} // namespace mystl
