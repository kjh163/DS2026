#pragma once

#include <cstddef>
#include <stdexcept>
#include "vector.h"
#include "queue.h"
#include "heap.h"

namespace mystl {

// 自编邻接表图（选做对照用），按边表存储并支持 BFS 与 Dijkstra。
template <typename W>
class graph_list {
public:
    struct edge {
        int to;
        W w;
    };

private:
    int n_;
    W inf_;
    bool directed_;
    vector<vector<edge>> adj_;

public:
    graph_list(int n, W inf, bool directed = false) : n_(n), inf_(inf), directed_(directed), adj_(n) {
        if (n_ < 0) throw std::invalid_argument("mystl::graph_list::n");
    }

    int vertex_count() const { return n_; }

    void add_edge(int u, int v, W w) {
        if (u < 0 || v < 0 || u >= n_ || v >= n_) throw std::out_of_range("mystl::graph_list::add_edge");
        adj_[u].push_back(edge{v, w});
        if (!directed_) adj_[v].push_back(edge{u, w});
    }

    // 返回从 u 到 v 的边权，不存在返回 inf
    W weight(int u, int v) const {
        for (std::size_t i = 0; i < adj_[u].size(); ++i) {
            if (adj_[u][i].to == v) return adj_[u][i].w;
        }
        return inf_;
    }

    bool remove_edge(int u, int v) {
        bool found = false;
        vector<edge>& a = adj_[u];
        for (std::size_t i = 0; i < a.size();) {
            if (a[i].to == v) {
                for (std::size_t j = i; j + 1 < a.size(); ++j) a[j] = a[j + 1];
                a.pop_back();
                found = true;
            } else {
                ++i;
            }
        }
        if (!directed_) {
            vector<edge>& b = adj_[v];
            for (std::size_t i = 0; i < b.size();) {
                if (b[i].to == u) {
                    for (std::size_t j = i; j + 1 < b.size(); ++j) b[j] = b[j + 1];
                    b.pop_back();
                } else {
                    ++i;
                }
            }
        }
        return found;
    }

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
            for (std::size_t i = 0; i < adj_[u].size(); ++i) {
                int v = adj_[u][i].to;
                if (!visited[v]) {
                    visited[v] = 1;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
        if (!visited[t]) return false;
        int segs = 0;
        for (int x = t; x != s; x = parent[x]) ++segs;
        segments = segs;
        return true;
    }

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
            for (std::size_t i = 0; i < adj_[cur.v].size(); ++i) {
                const edge& e = adj_[cur.v][i];
                if (cur.d + e.w < dist[e.to]) {
                    dist[e.to] = cur.d + e.w;
                    parent[e.to] = cur.v;
                    pq.push(item{dist[e.to], e.to});
                }
            }
        }
        return dist[t] != inf_;
    }
};

} // namespace mystl
