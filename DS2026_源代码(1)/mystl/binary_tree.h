#pragma once

#include <cstddef>
#include <stdexcept>
#include "vector.h"
#include "stack.h"
#include "queue.h"

namespace mystl {

// 自编二叉树（顺序存储节点，便于静态遍历与哈夫曼树建树）
template <typename T>
struct binary_tree_node {
    T value;
    int left;
    int right;
    int parent;
};

template <typename T>
class binary_tree {
    vector<binary_tree_node<T>> nodes_;
    int root_ = -1;

public:
    binary_tree() = default;

    int create_node(const T& v) {
        nodes_.push_back(binary_tree_node<T>{v, -1, -1, -1});
        return static_cast<int>(nodes_.size()) - 1;
    }

    void set_left(int parent, int child) {
        nodes_[parent].left = child;
        if (child >= 0) nodes_[child].parent = parent;
    }
    void set_right(int parent, int child) {
        nodes_[parent].right = child;
        if (child >= 0) nodes_[child].parent = parent;
    }
    int root() const { return root_; }
    void set_root(int r) { root_ = r; }

    int node_count() const { return static_cast<int>(nodes_.size()); }
    const binary_tree_node<T>& node(int i) const { return nodes_[i]; }
    binary_tree_node<T>& node(int i) { return nodes_[i]; }

    void clear() {
        nodes_.clear();
        root_ = -1;
    }

    // 前序（根左右）迭代遍历
    template <typename F>
    void preorder(int root, F fn) const {
        if (root < 0) return;
        stack<int> st;
        st.push(root);
        while (!st.empty()) {
            int u = st.top();
            st.pop();
            fn(u, nodes_[u].value);
            if (nodes_[u].right >= 0) st.push(nodes_[u].right);
            if (nodes_[u].left >= 0) st.push(nodes_[u].left);
        }
    }

    // 中序（左根右）迭代遍历
    template <typename F>
    void inorder(int root, F fn) const {
        stack<int> st;
        int cur = root;
        while (cur >= 0 || !st.empty()) {
            while (cur >= 0) {
                st.push(cur);
                cur = nodes_[cur].left;
            }
            int u = st.top();
            st.pop();
            fn(u, nodes_[u].value);
            cur = nodes_[u].right;
        }
    }

    // 后序（左右根）迭代遍历：借助前一访问节点
    template <typename F>
    void postorder(int root, F fn) const {
        if (root < 0) return;
        stack<int> st;
        st.push(root);
        int last = -1;
        while (!st.empty()) {
            int u = st.top();
            int l = nodes_[u].left;
            int r = nodes_[u].right;
            bool left_done = (l < 0) || (last == l);
            bool right_done = (r < 0) || (last == r);
            if (left_done && right_done) {
                st.pop();
                fn(u, nodes_[u].value);
                last = u;
            } else {
                if (!right_done) st.push(r);
                if (!left_done) st.push(l);
            }
        }
    }

    // 层序遍历
    template <typename F>
    void level_order(int root, F fn) const {
        if (root < 0) return;
        queue<int> q;
        q.push(root);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            fn(u, nodes_[u].value);
            if (nodes_[u].left >= 0) q.push(nodes_[u].left);
            if (nodes_[u].right >= 0) q.push(nodes_[u].right);
        }
    }
};

} // namespace mystl
