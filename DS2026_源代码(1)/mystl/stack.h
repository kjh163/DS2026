#pragma once

#include <cstddef>
#include <stdexcept>
#include "vector.h"

namespace mystl {

template <typename T>
class stack {
    vector<T> c_;
public:
    stack() = default;

    bool empty() const { return c_.empty(); }
    std::size_t size() const { return c_.size(); }
    void clear() { c_.clear(); }
    void push(const T& v) { c_.push_back(v); }
    void push(T&& v) { c_.push_back(static_cast<T&&>(v)); }

    T& top() {
        if (c_.empty()) throw std::out_of_range("mystl::stack::top");
        return c_.back();
    }
    const T& top() const {
        if (c_.empty()) throw std::out_of_range("mystl::stack::top");
        return c_.back();
    }
    void pop() {
        if (c_.empty()) throw std::out_of_range("mystl::stack::pop");
        c_.pop_back();
    }
};

} // namespace mystl
