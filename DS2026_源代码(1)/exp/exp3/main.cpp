// 实验三 中国计量大学校园导航
// 自编邻接矩阵图 + BFS（最少路段）+ Dijkstra（最短距离），支持经停点与封路/恢复。
// 用法：main（运行演示） | main <地图文件> --stdin（交互处理自定义查询）
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "graph_matrix.h"

static const int INF = 1000000000;

class Navigator {
    int n_ = 0;
    mystl::vector<std::string> id_;
    mystl::vector<std::string> name_;
    mystl::vector<int> init_w_;
    mystl::graph_matrix<int>* g_ = nullptr;

    int parse_id(const std::string& s) const {
        if (s.empty()) return -1;
        for (std::size_t i = 0; i < s.size(); ++i)
            if (s[i] < '0' || s[i] > '9') return -1;
        long v = std::strtol(s.c_str(), nullptr, 10);
        if (v < 1 || v > n_) return -1;
        return static_cast<int>(v - 1);
    }

    void print_path(const mystl::vector<int>& path) const {
        std::cout << id_[path[0]] << " " << name_[path[0]];
        for (std::size_t i = 1; i < path.size(); ++i) {
            std::cout << " → " << id_[path[i]] << " " << name_[path[i]];
        }
    }

    long long path_distance(const mystl::vector<int>& path) const {
        long long sum = 0;
        for (std::size_t i = 1; i < path.size(); ++i) sum += g_->weight(path[i - 1], path[i]);
        return sum;
    }

    bool build_path(int s, int t, const mystl::vector<int>& parent, mystl::vector<int>& path) const {
        path.clear();
        if (s == t) { path.push_back(s); return true; }
        int cur = t;
        int guard = 0;
        while (cur >= 0 && guard <= n_) {
            path.push_back(cur);
            if (cur == s) break;
            cur = parent[cur];
            ++guard;
        }
        if (path.empty() || path.back() != s) return false;
        for (std::size_t i = 0, j = path.size() - 1; i < j; ++i, --j) {
            int tmp = path[i]; path[i] = path[j]; path[j] = tmp;
        }
        return true;
    }

public:
    Navigator() = default;
    ~Navigator() { delete g_; }

    bool load(const std::string& path) {
        std::ifstream in(path);
        if (!in) { std::cout << "无法打开地图文件: " << path << "\n"; return false; }
        int m = 0;
        if (!(in >> n_ >> m) || n_ <= 0 || m < 0) { std::cout << "地图文件格式错误。\n"; return false; }
        id_.resize(n_);
        name_.resize(n_);
        for (int i = 0; i < n_; ++i) in >> id_[i] >> name_[i];
        delete g_;
        g_ = new mystl::graph_matrix<int>(n_, INF, false);
        init_w_ = mystl::vector<int>(static_cast<std::size_t>(n_) * n_, INF);
        for (int i = 0; i < m; ++i) {
            std::string u, v;
            int w = 0;
            in >> u >> v >> w;
            int a = parse_id_local(u), b = parse_id_local(v);
            if (a < 0 || b < 0) continue;
            g_->add_edge(a, b, w);
            init_w_[a * n_ + b] = w;
            init_w_[b * n_ + a] = w;
        }
        return true;
    }

    // 载入阶段使用的编号解析（此时 id_ 已存在，n_ 已确定）
    int parse_id_local(const std::string& s) const {
        if (s.empty()) return -1;
        for (std::size_t i = 0; i < s.size(); ++i)
            if (s[i] < '0' || s[i] > '9') return -1;
        long v = std::strtol(s.c_str(), nullptr, 10);
        if (v < 1 || v > n_) return -1;
        return static_cast<int>(v - 1);
    }

    void cmd_bfs(const std::string& su, const std::string& tu) {
        int s = parse_id(su), t = parse_id(tu);
        if (s < 0) { std::cout << "无效编号：" << su << "\n"; return; }
        if (t < 0) { std::cout << "无效编号：" << tu << "\n"; return; }
        mystl::vector<int> parent;
        int seg = 0;
        if (!g_->bfs_shortest(s, t, parent, seg)) {
            std::cout << id_[s] << " " << name_[s] << " → " << id_[t] << " " << name_[t] << " 不可达。\n";
            return;
        }
        mystl::vector<int> path;
        build_path(s, t, parent, path);
        print_path(path);
        std::cout << "，" << (path.size() - 1) << " 段，" << path_distance(path) << " 米。\n";
    }

    void cmd_distance(const std::string& su, const std::string& tu, const std::string& vu = "") {
        int s = parse_id(su), t = parse_id(tu);
        if (s < 0) { std::cout << "无效编号：" << su << "\n"; return; }
        if (t < 0) { std::cout << "无效编号：" << tu << "\n"; return; }
        int v = -1;
        if (!vu.empty()) {
            v = parse_id(vu);
            if (v < 0) { std::cout << "无效编号：" << vu << "\n"; return; }
        }
        mystl::vector<int> parent, dist;
        if (v < 0) {
            if (!g_->dijkstra_shortest(s, t, parent, dist)) { print_unreachable(s, t, -1); return; }
            mystl::vector<int> path;
            build_path(s, t, parent, path);
            print_path(path);
            std::cout << "，" << (path.size() - 1) << " 段，" << path_distance(path) << " 米。\n";
            return;
        }
        mystl::vector<int> d1, d2, p1, p2;
        if (!g_->dijkstra_shortest(s, v, parent, d1)) { print_unreachable(s, t, v); return; }
        build_path(s, v, parent, p1);
        if (!g_->dijkstra_shortest(v, t, parent, d2)) { print_unreachable(s, t, v); return; }
        build_path(v, t, parent, p2);
        mystl::vector<int> path = p1;
        for (std::size_t i = 1; i < p2.size(); ++i) path.push_back(p2[i]);
        print_path(path);
        std::cout << "，" << (path.size() - 1) << " 段，" << path_distance(path) << " 米。\n";
    }

    void print_unreachable(int s, int t, int via) const {
        std::cout << id_[s] << " " << name_[s] << " → " << id_[t] << " " << name_[t];
        if (via >= 0) std::cout << "（经停 " << id_[via] << " " << name_[via] << "）";
        std::cout << " 不可达。\n";
    }

    void cmd_close(const std::string& su, const std::string& vu) {
        int a = parse_id(su), b = parse_id(vu);
        if (a < 0) { std::cout << "无效编号：" << su << "\n"; return; }
        if (b < 0) { std::cout << "无效编号：" << vu << "\n"; return; }
        if (!g_->has_edge(a, b)) { std::cout << "道路 " << id_[a] << "-" << id_[b] << " 不存在。\n"; return; }
        g_->remove_edge(a, b);
        std::cout << "已封闭道路 " << id_[a] << "-" << id_[b] << "。\n";
    }

    void cmd_open(const std::string& su, const std::string& vu) {
        int a = parse_id(su), b = parse_id(vu);
        if (a < 0) { std::cout << "无效编号：" << su << "\n"; return; }
        if (b < 0) { std::cout << "无效编号：" << vu << "\n"; return; }
        int w = init_w_[a * n_ + b];
        if (w == INF) { std::cout << "道路 " << id_[a] << "-" << id_[b] << " 不存在。\n"; return; }
        g_->add_edge(a, b, w);
        std::cout << "已恢复道路 " << id_[a] << "-" << id_[b] << "。\n";
    }

    void run_command(const std::string& line) {
        std::istringstream iss(line);
        std::string cmd;
        if (!(iss >> cmd)) return;
        if (cmd == "bfs") {
            std::string a, b;
            if (iss >> a >> b) cmd_bfs(a, b);
            else std::cout << "用法: bfs <起点> <终点>\n";
        } else if (cmd == "distance" || cmd == "dijkstra") {
            std::string a, b, c;
            if (iss >> a >> b) {
                if (iss >> c) cmd_distance(a, b, c);
                else cmd_distance(a, b);
            } else {
                std::cout << "用法: distance <起点> <终点> [经停点]\n";
            }
        } else if (cmd == "close") {
            std::string a, b;
            if (iss >> a >> b) cmd_close(a, b);
            else std::cout << "用法: close <端点1> <端点2>\n";
        } else if (cmd == "open") {
            std::string a, b;
            if (iss >> a >> b) cmd_open(a, b);
            else std::cout << "用法: open <端点1> <端点2>\n";
        } else {
            std::cout << "未知命令：" << cmd << "\n";
        }
    }
};

static void demo_on(Navigator& nav, bool both_maps) {
    const char* cmds[] = {
        "bfs 01 08",
        "distance 01 08",
        "distance 01 08 02",
        "bfs 08 01",
        "close 09 30",
        "bfs 01 08",
        "distance 01 08",
        "open 09 30",
        "bfs 01 08",
        "distance 01 08",
        "bfs 02 02",
        "distance 02 02",
        "bfs 99 01",
        "distance 01 08 99",
        "close 01 02",
        "open 01 02",
    };
    for (const char* c : cmds) {
        std::cout << "> " << c << "\n";
        nav.run_command(c);
    }
    if (both_maps) {
        std::cout << "\n== 不可达测试地图 ==\n";
        if (nav.load("exp/exp3/data/campus_map_unreachable.txt")) {
            std::cout << "> bfs 01 15\n"; nav.run_command("bfs 01 15");
            std::cout << "> distance 01 15\n"; nav.run_command("distance 01 15");
            std::cout << "> bfs 01 08\n"; nav.run_command("bfs 01 08");
        }
    }
}

int main(int argc, char** argv) {
    std::string map_path = "exp/exp3/data/campus_map.txt";
    bool use_stdin = false;
    bool custom_map = false;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--stdin") use_stdin = true;
        else if (a == "--demo") use_stdin = false;
        else { map_path = a; custom_map = true; }
    }
    Navigator nav;
    if (!nav.load(map_path)) return 1;
    if (use_stdin) {
        std::cout << "已载入地图: " << map_path << "\n";
        std::cout << "命令: bfs <起> <终> | distance <起> <终> [经停] | close <边> | open <边> | quit\n";
        std::string line;
        while (std::getline(std::cin, line)) {
            std::string t = line;
            std::size_t a = t.find_first_not_of(" \t\r");
            if (a == std::string::npos || t[a] == '#') continue;
            std::istringstream iss(t);
            std::string cmd;
            iss >> cmd;
            if (cmd == "quit" || cmd == "exit") break;
            nav.run_command(t);
        }
        return 0;
    }
    demo_on(nav, !custom_map);
    return 0;
}
