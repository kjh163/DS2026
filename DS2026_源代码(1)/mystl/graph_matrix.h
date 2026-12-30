#pragma once

#include <cstddef>
#include <stdexcept>
#include "vector.h"
#include "queue.h"
#include "heap.h"

namespace mystl {

// 自编邻接矩阵图，支持无向/有向、增删边、BFS 最少路段、Dijkstra 最短距离。
template <typename W>
class graph_matrix {
    int n_;
    W inf_;
    bool directed_;
    vector<W> mat_;

public:
    graph_matrix(int n, W inf, bool directed = false)
        : n_(n), inf_(inf), directed_(directed), mat_(static_cast<std::size_t>(n) * n, inf) {
        if (n_ < 0) throw std::invalid_argument("mystl::graph_matrix::n");
        for (int i = 0; i < n_; ++i) mat_[static_cast<std::size_t>(i) * n_ + i] = W(0);
    }

    int vertex_count() const { return n_; }
    W inf() const { return inf_; }

    W weight(int u, int v) const {
        return mat_[static_cast<std::size_t>(u) * n_ + v];
    }

    bool has_edge(int u, int v) const {
        return weight(u, v) != inf_ && u != v;
    }

    void add_edge(int u, int v, W w) {
        if (u < 0 || v < 0 || u >= n_ || v >= n_) throw std::out_of_range("mystl::graph_matrix::add_edge");
        mat_[static_cast<std::size_t>(u) * n_ + v] = w;
        if (!directed_) mat_[static_cast<std::size_t>(v) * n_ + u] = w;
    }

    void remove_edge(int u, int v) {
        if (u < 0 || v < 0 || u >= n_ || v >= n_) throw std::out_of_range("mystl::graph_matrix::remove_edge");
        mat_[static_cast<std::size_t>(u) * n_ + v] = inf_;
        if (!directed_) mat_[static_cast<std::size_t>(v) * n_ + u] = inf_;
    }

    // BFS 求最少路段路径。找到返回 true 并填充 parent（源点 parent=-1）。
    bool bfs_shortest(int s, int t, vector<int>& parent, int& segments) const {
        parent.resize(n_);
        for (int i = 0; i < n_; ++i) parent[i] = -1;
        vector<char> visited(n_, 0);
        queue<int> q;
        q.push(s);
        visited[s] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (u == t) break;
            for (int v = 0; v < n_; ++v) {
                if (!visited[v] && has_edge(u, v)) {
                    visited[v] = 1;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
        if (!visited[t]) return false;
        if (s == t) { segments = 0; return true; }
        int segs = 0;
        for (int x = t; x != s; x = parent[x]) ++segs;
        segments = segs;
        return true;
    }

    // Dijkstra 求最短距离。找到返回 true 并填充 parent、dist。
    bool dijkstra_shortest(int s, int t, vector<int>& parent, vector<W>& dist) const {
        struct item {
            W d;
            int v;
        };
        struct cmp {
            bool operator()(const item& a, const item& b) const { return a.d > b.d; }
        };
        parent.resize(n_);
        dist.resize(n_);
        for (int i = 0; i < n_; ++i) {
            parent[i] = -1;
            dist[i] = inf_;
        }
        dist[s] = W(0);
        priority_queue<item, cmp> pq;
        pq.push(item{W(0), s});
        while (!pq.empty()) {
            item cur = pq.top();
            pq.pop();
            if (cur.d != dist[cur.v]) continue;
            if (cur.v == t) break;
            for (int v = 0; v < n_; ++v) {
                if (cur.v == v) continue;
                W w = weight(cur.v, v);
                if (w == inf_) continue;
                if (cur.d + w < dist[v]) {
                    dist[v] = cur.d + w;
                    parent[v] = cur.v;
                    pq.push(item{dist[v], v});
                }
            }
        }
        return dist[t] != inf_;
    }
};

} // namespace mystl
