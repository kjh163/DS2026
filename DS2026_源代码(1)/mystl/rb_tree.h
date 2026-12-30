#pragma once

#include <cstddef>

namespace mystl {

// 自编红黑树：插入、删除、查找均为 O(log n)，用哨兵 NIL 简化边界。
template <typename K, typename V>
class rb_tree {
    enum Color { RED, BLACK };
    struct node {
        K key;
        V val;
        Color color;
        node* left;
        node* right;
        node* parent;
    };
    node* nil_;
    node* root_;
    std::size_t size_;

    void left_rotate(node* x) {
        node* y = x->right;
        x->right = y->left;
        if (y->left != nil_) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil_) root_ = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void right_rotate(node* y) {
        node* x = y->left;
        y->left = x->right;
        if (x->right != nil_) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == nil_) root_ = x;
        else if (y == y->parent->right) y->parent->right = x;
        else y->parent->left = x;
        x->right = y;
        y->parent = x;
    }

    void insert_fixup(node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                node* y = z->parent->parent->right;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        left_rotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    right_rotate(z->parent->parent);
                }
            } else {
                node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        right_rotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    left_rotate(z->parent->parent);
                }
            }
        }
        root_->color = BLACK;
    }

    void transplant(node* u, node* v) {
        if (u->parent == nil_) root_ = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    node* minimum(node* x) const {
        while (x->left != nil_) x = x->left;
        return x;
    }

    node* find_node(const K& key) const {
        node* x = root_;
        while (x != nil_) {
            if (key < x->key) x = x->left;
            else if (x->key < key) x = x->right;
            else return x;
        }
        return nil_;
    }

    void erase_fixup(node* x) {
        while (x != root_ && x->color == BLACK) {
            if (x == x->parent->left) {
                node* w = x->parent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    left_rotate(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        w->left->color = BLACK;
                        w->color = RED;
                        right_rotate(w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    left_rotate(x->parent);
                    x = root_;
                }
            } else {
                node* w = x->parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    right_rotate(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        left_rotate(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    right_rotate(x->parent);
                    x = root_;
                }
            }
        }
        x->color = BLACK;
    }

    static void destroy(node* n, node* nil) {
        if (n == nil) return;
        destroy(n->left, nil);
        destroy(n->right, nil);
        delete n;
    }

    template <typename F>
    static void inorder_impl(node* n, node* nil, F& fn) {
        if (n == nil) return;
        inorder_impl(n->left, nil, fn);
        fn(n->key, n->val);
        inorder_impl(n->right, nil, fn);
    }

public:
    rb_tree()
        : nil_(new node{K{}, V{}, BLACK, nullptr, nullptr, nullptr}),
          root_(nil_), size_(0) {
        nil_->left = nil_;
        nil_->right = nil_;
        nil_->parent = nil_;
    }

    ~rb_tree() {
        clear();
        delete nil_;
    }

    rb_tree(const rb_tree&) = delete;
    rb_tree& operator=(const rb_tree&) = delete;

    bool insert(const K& key, const V& val) {
        node* z = new node{key, val, RED, nil_, nil_, nil_};
        node* y = nil_;
        node* x = root_;
        while (x != nil_) {
            y = x;
            if (z->key < x->key) x = x->left;
            else if (x->key < z->key) x = x->right;
            else {
                delete z;
                return false;
            }
        }
        z->parent = y;
        if (y == nil_) root_ = z;
        else if (z->key < y->key) y->left = z;
        else y->right = z;
        z->left = nil_;
        z->right = nil_;
        insert_fixup(z);
        ++size_;
        return true;
    }

    bool find(const K& key, V& out) const {
        node* n = find_node(key);
        if (n == nil_) return false;
        out = n->val;
        return true;
    }

    bool erase(const K& key) {
        node* z = find_node(key);
        if (z == nil_) return false;
        node* y = z;
        node* x = nil_;
        Color y_original = y->color;
        if (z->left == nil_) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == nil_) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            y_original = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        --size_;
        if (y_original == BLACK) erase_fixup(x);
        return true;
    }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }

    void clear() {
        destroy(root_, nil_);
        root_ = nil_;
        size_ = 0;
    }

    template <typename F>
    void inorder(F fn) const { inorder_impl(root_, nil_, fn); }
};

} // namespace mystl
