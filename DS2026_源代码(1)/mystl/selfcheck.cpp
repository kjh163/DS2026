// mystl 自检程序：覆盖全部自编容器与核心数据结构。
// 编译（仓库根目录，VS 环境）：
//   cl /std:c++17 /utf-8 /EHsc /I mystl /Fe:selfcheck.exe mystl\selfcheck.cpp
#include <cstdio>
#include <string>
#include "vector.h"
#include "list.h"
#include "deque.h"
#include "stack.h"
#include "queue.h"
#include "bitset.h"
#include "binary_tree.h"
#include "heap.h"
#include "leftist_heap.h"
#include "graph_matrix.h"
#include "graph_list.h"
#include "bst.h"
#include "avl_tree.h"
#include "splay_tree.h"
#include "rb_tree.h"
#include "b_tree.h"
#include "hash_table.h"
#include "skip_list.h"
#include "sort.h"

static int failures = 0;
#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond);          \
            ++failures;                                                          \
        }                                                                        \
    } while (0)

static bool sorted_asc(const mystl::vector<int>& v) {
    for (std::size_t i = 1; i < v.size(); ++i)
        if (v[i] < v[i - 1]) return false;
    return true;
}

static void test_linear() {
    mystl::vector<int> v;
    for (int i = 0; i < 10; ++i) v.push_back(i);
    v.insert(v.begin() + 5, 99);
    CHECK(v.size() == 11 && v[5] == 99 && v[10] == 9);
    v.erase(v.begin() + 5);
    CHECK(v.size() == 10 && v[5] == 5);
    v[2] = 77;
    CHECK(v[2] == 77);

    mystl::list<int> l;
    l.push_back(1); l.push_back(2); l.push_front(0);
    CHECK(l.size() == 3 && l.front() == 0 && l.back() == 2);
    l.pop_front(); l.pop_back();
    CHECK(l.size() == 1 && l.front() == 1);

    mystl::deque<int> d;
    d.push_back(2); d.push_front(1); d.push_back(3);
    CHECK(d.size() == 3 && d.front() == 1 && d.back() == 3);
    d.pop_front(); d.pop_back();
    CHECK(d.size() == 1 && d.back() == 2);

    mystl::stack<int> s;
    s.push(1); s.push(2);
    CHECK(s.top() == 2 && s.size() == 2);
    s.pop();
    CHECK(s.top() == 1);

    mystl::queue<int> q;
    q.push(1); q.push(2);
    CHECK(q.front() == 1 && q.back() == 2);
    q.pop();
    CHECK(q.front() == 2);

    mystl::bitset<70> bs;
    bs.set(0); bs.set(69);
    CHECK(bs.test(0) && bs.test(69) && !bs.test(35) && bs.count() == 2);
    bs.flip(35);
    CHECK(bs.test(35) && bs.count() == 3);
    bs.reset(0);
    CHECK(!bs.test(0));
}

static void test_tree_and_heap() {
    mystl::binary_tree<int> bt;
    int r = bt.create_node(1), a = bt.create_node(2), b = bt.create_node(3);
    bt.set_left(r, a); bt.set_right(r, b);
    int pre[3]; int k = 0;
    bt.preorder(r, [&](int, int x) { pre[k++] = x; });
    CHECK(k == 3 && pre[0] == 1 && pre[1] == 2 && pre[2] == 3);

    mystl::priority_queue<int> pq;
    int vals[] = {5, 1, 4, 2, 3};
    for (int x : vals) pq.push(x);
    int expect[] = {5, 4, 3, 2, 1};
    for (int x : expect) { CHECK(pq.top() == x); pq.pop(); }

    mystl::leftist_heap<int, mystl::greater<int>> lh; // greater 使 1 优先级最高（小顶堆）
    for (int x : vals) lh.push(x);
    for (int x : expect) {
        int e = 6 - x; // 小顶堆依次弹出 1..5
        CHECK(lh.top() == e);
        lh.pop();
    }
}

template <typename Tree>
static void test_search_tree(const char* name) {
    (void)name;
    Tree t;
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 55, 65, 75, 85};
    for (int k : keys) CHECK(t.insert(k, k * 10));
    CHECK(!t.insert(50, 0)); // 重复键
    CHECK(t.size() == 13);
    int prev = -1;
    t.inorder([&](int k, int) { CHECK(k > prev); prev = k; });
    CHECK(prev == 85);
    int out = 0;
    CHECK(t.find(45, out) && out == 450);
    CHECK(!t.find(99, out));
    int del[] = {50, 30, 70, 20, 85, 75, 60, 45};
    for (int k : del) CHECK(t.erase(k));
    CHECK(!t.erase(50));
    CHECK(t.size() == 5);
    prev = -1;
    t.inorder([&](int k, int) { CHECK(k > prev); prev = k; });
    CHECK(t.find(40, out) && out == 400);
}

static void test_btree() {
    mystl::b_tree<int, int> bt(3);
    for (int i = 1; i <= 200; ++i) CHECK(bt.insert(i * 7 % 211, i));
    CHECK(bt.size() == 200);
    int prev = -1;
    bt.inorder([&](int k, int) { CHECK(k > prev); prev = k; });
    int out = 0;
    CHECK(bt.find(70, out));
    for (int i = 1; i <= 200; i += 2) CHECK(bt.erase(i * 7 % 211));
    CHECK(bt.size() == 100);
    // B 树删除后再验证有序与前缀范围
    prev = -1;
    bt.inorder([&](int k, int) { CHECK(k > prev); prev = k; });
    CHECK(bt.find(70, out) && out == 10);
    CHECK(!bt.find(7, out));
}

static void test_hash_and_skip() {
    mystl::hash_table<std::string, int> ht;
    for (int i = 0; i < 500; ++i) ht.insert("k" + std::to_string(i), i);
    CHECK(ht.size() == 500);
    CHECK(!ht.insert("k10", 1));
    int out = 0;
    CHECK(ht.find("k499", out) && out == 499);
    CHECK(ht.erase("k10") && !ht.find("k10", out));
    CHECK(ht.size() == 499);

    mystl::skip_list<int, int> sl;
    for (int i = 0; i < 2000; ++i) CHECK(sl.insert((i * 37) % 2003, i));
    CHECK(sl.size() == 2000);
    int prev = -1;
    sl.inorder([&](int k, int) { CHECK(k > prev); prev = k; });
    CHECK(sl.find(2002, out));
    CHECK(sl.erase(2002) && !sl.find(2002, out));
    CHECK(sl.size() == 1999);
}

static void test_graph() {
    mystl::graph_matrix<int> g(5, 1000000);
    g.add_edge(0, 1, 2); g.add_edge(1, 2, 3); g.add_edge(0, 2, 10); g.add_edge(2, 3, 1);
    mystl::vector<int> parent; int seg = 0;
    CHECK(g.bfs_shortest(0, 3, parent, seg) && seg == 2); // 0-2-3
    mystl::vector<int> dist;
    CHECK(g.dijkstra_shortest(0, 3, parent, dist) && dist[3] == 6); // 0-1-2-3
    g.remove_edge(1, 2);
    CHECK(g.bfs_shortest(0, 3, parent, seg) && seg == 2);
    CHECK(g.dijkstra_shortest(0, 3, parent, dist) && dist[3] == 11);
    g.remove_edge(2, 3);
    CHECK(!g.bfs_shortest(0, 3, parent, seg));
    CHECK(!g.dijkstra_shortest(0, 3, parent, dist));

    mystl::graph_list<int> gl(5, 1000000);
    gl.add_edge(0, 1, 2); gl.add_edge(1, 2, 3); gl.add_edge(0, 2, 10); gl.add_edge(2, 3, 1);
    CHECK(gl.bfs_shortest(0, 3, parent, seg) && seg == 2);
    CHECK(gl.dijkstra_shortest(0, 3, parent, dist) && dist[3] == 6);
}

static void test_sort() {
    mystl::vector<int> base;
    int seed = 1234567;
    for (int i = 0; i < 500; ++i) {
        seed = (seed * 1103515245 + 12345) & 0x7fffffff;
        base.push_back(seed % 1000);
    }
    mystl::less<int> cmp;
    mystl::sort_stats st;

    mystl::vector<int> a = base; mystl::insertion_sort(a, cmp, &st); CHECK(sorted_asc(a));
    a = base; st = {}; mystl::shell_sort(a, cmp, &st); CHECK(sorted_asc(a) && a.size() == 500);
    a = base; st = {}; mystl::quick_sort(a, cmp, &st); CHECK(sorted_asc(a));
    a = base; st = {}; mystl::merge_sort(a, cmp, &st); CHECK(sorted_asc(a));
    a = base; st = {}; mystl::heap_sort(a, cmp, &st); CHECK(sorted_asc(a));
    // 全相等、已排序、逆序边界
    for (int tri = 0; tri < 3; ++tri) {
        mystl::vector<int> t;
        for (int i = 0; i < 100; ++i) t.push_back(tri == 0 ? 5 : (tri == 1 ? i : 99 - i));
        mystl::vector<int> t2 = t, t3 = t, t4 = t, t5 = t;
        mystl::insertion_sort(t, cmp); mystl::shell_sort(t2, cmp); mystl::quick_sort(t3, cmp);
        mystl::merge_sort(t4, cmp); mystl::heap_sort(t5, cmp);
        CHECK(sorted_asc(t) && sorted_asc(t2) && sorted_asc(t3) && sorted_asc(t4) && sorted_asc(t5));
    }
}

int main() {
    test_linear();
    test_tree_and_heap();
    test_search_tree<mystl::bst<int, int>>("bst");
    test_search_tree<mystl::avl_tree<int, int>>("avl");
    test_search_tree<mystl::splay_tree<int, int>>("splay");
    test_search_tree<mystl::rb_tree<int, int>>("rb");
    test_btree();
    test_hash_and_skip();
    test_graph();
    test_sort();
    if (failures == 0) std::printf("mystl selfcheck: ALL PASSED\n");
    else std::printf("mystl selfcheck: %d FAILURES\n", failures);
    return failures == 0 ? 0 : 1;
}
