// 实验四 百万条计量检测记录排序
// 自编向量上实现希尔/快速/归并/堆排序，可选直接插入对照；
// 支持小样演示、自定义文件、九份基准（--bench，每组 3 次取中位数）与结果导出。
// 用法：main（小样演示 + 百万条汇总）
//       main --bench（九份基准，结果写入 exp/exp4/output/）
//       main <输入文件> [输出文件]（自定义输入，按绝对误差升序导出）
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "sort.h"
#include "vector.h"

struct Record {
    int id;
    int station;
    int err;
};

struct AbsCmp {
    bool operator()(const Record& a, const Record& b) const {
        int aa = a.err < 0 ? -a.err : a.err;
        int bb = b.err < 0 ? -b.err : b.err;
        if (aa != bb) return aa < bb;
        return a.id < b.id;
    }
};

struct Summary {
    long long n = 0;
    long long p50 = 0, p95 = 0, p99 = 0, max_abs = 0, outliers = 0;
};

struct ExpectedRow {
    long long n;
    long long p50, p95, p99, max_abs, outliers;
};

static bool read_records(const std::string& path, mystl::vector<Record>& v, long long& n_out) {
    std::ifstream in(path);
    if (!in) return false;
    long long n = 0;
    if (!(in >> n) || n < 0) return false;
    v.clear();
    v.reserve(static_cast<std::size_t>(n));
    for (long long i = 0; i < n; ++i) {
        Record r;
        if (!(in >> r.id >> r.station >> r.err)) return false;
        v.push_back(r);
    }
    n_out = n;
    return true;
}

static std::size_t percentile_pos(long long n, long long num, long long den) {
    return static_cast<std::size_t>((num * n + den - 1) / den); // 1-based ceil(p*n)
}

static Summary compute_summary(const mystl::vector<Record>& a) {
    Summary s;
    s.n = static_cast<long long>(a.size());
    if (s.n == 0) return s;
    s.p50 = a[percentile_pos(s.n, 50, 100) - 1].err < 0 ? -a[percentile_pos(s.n, 50, 100) - 1].err
                                                         : a[percentile_pos(s.n, 50, 100) - 1].err;
    s.p95 = a[percentile_pos(s.n, 95, 100) - 1].err < 0 ? -a[percentile_pos(s.n, 95, 100) - 1].err
                                                         : a[percentile_pos(s.n, 95, 100) - 1].err;
    s.p99 = a[percentile_pos(s.n, 99, 100) - 1].err < 0 ? -a[percentile_pos(s.n, 99, 100) - 1].err
                                                         : a[percentile_pos(s.n, 99, 100) - 1].err;
    for (std::size_t i = 0; i < a.size(); ++i) {
        int e = a[i].err < 0 ? -a[i].err : a[i].err;
        if (e > s.max_abs) s.max_abs = e;
        if (e > 100) ++s.outliers;
    }
    return s;
}

static void print_summary(const Summary& s) {
    std::cout << "n=" << s.n << " P50=" << s.p50 << " P95=" << s.p95 << " P99=" << s.p99
              << " MAX=" << s.max_abs << " OUT=" << s.outliers << "\n";
}

static bool is_sorted(const mystl::vector<Record>& a, const AbsCmp& cmp) {
    for (std::size_t i = 1; i < a.size(); ++i)
        if (cmp(a[i], a[i - 1])) return false;
    return true;
}

static bool same_summary(const Summary& a, const ExpectedRow& b) {
    return a.n == b.n && a.p50 == b.p50 && a.p95 == b.p95 && a.p99 == b.p99 &&
           a.max_abs == b.max_abs && a.outliers == b.outliers;
}

static bool load_expected(const std::string& path, mystl::vector<ExpectedRow>& rows) {
    std::ifstream in(path);
    if (!in) return false;
    std::string line;
    std::getline(in, line); // 表头
    rows.clear();
    while (in >> line) {
        if (line[0] < '0' || line[0] > '9') break;
        ExpectedRow r{};
        r.n = std::atoll(line.c_str());
        if (!(in >> r.p50 >> r.p95 >> r.p99 >> r.max_abs >> r.outliers)) break;
        rows.push_back(r);
    }
    return !rows.empty();
}

static const ExpectedRow* find_expected(const mystl::vector<ExpectedRow>& rows, long long n) {
    for (std::size_t i = 0; i < rows.size(); ++i)
        if (rows[i].n == n) return &rows[i];
    return nullptr;
}

static bool write_records(const std::string& path, const mystl::vector<Record>& v) {
    std::ofstream out(path);
    if (!out) return false;
    out << v.size() << "\n";
    for (std::size_t i = 0; i < v.size(); ++i)
        out << v[i].id << " " << v[i].station << " " << v[i].err << "\n";
    return true;
}

static void print_abs_seq(const mystl::vector<Record>& a, const char* label) {
    std::cout << label;
    for (std::size_t i = 0; i < a.size(); ++i) {
        int e = a[i].err < 0 ? -a[i].err : a[i].err;
        std::cout << (i ? " " : "") << e;
    }
    std::cout << "\n";
}

// 小样用的希尔排序逐趟输出（增量 2^k-1，与 mystl::shell_sort 一致）
static void shell_demo_trace(mystl::vector<Record>& a, AbsCmp cmp) {
    std::size_t n = a.size();
    std::size_t h = 1;
    while (h * 2 + 1 < n) h = h * 2 + 1;
    for (;; h = (h - 1) / 2) {
        for (std::size_t i = h; i < n; ++i) {
            Record key = a[i];
            std::size_t j = i;
            while (j >= h && cmp(key, a[j - h])) {
                a[j] = a[j - h];
                j -= h;
            }
            a[j] = key;
        }
        std::string label = "增量 " + std::to_string(h) + " 后: ";
        print_abs_seq(a, label.c_str());
        if (h == 1) break;
    }
}

struct Algo {
    const char* name;
    void (*fn)(mystl::vector<Record>&, const AbsCmp&, mystl::sort_stats*);
};

static void wrap_shell(mystl::vector<Record>& a, const AbsCmp& c, mystl::sort_stats* s) { mystl::shell_sort(a, c, s); }
static void wrap_quick(mystl::vector<Record>& a, const AbsCmp& c, mystl::sort_stats* s) { mystl::quick_sort(a, c, s); }
static void wrap_merge(mystl::vector<Record>& a, const AbsCmp& c, mystl::sort_stats* s) { mystl::merge_sort(a, c, s); }
static void wrap_heap(mystl::vector<Record>& a, const AbsCmp& c, mystl::sort_stats* s) { mystl::heap_sort(a, c, s); }
static void wrap_insert(mystl::vector<Record>& a, const AbsCmp& c, mystl::sort_stats* s) { mystl::insertion_sort(a, c, s); }

static void run_demo() {
    mystl::vector<Record> v;
    long long n = 0;
    if (!read_records("exp/exp4/data/readings_demo.txt", v, n)) {
        std::cout << "无法读取 exp/exp4/data/readings_demo.txt\n";
        return;
    }
    std::cout << "== 小样演示（readings_demo.txt，n=" << n << "）==\n";
    print_abs_seq(v, "原始绝对误差: ");
    mystl::vector<Record> traced = v;
    AbsCmp cmp;
    shell_demo_trace(traced, cmp);

    mystl::vector<Record> sorted = v;
    mystl::sort_stats st;
    mystl::shell_sort(sorted, cmp, &st);
    std::cout << "按绝对误差升序的完整清单:\n";
    std::cout << sorted.size() << "\n";
    for (std::size_t i = 0; i < sorted.size(); ++i)
        std::cout << sorted[i].id << " " << sorted[i].station << " " << sorted[i].err << "\n";
    Summary s = compute_summary(sorted);
    print_summary(s);
    std::cout << "希尔排序统计: 比较=" << st.comparisons << "，搬移=" << st.moves << "\n";

    mystl::vector<ExpectedRow> exp_rows;
    if (load_expected("exp/exp4/data/expected_summary.txt", exp_rows)) {
        const ExpectedRow* er = find_expected(exp_rows, n);
        if (er) std::cout << "与 expected_summary 对照: " << (same_summary(s, *er) ? "一致" : "不一致") << "\n";
    }

    std::cout << "\n== 百万条数据汇总（random_1000000.txt，快速排序）==\n";
    if (read_records("exp/exp4/data/benchmark/random_1000000.txt", v, n)) {
        mystl::vector<Record> work = v;
        auto t0 = std::chrono::steady_clock::now();
        mystl::quick_sort(work, cmp, &st);
        auto t1 = std::chrono::steady_clock::now();
        long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
        Summary s2 = compute_summary(work);
        print_summary(s2);
        std::cout << "快速排序: 比较=" << st.comparisons << "，搬移=" << st.moves << "，耗时=" << ms << " ms\n";
        const ExpectedRow* er2 = find_expected(exp_rows, n);
        if (er2) std::cout << "与 expected_summary 对照: " << (same_summary(s2, *er2) ? "一致" : "不一致") << "\n";
        std::cout << "已写出排序文件 exp/exp4/output/sorted_random_1000000.txt: "
                  << (write_records("exp/exp4/output/sorted_random_1000000.txt", work) ? "成功" : "失败") << "\n";
    } else {
        std::cout << "无法读取百万条基准文件（请确认数据已解压到 exp/exp4/data/benchmark/）。\n";
    }
}

static void run_custom(const std::string& in_path, const std::string& out_path) {
    mystl::vector<Record> v;
    long long n = 0;
    if (!read_records(in_path, v, n)) {
        std::cout << "无法读取输入文件: " << in_path << "\n";
        return;
    }
    AbsCmp cmp;
    mystl::sort_stats st;
    mystl::quick_sort(v, cmp, &st);
    std::cout << v.size() << "\n";
    for (std::size_t i = 0; i < v.size(); ++i)
        std::cout << v[i].id << " " << v[i].station << " " << v[i].err << "\n";
    print_summary(compute_summary(v));
    if (!out_path.empty())
        std::cout << "导出排序清单: " << (write_records(out_path, v) ? "成功" : "失败") << "\n";
}

static void run_bench() {
    AbsCmp cmp;
    const char* orders[] = {"random", "nearly_sorted", "by_station"};
    const long long sizes[] = {10000, 100000, 1000000};
    Algo algos[] = {
        {"shell", wrap_shell},
        {"quick", wrap_quick},
        {"merge", wrap_merge},
        {"heap", wrap_heap},
    };
    mystl::vector<ExpectedRow> exp_rows;
    load_expected("exp/exp4/data/expected_summary.txt", exp_rows);

    std::cout << "order,n,algo,comparisons,moves,median_ms\n";
    for (int oi = 0; oi < 3; ++oi) {
        for (int si = 0; si < 3; ++si) {
            long long n = sizes[si];
            std::string in_path = std::string("exp/exp4/data/benchmark/") + orders[oi] + "_" +
                                  std::to_string(n) + ".txt";
            std::string out_path = std::string("exp/exp4/output/sorted_") + orders[oi] + "_" +
                                   std::to_string(n) + ".txt";
            mystl::vector<Record> base;
            long long got = 0;
            if (!read_records(in_path, base, got) || got != n) {
                std::cout << "# 读取失败: " << in_path << "\n";
                continue;
            }
            bool wrote = false;
            Summary ref_sum = compute_summary(base); // placeholder, overwritten after first sort
            for (const Algo& algo : algos) {
                long long times[3] = {0, 0, 0};
                mystl::sort_stats st;
                bool sorted_ok = false;
                for (int rep = 0; rep < 3; ++rep) {
                    mystl::vector<Record> work = base;
                    mystl::sort_stats st_run;
                    auto t0 = std::chrono::steady_clock::now();
                    algo.fn(work, cmp, &st_run);
                    auto t1 = std::chrono::steady_clock::now();
                    times[rep] = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
                    if (rep == 0) {
                        st = st_run;
                        sorted_ok = is_sorted(work, cmp);
                        ref_sum = compute_summary(work);
                        if (!wrote) {
                            wrote = write_records(out_path, work);
                            std::cout << "# 导出 " << out_path << (wrote ? " 成功" : " 失败") << "\n";
                        }
                    }
                }
                long long med = (times[0] + times[1] + times[2]) / 3;
                std::cout << orders[oi] << "," << n << "," << algo.name << "," << st.comparisons << ","
                          << st.moves << "," << med << "\n";
                if (!sorted_ok) std::cout << "# 校验失败: " << orders[oi] << "_" << n << " " << algo.name << "\n";
                const ExpectedRow* er = find_expected(exp_rows, n);
                if (er && !same_summary(ref_sum, *er)) {
                    std::cout << "# 汇总与参考值不一致: " << orders[oi] << "_" << n << "\n";
                }
            }
            if (n == 10000) {
                long long times[3] = {0, 0, 0};
                (void)ref_sum;
                mystl::sort_stats st;
                bool sorted_ok = false;
                for (int rep = 0; rep < 3; ++rep) {
                    mystl::vector<Record> work = base;
                    mystl::sort_stats st_run;
                    auto t0 = std::chrono::steady_clock::now();
                    wrap_insert(work, cmp, &st_run);
                    auto t1 = std::chrono::steady_clock::now();
                    times[rep] = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
                    if (rep == 0) { st = st_run; sorted_ok = is_sorted(work, cmp); }
                }
                long long med = (times[0] + times[1] + times[2]) / 3;
                std::cout << orders[oi] << "," << n << ",insertion," << st.comparisons << "," << st.moves << ","
                          << med << "\n";
                if (!sorted_ok) std::cout << "# 校验失败: insertion " << orders[oi] << "_" << n << "\n";
            }
        }
    }
}

int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc == 1) {
        run_demo();
        return 0;
    }
    std::string a1 = argv[1];
    if (a1 == "--bench") {
        run_bench();
        return 0;
    }
    std::string out = (argc > 2) ? argv[2] : "";
    run_custom(a1, out);
    return 0;
}
