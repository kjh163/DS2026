#pragma once

#include <cstddef>
#include "vector.h"

namespace mystl {

// 自编 B 树：每个节点最多 2t-1 个关键字，最少 t-1 个；插入与删除均保持平衡。
template <typename K, typename V>
class b_tree {
    struct node {
        mystl::vector<K> keys;
        mystl::vector<V> vals;
        mystl::vector<node*> children;
        bool leaf = true;
    };

    int t_;
    node* root_ = nullptr;
    std::size_t size_ = 0;

    node* make_node(bool leaf) {
        node* n = new node();
        n->leaf = leaf;
        return n;
    }

    bool full(node* n) const { return static_cast<int>(n->keys.size()) == 2 * t_ - 1; }

    // 把 y=x->children[i] 的后半部分拆到新节点 z，并把中间关键字上移到 x
    void split_child(node* x, int i) {
        node* y = x->children[i];
        node* z = make_node(y->leaf);
        for (int j = t_; j < 2 * t_ - 1; ++j) {
            z->keys.push_back(y->keys[j]);
            z->vals.push_back(y->vals[j]);
        }
        if (!y->leaf) {
            for (int j = t_; j <= 2 * t_ - 1; ++j) z->children.push_back(y->children[j]);
        }
        K mid_key = y->keys[t_ - 1];
        V mid_val = y->vals[t_ - 1];
        while (static_cast<int>(y->keys.size()) > t_ - 1) {
            y->keys.pop_back();
            y->vals.pop_back();
        }
        if (!y->leaf) {
            while (static_cast<int>(y->children.size()) > t_) y->children.pop_back();
        }
        x->keys.insert(x->keys.begin() + i, mid_key);
        x->vals.insert(x->vals.begin() + i, mid_val);
        x->children.insert(x->children.begin() + i + 1, z);
    }

    void insert_nonfull(node* x, const K& key, const V& val) {
        if (x->leaf) {
            int i = static_cast<int>(x->keys.size());
            while (i > 0 && key < x->keys[i - 1]) --i;
            x->keys.insert(x->keys.begin() + i, key);
            x->vals.insert(x->vals.begin() + i, val);
            return;
        }
        int i = 0;
        while (i < static_cast<int>(x->keys.size()) && key > x->keys[i]) ++i;
        if (full(x->children[i])) {
            split_child(x, i);
            if (x->keys[i] < key) ++i;
        }
        insert_nonfull(x->children[i], key, val);
    }

    node* find_node(const K& key) const {
        node* cur = root_;
        while (cur) {
            int i = 0;
            int n = static_cast<int>(cur->keys.size());
            while (i < n && cur->keys[i] < key) ++i;
            if (i < n && !(key < cur->keys[i])) {
                V tmp = cur->vals[i];
                (void)tmp;
                return cur;
            }
            if (cur->leaf) return nullptr;
            cur = cur->children[i];
        }
        return nullptr;
    }

    static void predecessor(node* x, K& k, V& v) {
        while (!x->leaf) x = x->children.back();
        k = x->keys.back();
        v = x->vals.back();
    }
    static void successor(node* x, K& k, V& v) {
        while (!x->leaf) x = x->children.front();
        k = x->keys.front();
        v = x->vals.front();
    }

    void merge(node* x, int i) {
        node* y = x->children[i];
        node* z = x->children[i + 1];
        y->keys.push_back(x->keys[i]);
        y->vals.push_back(x->vals[i]);
        for (std::size_t j = 0; j < z->keys.size(); ++j) {
            y->keys.push_back(z->keys[j]);
            y->vals.push_back(z->vals[j]);
        }
        if (!z->leaf) {
            for (std::size_t j = 0; j < z->children.size(); ++j) y->children.push_back(z->children[j]);
        }
        x->keys.erase(x->keys.begin() + i);
        x->vals.erase(x->vals.begin() + i);
        x->children.erase(x->children.begin() + i + 1);
        delete z;
    }

    // 保证 children[idx] 至少有 t 个关键字；返回调整后应下钻的孩子下标
    int fill(node* x, int idx) {
        node* c = x->children[idx];
        if (idx > 0) {
            node* l = x->children[idx - 1];
            if (static_cast<int>(l->keys.size()) >= t_) {
                c->keys.insert(c->keys.begin(), x->keys[idx - 1]);
                c->vals.insert(c->vals.begin(), x->vals[idx - 1]);
                if (!c->leaf) c->children.insert(c->children.begin(), l->children.back());
                x->keys[idx - 1] = l->keys.back();
                x->vals[idx - 1] = l->vals.back();
                l->keys.pop_back();
                l->vals.pop_back();
                if (!l->leaf) l->children.pop_back();
                return idx;
            }
        }
        if (idx + 1 < static_cast<int>(x->children.size())) {
            node* r = x->children[idx + 1];
            if (static_cast<int>(r->keys.size()) >= t_) {
                c->keys.push_back(x->keys[idx]);
                c->vals.push_back(x->vals[idx]);
                if (!c->leaf) c->children.push_back(r->children.front());
                x->keys[idx] = r->keys.front();
                x->vals[idx] = r->vals.front();
                r->keys.erase(r->keys.begin());
                r->vals.erase(r->vals.begin());
                if (!r->leaf) r->children.erase(r->children.begin());
                return idx;
            }
        }
        if (idx > 0) {
            merge(x, idx - 1);
            return idx - 1;
        }
        merge(x, idx);
        return idx;
    }

    void remove_impl(node* x, const K& key, bool& removed) {
        int n = static_cast<int>(x->keys.size());
        int idx = 0;
        while (idx < n && x->keys[idx] < key) ++idx;
        if (idx < n && !(key < x->keys[idx])) {
            if (x->leaf) {
                x->keys.erase(x->keys.begin() + idx);
                x->vals.erase(x->vals.begin() + idx);
                removed = true;
                return;
            }
            node* y = x->children[idx];
            node* z = x->children[idx + 1];
            if (static_cast<int>(y->keys.size()) >= t_) {
                K pk; V pv;
                predecessor(y, pk, pv);
                x->keys[idx] = pk;
                x->vals[idx] = pv;
                remove_impl(y, pk, removed);
            } else if (static_cast<int>(z->keys.size()) >= t_) {
                K sk; V sv;
                successor(z, sk, sv);
                x->keys[idx] = sk;
                x->vals[idx] = sv;
                remove_impl(z, sk, removed);
            } else {
                merge(x, idx);
                remove_impl(y, key, removed);
            }
            return;
        }
        if (x->leaf) return; // 未找到
        int child = idx;
        if (static_cast<int>(x->children[child]->keys.size()) == t_ - 1) {
            child = fill(x, child);
        }
        remove_impl(x->children[child], key, removed);
    }

    static void destroy(node* n) {
        if (!n) return;
        for (std::size_t i = 0; i < n->children.size(); ++i) destroy(n->children[i]);
        delete n;
    }

    template <typename F>
    static void inorder_impl(node* n, F& fn) {
        if (!n) return;
        std::size_t i = 0;
        for (; i < n->keys.size(); ++i) {
            if (!n->leaf) inorder_impl(n->children[i], fn);
            fn(n->keys[i], n->vals[i]);
        }
        if (!n->leaf) inorder_impl(n->children[i], fn);
    }

public:
    explicit b_tree(int min_degree = 3) : t_(min_degree < 2 ? 2 : min_degree) {}
    ~b_tree() { clear(); }
    b_tree(const b_tree&) = delete;
    b_tree& operator=(const b_tree&) = delete;

    bool insert(const K& key, const V& val) {
        V tmp;
        if (find(key, tmp)) return false;
        if (!root_) root_ = make_node(true);
        if (full(root_)) {
            node* s = make_node(false);
            s->children.push_back(root_);
            split_child(s, 0);
            root_ = s;
        }
        insert_nonfull(root_, key, val);
        ++size_;
        return true;
    }

    bool find(const K& key, V& out) const {
        node* cur = root_;
        while (cur) {
            int i = 0;
            int n = static_cast<int>(cur->keys.size());
            while (i < n && cur->keys[i] < key) ++i;
            if (i < n && !(key < cur->keys[i])) {
                out = cur->vals[i];
                return true;
            }
            if (cur->leaf) return false;
            cur = cur->children[i];
        }
        return false;
    }

    bool erase(const K& key) {
        if (!root_) return false;
        bool removed = false;
        remove_impl(root_, key, removed);
        if (root_->keys.empty()) {
            node* old = root_;
            root_ = root_->leaf ? nullptr : root_->children[0];
            delete old;
        }
        if (removed) --size_;
        return removed;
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
