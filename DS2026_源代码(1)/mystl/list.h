#pragma once

#include <cstddef>
#include <stdexcept>

namespace mystl {

// 自编双向链表：带头尾哨兵，O(1) 头尾插入删除。
template <typename T>
class list {
public:
    struct node {
        T value;
        node* prev;
        node* next;
    };

    class iterator {
        node* p_;
    public:
        explicit iterator(node* p = nullptr) : p_(p) {}
        T& operator*() { return p_->value; }
        const T& operator*() const { return p_->value; }
        T* operator->() { return &p_->value; }
        iterator& operator++() { p_ = p_->next; return *this; }
        iterator operator++(int) { iterator t = *this; p_ = p_->next; return t; }
        iterator& operator--() { p_ = p_->prev; return *this; }
        bool operator==(const iterator& o) const { return p_ == o.p_; }
        bool operator!=(const iterator& o) const { return p_ != o.p_; }
        node* raw() const { return p_; }
    };

    using const_iterator = iterator;

private:
    node* head_;
    node* tail_;
    std::size_t size_;

    void init() {
        head_ = new node{T(), nullptr, nullptr};
        tail_ = new node{T(), nullptr, nullptr};
        head_->next = tail_;
        tail_->prev = head_;
        size_ = 0;
    }

    void link_before(node* pos, node* n) {
        n->prev = pos->prev;
        n->next = pos;
        pos->prev->next = n;
        pos->prev = n;
        ++size_;
    }

public:
    list() { init(); }

    list(const list& other) {
        init();
        for (node* p = other.head_->next; p != other.tail_; p = p->next) push_back(p->value);
    }

    list& operator=(const list& other) {
        if (this == &other) return *this;
        clear();
        for (node* p = other.head_->next; p != other.tail_; p = p->next) push_back(p->value);
        return *this;
    }

    ~list() {
        clear();
        delete head_;
        delete tail_;
    }

    iterator begin() { return iterator(head_->next); }
    iterator end() { return iterator(tail_); }
    iterator begin() const { return iterator(head_->next); }
    iterator end() const { return iterator(tail_); }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }

    void push_back(const T& v) { link_before(tail_, new node{v, nullptr, nullptr}); }
    void push_front(const T& v) { link_before(head_->next, new node{v, nullptr, nullptr}); }

    void pop_back() {
        if (empty()) throw std::out_of_range("mystl::list::pop_back");
        erase(iterator(tail_->prev));
    }
    void pop_front() {
        if (empty()) throw std::out_of_range("mystl::list::pop_front");
        erase(iterator(head_->next));
    }

    iterator insert(iterator pos, const T& v) {
        node* n = new node{v, nullptr, nullptr};
        link_before(pos.raw(), n);
        return iterator(n);
    }

    iterator erase(iterator pos) {
        node* n = pos.raw();
        if (n == head_ || n == tail_) throw std::out_of_range("mystl::list::erase");
        n->prev->next = n->next;
        n->next->prev = n->prev;
        iterator nxt(n->next);
        delete n;
        --size_;
        return nxt;
    }

    T& front() { return head_->next->value; }
    const T& front() const { return head_->next->value; }
    T& back() { return tail_->prev->value; }
    const T& back() const { return tail_->prev->value; }

    void clear() {
        node* p = head_->next;
        while (p != tail_) {
            node* n = p->next;
            delete p;
            p = n;
        }
        head_->next = tail_;
        tail_->prev = head_;
        size_ = 0;
    }
};

} // namespace mystl
