#pragma once

#include <cstddef>
#include "vector.h"
#include "util.h"

namespace mystl {

struct sort_stats {
    std::size_t comparisons = 0;
    std::size_t moves = 0;
};

// 统计口径：
//   comparisons —— 关键字比较次数（每次调用比较器计 1 次）
//   moves       —— 元素搬移/写入次数（排序数组或临时缓冲区中的每次赋值计 1 次）
template <typename T, typename Compare>
inline bool counted_less(const T& a, const T& b, Compare& cmp, sort_stats* st) {
    if (st) ++st->comparisons;
    return cmp(a, b);
}

template <typename T>
inline void counted_assign(T& dst, const T& src, sort_stats* st) {
    dst = src;
    if (st) ++st->moves;
}

template <typename T>
inline void counted_swap(T& a, T& b, sort_stats* st) {
    if (&a == &b) return;
    T tmp = a;
    a = b;
    b = tmp;
    if (st) st->moves += 3;
}

// 直接插入排序（也用作快排小区间优化）
template <typename T, typename Compare>
void insertion_sort(mystl::vector<T>& a, Compare cmp, sort_stats* st = nullptr) {
    std::size_t n = a.size();
    for (std::size_t i = 1; i < n; ++i) {
        T key = a[i];
        if (st) ++st->moves;
        std::size_t j = i;
        while (j > 0 && counted_less(key, a[j - 1], cmp, st)) {
            counted_assign(a[j], a[j - 1], st);
            --j;
        }
        counted_assign(a[j], key, st);
    }
}

// 希尔排序：采用教材的 2^k - 1 增量序列
template <typename T, typename Compare>
void shell_sort(mystl::vector<T>& a, Compare cmp, sort_stats* st = nullptr) {
    std::size_t n = a.size();
    std::size_t h = 1;
    while (h * 2 + 1 < n) h = h * 2 + 1;
    for (;; h = (h - 1) / 2) {
        for (std::size_t i = h; i < n; ++i) {
            T key = a[i];
            if (st) ++st->moves;
            std::size_t j = i;
            while (j >= h && counted_less(key, a[j - h], cmp, st)) {
                counted_assign(a[j], a[j - h], st);
                j -= h;
            }
            counted_assign(a[j], key, st);
        }
        if (h == 1) break;
    }
}

template <typename T, typename Compare>
void quick_sort_range(mystl::vector<T>& a, std::size_t lo, std::size_t hi, Compare cmp, sort_stats* st) {
    while (hi - lo > 16) {
        // 三数取中：把 lo / mid / hi-1 三个位置按升序整理后，取中间值放到 hi-1 作枢轴
        std::size_t mid = lo + (hi - lo) / 2;
        if (counted_less(a[mid], a[lo], cmp, st)) counted_swap(a[lo], a[mid], st);
        if (counted_less(a[hi - 1], a[lo], cmp, st)) counted_swap(a[lo], a[hi - 1], st);
        if (counted_less(a[hi - 1], a[mid], cmp, st)) counted_swap(a[mid], a[hi - 1], st);
        counted_swap(a[mid], a[hi - 1], st);
        T pivot = a[hi - 1];
        if (st) ++st->moves;
        std::size_t i = lo;
        for (std::size_t j = lo; j < hi - 1; ++j) {
            if (counted_less(a[j], pivot, cmp, st)) {
                counted_swap(a[i], a[j], st);
                ++i;
            }
        }
        counted_swap(a[i], a[hi - 1], st);
        // 先递归较小的一侧，另一侧用循环处理，保证最坏情况下栈空间 O(log n)
        if (i - lo < hi - (i + 1)) {
            if (i - lo > 1) quick_sort_range(a, lo, i, cmp, st);
            lo = i + 1;
        } else {
            if (hi - (i + 1) > 1) quick_sort_range(a, i + 1, hi, cmp, st);
            hi = i;
        }
    }
    // 小区间直接插入排序
    for (std::size_t i = lo + 1; i < hi; ++i) {
        T key = a[i];
        if (st) ++st->moves;
        std::size_t j = i;
        while (j > lo && counted_less(key, a[j - 1], cmp, st)) {
            counted_assign(a[j], a[j - 1], st);
            --j;
        }
        counted_assign(a[j], key, st);
    }
}

template <typename T, typename Compare>
void quick_sort(mystl::vector<T>& a, Compare cmp, sort_stats* st = nullptr) {
    if (a.size() > 1) quick_sort_range(a, 0, a.size(), cmp, st);
}

template <typename T, typename Compare>
void merge_sort_range(mystl::vector<T>& a, mystl::vector<T>& buf, std::size_t lo, std::size_t hi,
                      Compare cmp, sort_stats* st) {
    if (hi - lo <= 1) return;
    std::size_t mid = lo + (hi - lo) / 2;
    merge_sort_range(a, buf, lo, mid, cmp, st);
    merge_sort_range(a, buf, mid, hi, cmp, st);
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (counted_less(a[j], a[i], cmp, st)) counted_assign(buf[k++], a[j++], st);
        else counted_assign(buf[k++], a[i++], st);
    }
    while (i < mid) counted_assign(buf[k++], a[i++], st);
    while (j < hi) counted_assign(buf[k++], a[j++], st);
    for (std::size_t t = lo; t < hi; ++t) counted_assign(a[t], buf[t], st);
}

template <typename T, typename Compare>
void merge_sort(mystl::vector<T>& a, Compare cmp, sort_stats* st = nullptr) {
    if (a.size() <= 1) return;
    mystl::vector<T> buf(a.size());
    merge_sort_range(a, buf, 0, a.size(), cmp, st);
}

template <typename T, typename Compare>
void heap_sift_down(mystl::vector<T>& a, std::size_t root, std::size_t end, Compare cmp, sort_stats* st) {
    while (true) {
        std::size_t l = root * 2 + 1;
        if (l >= end) break;
        std::size_t best = root;
        if (counted_less(a[best], a[l], cmp, st)) best = l;
        if (l + 1 < end && counted_less(a[best], a[l + 1], cmp, st)) best = l + 1;
        if (best == root) break;
        counted_swap(a[root], a[best], st);
        root = best;
    }
}

template <typename T, typename Compare>
void heap_sort(mystl::vector<T>& a, Compare cmp, sort_stats* st = nullptr) {
    std::size_t n = a.size();
    if (n <= 1) return;
    for (std::size_t i = n / 2; i > 0; --i) heap_sift_down(a, i - 1, n, cmp, st);
    for (std::size_t end = n; end > 1; --end) {
        counted_swap(a[0], a[end - 1], st);
        heap_sift_down(a, 0, end - 1, cmp, st);
    }
}

} // namespace mystl
