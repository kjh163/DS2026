#pragma once

#include <cstddef>

namespace mystl {

// 自编二叉搜索树（BST）
template <typename K, typename V>
class bst {
    struct node {
        K key;
        V val;
        node* left;
        node* right;
    };
    node* root_ = nullptr;
    std::size_t size_ = 0;

    static void destroy(node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    static node* insert_impl(node* n, const K& key, const V& val, bool& inserted) {
        if (!n) {
            inserted = true;
            return new node{key, val, nullptr, nullptr};
        }
        if (key < n->key) n->left = insert_impl(n->left, key, val, inserted);
        else if (n->key < key) n->right = insert_impl(n->right, key, val, inserted);
        return n;
    }

    static node* min_node(node* n) {
        while (n && n->left) n = n->left;
        return n;
    }

    static node* erase_impl(node* n, const K& key, bool& erased) {
        if (!n) return nullptr;
        if (key < n->key) {
            n->left = erase_impl(n->left, key, erased);
        } else if (n->key < key) {
            n->right = erase_impl(n->right, key, erased);
        } else {
            erased = true;
            if (!n->left) {
                node* r = n->right;
                delete n;
                return r;
            }
            if (!n->right) {
                node* l = n->left;
                delete n;
                return l;
            }
            node* s = min_node(n->right);
            n->key = s->key;
            n->val = s->val;
            bool dummy = false;
            n->right = erase_impl(n->right, s->key, dummy);
        }
        return n;
    }

    template <typename F>
    static void inorder_impl(node* n, F& fn) {
        if (!n) return;
        inorder_impl(n->left, fn);
        fn(n->key, n->val);
        inorder_impl(n->right, fn);
    }

public:
    bst() = default;
    ~bst() { clear(); }
    bst(const bst&) = delete;
    bst& operator=(const bst&) = delete;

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
    void clear() {
        destroy(root_);
        root_ = nullptr;
        size_ = 0;
    }

    template <typename F>
    void inorder(F fn) const {
        inorder_impl(root_, fn);
    }
};

} // namespace mystl
