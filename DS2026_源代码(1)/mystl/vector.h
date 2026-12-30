#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <initializer_list>

namespace mystl {

// 自编动态数组：连续存储，支持随机访问与自动扩容。
template <typename T>
class vector {
public:
    using value_type = T;
    using size_type = std::size_t;
    using iterator = T*;
    using const_iterator = const T*;

private:
    T* data_ = nullptr;
    size_type size_ = 0;
    size_type cap_ = 0;

    static T* allocate(size_type n) {
        if (n == 0) return nullptr;
        return static_cast<T*>(::operator new(sizeof(T) * n));
    }
    static void deallocate(T* p) {
        if (p) ::operator delete(p);
    }
    static void construct(T* p, const T& v) { new (static_cast<void*>(p)) T(v); }
    static void construct(T* p, T&& v) { new (static_cast<void*>(p)) T(std::move(v)); }
    static void destroy(T* p) { p->~T(); }

    void reallocate(size_type new_cap) {
        T* nd = allocate(new_cap);
        for (size_type i = 0; i < size_; ++i) {
            construct(nd + i, std::move(data_[i]));
            destroy(data_ + i);
        }
        deallocate(data_);
        data_ = nd;
        cap_ = new_cap;
    }

public:
    vector() noexcept = default;

    explicit vector(size_type n) : data_(allocate(n)), size_(n), cap_(n) {
        for (size_type i = 0; i < n; ++i) construct(data_ + i, T());
    }

    vector(size_type n, const T& v) : data_(allocate(n)), size_(n), cap_(n) {
        for (size_type i = 0; i < n; ++i) construct(data_ + i, v);
    }

    vector(std::initializer_list<T> il) {
        reserve(il.size());
        for (const auto& x : il) push_back(x);
    }

    vector(const vector& other) : data_(allocate(other.size_)), size_(other.size_), cap_(other.size_) {
        for (size_type i = 0; i < size_; ++i) construct(data_ + i, other.data_[i]);
    }

    vector(vector&& other) noexcept : data_(other.data_), size_(other.size_), cap_(other.cap_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.cap_ = 0;
    }

    vector& operator=(const vector& other) {
        if (this == &other) return *this;
        clear();
        deallocate(data_);
        data_ = nullptr;
        cap_ = 0;
        data_ = allocate(other.size_);
        size_ = other.size_;
        cap_ = other.size_;
        for (size_type i = 0; i < size_; ++i) construct(data_ + i, other.data_[i]);
        return *this;
    }

    vector& operator=(vector&& other) noexcept {
        if (this == &other) return *this;
        clear();
        deallocate(data_);
        data_ = other.data_;
        size_ = other.size_;
        cap_ = other.cap_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.cap_ = 0;
        return *this;
    }

    ~vector() {
        clear();
        deallocate(data_);
    }

    size_type size() const noexcept { return size_; }
    size_type capacity() const noexcept { return cap_; }
    bool empty() const noexcept { return size_ == 0; }

    T* data() noexcept { return data_; }
    const T* data() const noexcept { return data_; }

    iterator begin() noexcept { return data_; }
    iterator end() noexcept { return data_ + size_; }
    const_iterator begin() const noexcept { return data_; }
    const_iterator end() const noexcept { return data_ + size_; }

    T& operator[](size_type i) { return data_[i]; }
    const T& operator[](size_type i) const { return data_[i]; }

    T& at(size_type i) {
        if (i >= size_) throw std::out_of_range("mystl::vector::at");
        return data_[i];
    }
    const T& at(size_type i) const {
        if (i >= size_) throw std::out_of_range("mystl::vector::at");
        return data_[i];
    }

    T& front() { return data_[0]; }
    const T& front() const { return data_[0]; }
    T& back() { return data_[size_ - 1]; }
    const T& back() const { return data_[size_ - 1]; }

    void clear() noexcept {
        for (size_type i = 0; i < size_; ++i) destroy(data_ + i);
        size_ = 0;
    }

    void reserve(size_type new_cap) {
        if (new_cap <= cap_) return;
        reallocate(new_cap);
    }

    void shrink_to_fit() {
        if (size_ < cap_) reallocate(size_);
    }

    void resize(size_type n) {
        if (n < size_) {
            for (size_type i = n; i < size_; ++i) destroy(data_ + i);
            size_ = n;
        } else if (n > size_) {
            reserve(n);
            for (size_type i = size_; i < n; ++i) construct(data_ + i, T());
            size_ = n;
        }
    }

    void resize(size_type n, const T& v) {
        if (n < size_) {
            for (size_type i = n; i < size_; ++i) destroy(data_ + i);
            size_ = n;
        } else if (n > size_) {
            reserve(n);
            for (size_type i = size_; i < n; ++i) construct(data_ + i, v);
            size_ = n;
        }
    }

    void push_back(const T& v) {
        if (size_ == cap_) reserve(cap_ ? cap_ * 2 : 4);
        construct(data_ + size_, v);
        ++size_;
    }

    void push_back(T&& v) {
        if (size_ == cap_) reserve(cap_ ? cap_ * 2 : 4);
        construct(data_ + size_, std::move(v));
        ++size_;
    }

    void pop_back() {
        if (size_ == 0) throw std::out_of_range("mystl::vector::pop_back");
        --size_;
        destroy(data_ + size_);
    }

    iterator insert(iterator pos, const T& v) {
        size_type idx = static_cast<size_type>(pos - data_);
        if (idx > size_) throw std::out_of_range("mystl::vector::insert");
        if (size_ == cap_) reserve(cap_ ? cap_ * 2 : 4);
        for (size_type i = size_; i > idx; --i) {
            construct(data_ + i, std::move(data_[i - 1]));
            destroy(data_ + (i - 1));
        }
        construct(data_ + idx, v);
        ++size_;
        return data_ + idx;
    }

    iterator erase(iterator pos) {
        size_type idx = static_cast<size_type>(pos - data_);
        if (idx >= size_) throw std::out_of_range("mystl::vector::erase");
        for (size_type i = idx; i + 1 < size_; ++i) {
            data_[i] = std::move(data_[i + 1]);
        }
        --size_;
        destroy(data_ + size_);
        return data_ + idx;
    }

    void swap(vector& other) noexcept {
        T* d = data_; data_ = other.data_; other.data_ = d;
        size_type s = size_; size_ = other.size_; other.size_ = s;
        size_type c = cap_; cap_ = other.cap_; other.cap_ = c;
    }
};

} // namespace mystl
