#pragma once

#include <cstddef>
#include <algorithm>
#include "util.h"

namespace mystl {

// 自编 AVL 树：任意节点左右子树高度差不超过 1。
template <typename K, typename V>
class avl_tree {
    struct node {
        K key;
        V val;
        int height;
        node* left;
        node* right;
    };
    node* root_ = nullptr;
    std::size_t size_ = 0;

    static int h(node* n) { return n ? n->height : 0; }
    static void pull(node* n) { n->height = 1 + (h(n->left) > h(n->right) ? h(n->left) : h(n->right)); }

    static node* rotate_left(node* x) {
        node* y = x->right;
        x->right = y->left;
        y->left = x;
        pull(x);
        pull(y);
        return y;
    }
    static node* rotate_right(node* y) {
        node* x = y->left;
        y->left = x->right;
        x->right = y;
        pull(y);
        pull(x);
        return x;
    }

    static node* balance(node* t) {
        pull(t);
        int bf = h(t->left) - h(t->right);
        if (bf > 1) {
            if (h(t->left->left) < h(t->left->right)) t->left = rotate_left(t->left);
            return rotate_right(t);
        }
        if (bf < -1) {
            if (h(t->right->right) < h(t->right->left)) t->right = rotate_right(t->right);
            return rotate_left(t);
        }
        return t;
    }

    static node* insert_impl(node* t, const K& key, const V& val, bool& inserted) {
        if (!t) {
            inserted = true;
            return new node{key, val, 1, nullptr, nullptr};
        }
        if (key < t->key) t->left = insert_impl(t->left, key, val, inserted);
        else if (t->key < key) t->right = insert_impl(t->right, key, val, inserted);
        else return t;
        return balance(t);
    }

    static node* min_node(node* n) {
        while (n && n->left) n = n->left;
        return n;
    }

    static node* erase_impl(node* t, const K& key, bool& erased) {
        if (!t) return nullptr;
        if (key < t->key) t->left = erase_impl(t->left, key, erased);
        else if (t->key < key) t->right = erase_impl(t->right, key, erased);
        else {
            erased = true;
            if (!t->left || !t->right) {
                node* child = t->left ? t->left : t->right;
                delete t;
                return child;
            }
            node* s = min_node(t->right);
            t->key = s->key;
            t->val = s->val;
            bool dummy = false;
            t->right = erase_impl(t->right, s->key, dummy);
        }
        return balance(t);
    }

    static void destroy(node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    template <typename F>
    static void inorder_impl(node* n, F& fn) {
        if (!n) return;
        inorder_impl(n->left, fn);
        fn(n->key, n->val);
        inorder_impl(n->right, fn);
    }

public:
    avl_tree() = default;
    ~avl_tree() { clear(); }
    avl_tree(const avl_tree&) = delete;
    avl_tree& operator=(const avl_tree&) = delete;

    bool insert(const K& key, const V& val) {
        bool inserted = false;
        root_ = insert_impl(root_, key, val, inserted);
        if (inserted) ++size_;
        return inserted;
    }

    bool find(const K& key, V& out) const {
        node* cur = root_;
        while (cur) {
            if (key < cur->key) cur = cur->left;
            else if (cur->key < key) cur = cur->right;
            else { out = cur->val; return true; }
        }
        return false;
    }

    bool erase(const K& key) {
        bool erased = false;
        root_ = erase_impl(root_, key, erased);
        if (erased) --size_;
        return erased;
    }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    void clear() { destroy(root_); root_ = nullptr; size_ = 0; }

    template <typename F>
    void inorder(F fn) const { inorder_impl(root_, fn); }
};

} // namespace mystl
