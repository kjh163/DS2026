#pragma once

namespace mystl {

template <typename T>
inline void swap(T& a, T& b) {
    T tmp = static_cast<T&&>(a);
    a = static_cast<T&&>(b);
    b = static_cast<T&&>(tmp);
}

template <typename T>
struct less {
    bool operator()(const T& a, const T& b) const { return a < b; }
};

template <typename T>
struct greater {
    bool operator()(const T& a, const T& b) const { return a > b; }
};

} // namespace mystl
