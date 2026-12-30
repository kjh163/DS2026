#pragma once

#include <cstddef>
#include <type_traits>
#include "vector.h"

namespace mystl {

// 自编散列表（拉链法），负载因子超过 0.75 时自动翻倍扩容。
template <typename K, typename V>
class hash_table {
    struct entry {
        K key;
        V val;
    };
    struct chain_node {
        entry e;
        chain_node* next;
    };

    mystl::vector<chain_node*> buckets_;
    std::size_t size_ = 0;

    static std::size_t hash_key(const K& k) {
        if constexpr (std::is_integral_v<K>) {
            unsigned long long x = static_cast<unsigned long long>(k);
            x ^= x >> 33;
            x *= 0xff51afd7ed558ccdULL;
            x ^= x >> 33;
            return static_cast<std::size_t>(x);
        } else {
            std::size_t h = 1469598103934665603ULL;
            for (unsigned char c : k) {
                h ^= static_cast<std::size_t>(c);
                h *= 1099511628211ULL;
            }
            return h;
        }
    }

    chain_node* find_node(const K& key) const {
        if (buckets_.empty()) return nullptr;
        std::size_t h = hash_key(key) % buckets_.size();
        chain_node* p = buckets_[h];
        while (p) {
            if (p->e.key == key) return p;
            p = p->next;
        }
        return nullptr;
    }

    void rehash(std::size_t new_cap) {
        mystl::vector<chain_node*> nb(new_cap, nullptr);
        for (std::size_t i = 0; i < buckets_.size(); ++i) {
            chain_node* p = buckets_[i];
            while (p) {
                chain_node* nxt = p->next;
                std::size_t h = hash_key(p->e.key) % new_cap;
                p->next = nb[h];
                nb[h] = p;
                p = nxt;
            }
        }
        buckets_.swap(nb);
    }

public:
    hash_table() { buckets_ = mystl::vector<chain_node*>(16, nullptr); }
    ~hash_table() { clear(); }
    hash_table(const hash_table&) = delete;
    hash_table& operator=(const hash_table&) = delete;

    bool insert(const K& key, const V& val) {
        if (find_node(key)) return false;
        if ((size_ + 1) * 4 > buckets_.size() * 3) rehash(buckets_.size() * 2);
        std::size_t h = hash_key(key) % buckets_.size();
        chain_node* n = new chain_node{entry{key, val}, buckets_[h]};
        buckets_[h] = n;
        ++size_;
        return true;
    }

    bool find(const K& key, V& out) const {
        chain_node* n = find_node(key);
        if (!n) return false;
        out = n->e.val;
        return true;
    }

    bool erase(const K& key) {
        if (buckets_.empty()) return false;
        std::size_t h = hash_key(key) % buckets_.size();
        chain_node** pp = &buckets_[h];
        while (*pp) {
            if ((*pp)->e.key == key) {
                chain_node* old = *pp;
                *pp = old->next;
                delete old;
                --size_;
                return true;
            }
            pp = &(*pp)->next;
        }
        return false;
    }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }

    void clear() {
        for (std::size_t i = 0; i < buckets_.size(); ++i) {
            chain_node* p = buckets_[i];
            while (p) {
                chain_node* nxt = p->next;
                delete p;
                p = nxt;
            }
            buckets_[i] = nullptr;
        }
        size_ = 0;
    }
};

} // namespace mystl
