#pragma once

#include <cstddef>
#include "vector.h"
#include "util.h"

namespace mystl {

// 自编跳表：有序链表 + 多级索引，查找/插入/删除期望 O(log n)。
template <typename K, typename V, typename Compare = mystl::less<K>>
class skip_list {
    struct node {
        K key;
        V val;
        mystl::vector<node*> next;
        node(const K& k, const V& v, int level) : key(k), val(v), next(level + 1, nullptr) {}
    };

    static constexpr int MAX_LEVEL = 16;
    node* head_;
    int level_;
    std::size_t size_ = 0;
    Compare cmp_;
    unsigned long long rng_state_ = 0x9e3779b97f4a7c15ULL;

    int random_level() {
        int l = 0;
        while (l < MAX_LEVEL) {
            rng_state_ ^= rng_state_ << 13;
            rng_state_ ^= rng_state_ >> 7;
            rng_state_ ^= rng_state_ << 17;
            if ((rng_state_ & 1ULL) == 0) break;
            ++l;
        }
        return l;
    }

    static bool eq(const K& a, const K& b) { return !(a < b) && !(b < a); }

public:
    skip_list() : head_(nullptr), level_(0) {
        head_ = new node(K{}, V{}, MAX_LEVEL);
    }
    ~skip_list() { clear(); delete head_; }
    skip_list(const skip_list&) = delete;
    skip_list& operator=(const skip_list&) = delete;

    bool insert(const K& key, const V& val) {
        mystl::vector<node*> update(MAX_LEVEL + 1, nullptr);
        node* x = head_;
        for (int i = level_; i >= 0; --i) {
            while (x->next[i] && cmp_(x->next[i]->key, key)) x = x->next[i];
            update[i] = x;
        }
        if (x->next[0] && eq(x->next[0]->key, key)) return false;
        int l = random_level();
        if (l > level_) {
            for (int i = level_ + 1; i <= l; ++i) update[i] = head_;
            level_ = l;
        }
        node* n = new node(key, val, l);
        for (int i = 0; i <= l; ++i) {
            n->next[i] = update[i]->next[i];
            update[i]->next[i] = n;
        }
        ++size_;
        return true;
    }

    bool find(const K& key, V& out) const {
        node* x = head_;
        for (int i = level_; i >= 0; --i) {
            while (x->next[i] && cmp_(x->next[i]->key, key)) x = x->next[i];
        }
        x = x->next[0];
        if (x && eq(x->key, key)) {
            out = x->val;
            return true;
        }
        return false;
    }

    bool erase(const K& key) {
        mystl::vector<node*> update(MAX_LEVEL + 1, nullptr);
        node* x = head_;
        for (int i = level_; i >= 0; --i) {
            while (x->next[i] && cmp_(x->next[i]->key, key)) x = x->next[i];
            update[i] = x;
        }
        node* target = x->next[0];
        if (!target || !eq(target->key, key)) return false;
        for (int i = 0; i <= level_; ++i) {
            if (update[i]->next[i] == target) update[i]->next[i] = target->next[i];
        }
        delete target;
        while (level_ > 0 && head_->next[level_] == nullptr) --level_;
        --size_;
        return true;
    }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }

    void clear() {
        node* p = head_->next[0];
        while (p) {
            node* nxt = p->next[0];
            delete p;
            p = nxt;
        }
        for (int i = 0; i <= MAX_LEVEL; ++i) head_->next[i] = nullptr;
        level_ = 0;
        size_ = 0;
    }

    template <typename F>
    void inorder(F fn) const {
        node* p = head_->next[0];
        while (p) {
            fn(p->key, p->val);
            p = p->next[0];
        }
    }
};

} // namespace mystl
