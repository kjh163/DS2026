#pragma once

#include <cstddef>

namespace mystl {

// 自编伸展树：每次访问（查找/插入）把节点旋转到根。
template <typename K, typename V>
class splay_tree {
    struct node {
        K key;
        V val;
        node* left;
        node* right;
        node* parent;
    };
    node* root_ = nullptr;
    std::size_t size_ = 0;

    void rotate(node* x) {
        node* p = x->parent;
        if (!p) return;
        node* g = p->parent;
        if (p->left == x) {
            node* b = x->right;
            x->right = p;
            p->parent = x;
            p->left = b;
            if (b) b->parent = p;
        } else {
            node* b = x->left;
            x->left = p;
            p->parent = x;
            p->right = b;
            if (b) b->parent = p;
        }
        x->parent = g;
        if (g) {
            if (g->left == p) g->left = x;
            else if (g->right == p) g->right = x;
        } else {
            root_ = x;
        }
    }

    void splay(node* x) {
        while (x->parent) {
            node* p = x->parent;
            node* g = p->parent;
            if (g) {
                bool zigzig = ((g->left == p) == (p->left == x));
                if (zigzig) rotate(p);
                else rotate(x);
            }
            rotate(x);
        }
        root_ = x;
    }

    static node* min_node(node* n) {
        while (n && n->left) n = n->left;
        return n;
    }
    static node* max_node(node* n) {
        while (n && n->right) n = n->right;
        return n;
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
    splay_tree() = default;
    ~splay_tree() { clear(); }
    splay_tree(const splay_tree&) = delete;
    splay_tree& operator=(const splay_tree&) = delete;

    bool insert(const K& key, const V& val) {
        if (!root_) {
            root_ = new node{key, val, nullptr, nullptr, nullptr};
            ++size_;
            return true;
        }
        node* cur = root_;
        node* parent = nullptr;
        while (cur) {
            parent = cur;
            if (key < cur->key) cur = cur->left;
            else if (cur->key < key) cur = cur->right;
            else { splay(cur); return false; }
        }
        node* n = new node{key, val, nullptr, nullptr, parent};
        if (key < parent->key) parent->left = n;
        else parent->right = n;
        ++size_;
        splay(n);
        return true;
    }

    bool find(const K& key, V& out) {
        node* cur = root_;
        while (cur) {
            if (key < cur->key) cur = cur->left;
            else if (cur->key < key) cur = cur->right;
            else { out = cur->val; splay(cur); return true; }
        }
        return false;
    }

    bool erase(const K& key) {
        node* cur = root_;
        node* target = nullptr;
        while (cur) {
            if (key < cur->key) cur = cur->left;
            else if (cur->key < key) cur = cur->right;
            else { target = cur; break; }
        }
        if (!target) return false;
        splay(target);
        node* L = root_->left;
        node* R = root_->right;
        if (L) L->parent = nullptr;
        if (R) R->parent = nullptr;
        node* old = root_;
        if (!L) {
            root_ = R;
        } else {
            root_ = L;
            node* m = max_node(L);
            splay(m);
            root_->right = R;
            if (R) R->parent = root_;
        }
        delete old;
        --size_;
        return true;
    }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    void clear() { destroy(root_); root_ = nullptr; size_ = 0; }

    template <typename F>
    void inorder(F fn) const { inorder_impl(root_, fn); }
};

} // namespace mystl
