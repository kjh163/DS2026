#pragma once

#include <cstddef>
#include <stdexcept>
#include "deque.h"

namespace mystl {

template <typename T>
class queue {
    deque<T> c_;
public:
    queue() = default;

    bool empty() const { return c_.empty(); }
    std::size_t size() const { return c_.size(); }
    void clear() { c_.clear(); }
    void push(const T& v) { c_.push_back(v); }

    T& front() {
        if (c_.empty()) throw std::out_of_range("mystl::queue::front");
        return c_.front();
    }
    const T& front() const {
        if (c_.empty()) throw std::out_of_range("mystl::queue::front");
        return c_.front();
    }
    T& back() {
        if (c_.empty()) throw std::out_of_range("mystl::queue::back");
        return c_.back();
    }
    const T& back() const {
        if (c_.empty()) throw std::out_of_range("mystl::queue::back");
        return c_.back();
    }
    void pop() {
        if (c_.empty()) throw std::out_of_range("mystl::queue::pop");
        c_.pop_front();
    }
};

} // namespace mystl
