#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace mystl {

// 自编双端队列：环形缓冲区实现，头尾 O(1) 插入删除。
template <typename T>
class deque {
    T* buf_ = nullptr;
    std::size_t cap_ = 0;
    std::size_t head_ = 0;
    std::size_t size_ = 0;

    static T* allocate(std::size_t n) {
        if (n == 0) return nullptr;
        return static_cast<T*>(::operator new(sizeof(T) * n));
    }
    static void deallocate(T* p) { if (p) ::operator delete(p); }
    static void construct(T* p, const T& v) { new (static_cast<void*>(p)) T(v); }
    static void destroy(T* p) { p->~T(); }

    void expand() {
        std::size_t new_cap = cap_ ? cap_ * 2 : 8;
        T* nb = allocate(new_cap);
        for (std::size_t i = 0; i < size_; ++i) {
            construct(nb + i, buf_[(head_ + i) % cap_]);
            destroy(buf_ + ((head_ + i) % cap_));
        }
        deallocate(buf_);
        buf_ = nb;
        cap_ = new_cap;
        head_ = 0;
    }

public:
    deque() = default;

    deque(const deque& other) : cap_(other.cap_), size_(other.size_) {
        buf_ = allocate(cap_);
        for (std::size_t i = 0; i < size_; ++i) construct(buf_ + i, other.buf_[(other.head_ + i) % other.cap_]);
    }

    deque& operator=(const deque& other) {
        if (this == &other) return *this;
        clear();
        deallocate(buf_);
        buf_ = allocate(other.cap_);
        cap_ = other.cap_;
        size_ = other.size_;
        head_ = 0;
        for (std::size_t i = 0; i < size_; ++i) construct(buf_ + i, other.buf_[(other.head_ + i) % other.cap_]);
        return *this;
    }

    ~deque() {
        clear();
        deallocate(buf_);
    }

    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void clear() {
        for (std::size_t i = 0; i < size_; ++i) destroy(buf_ + ((head_ + i) % cap_));
        size_ = 0;
        head_ = 0;
    }

    void push_back(const T& v) {
        if (size_ == cap_) expand();
        construct(buf_ + ((head_ + size_) % cap_), v);
        ++size_;
    }

    void push_front(const T& v) {
        if (size_ == cap_) expand();
        head_ = (head_ + cap_ - 1) % cap_;
        construct(buf_ + head_, v);
        ++size_;
    }

    void pop_back() {
        if (empty()) throw std::out_of_range("mystl::deque::pop_back");
        --size_;
        destroy(buf_ + ((head_ + size_) % cap_));
    }

    void pop_front() {
        if (empty()) throw std::out_of_range("mystl::deque::pop_front");
        destroy(buf_ + head_);
        head_ = (head_ + 1) % cap_;
        --size_;
    }

    T& front() { return buf_[head_]; }
    const T& front() const { return buf_[head_]; }
    T& back() { return buf_[(head_ + size_ - 1) % cap_]; }
    const T& back() const { return buf_[(head_ + size_ - 1) % cap_]; }

    T& operator[](std::size_t i) { return buf_[(head_ + i) % cap_]; }
    const T& operator[](std::size_t i) const { return buf_[(head_ + i) % cap_]; }
};

} // namespace mystl
