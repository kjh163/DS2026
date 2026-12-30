#pragma once

#include <cstddef>
#include <stdexcept>
#include "util.h"

namespace mystl {

// 自编左式堆：满足左式堆性质（左子 null path length >= 右子），合并 O(log n)。
template <typename T, typename Compare = less<T>>
class leftist_heap {
    struct node {
        T value;
        node* left;
        node* right;
        int dist;
    };
    node* root_ = nullptr;
    std::size_t size_ = 0;
    Compare comp_;

    static int dist_of(node* n) { return n ? n->dist : 0; }

    node* merge_nodes(node* a, node* b) {
        if (!a) return b;
        if (!b) return a;
        // comp_(a,b)==true 表示 a 的优先级低，需要交换使 a 为高优先级
        if (comp_(a->value, b->value)) mystl::swap(a, b);
        a->right = merge_nodes(a->right, b);
        if (dist_of(a->left) < dist_of(a->right)) mystl::swap(a->left, a->right);
        a->dist = dist_of(a->right) + 1;
        return a;
    }

    static void destroy(node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    leftist_heap() = default;
    explicit leftist_heap(const Compare& c) : comp_(c) {}
    ~leftist_heap() { clear(); }

    leftist_heap(const leftist_heap&) = delete;
    leftist_heap& operator=(const leftist_heap&) = delete;

    bool empty() const { return root_ == nullptr; }
    std::size_t size() const { return size_; }

    const T& top() const {
        if (!root_) throw std::out_of_range("mystl::leftist_heap::top");
        return root_->value;
    }

    void push(const T& v) {
        node* n = new node{v, nullptr, nullptr, 1};
        root_ = merge_nodes(root_, n);
        ++size_;
    }

    void pop() {
        if (!root_) throw std::out_of_range("mystl::leftist_heap::pop");
        node* old = root_;
        root_ = merge_nodes(root_->left, root_->right);
        delete old;
        --size_;
    }

    void clear() {
        destroy(root_);
        root_ = nullptr;
        size_ = 0;
    }
};

} // namespace mystl
