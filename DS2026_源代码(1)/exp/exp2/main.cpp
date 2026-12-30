// 实验二 Huffman 文本编解码
// 用自编二叉树建 Huffman 树、自编完全二叉堆优先队列维护森林。
// 用法：main（运行内置演示） 或  main <语料/频数表> <文本文件或 @字面文本>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "binary_tree.h"
#include "heap.h"
#include "stack.h"

struct HuffItem {
    long long freq;
    int node;
};

// 小顶堆：频数小的优先；频数相同时先创建的节点优先（保证结果确定）
struct HuffCmp {
    bool operator()(const HuffItem& a, const HuffItem& b) const {
        if (a.freq != b.freq) return a.freq > b.freq;
        return a.node > b.node;
    }
};

struct Frame {
    int node;
    std::string code;
};

static bool read_file(const std::string& path, std::string& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::ostringstream ss;
    ss << f.rdbuf();
    out = ss.str();
    return true;
}

static std::string trim(const std::string& s) {
    std::size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

// 判断是否为“字母 频数”格式的频数表；是则解析为 freq
static bool parse_freq_table(const std::string& content, long long freq[26]) {
    std::istringstream in(content);
    std::string line;
    int lines = 0;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;
        std::istringstream ls(line);
        std::string a, b, extra;
        if (!(ls >> a >> b) || (ls >> extra)) return false;
        if (a.size() != 1 || !std::isalpha(static_cast<unsigned char>(a[0]))) return false;
        try {
            std::size_t used = 0;
            long long v = std::stoll(b, &used);
            if (used != b.size() || v < 0) return false;
            int idx = std::tolower(static_cast<unsigned char>(a[0])) - 'a';
            freq[idx] = v;
            ++lines;
        } catch (...) {
            return false;
        }
    }
    return lines > 0;
}

static void run_case(const std::string& corpus_path, const std::string& text_spec, const std::string& label) {
    std::string content;
    if (!read_file(corpus_path, content)) {
        std::cout << "[" << label << "] 无法打开语料文件: " << corpus_path << "\n";
        return;
    }
    long long freq[26] = {0};
    bool is_freq = parse_freq_table(content, freq);
    if (!is_freq) {
        for (long long i = 0; i < static_cast<long long>(content.size()); ++i) {
            char c = content[static_cast<std::size_t>(i)];
            if (std::isalpha(static_cast<unsigned char>(c))) {
                ++freq[std::tolower(static_cast<unsigned char>(c)) - 'a'];
            }
        }
    }
    long long total_letters = 0;
    int distinct = 0;
    for (int i = 0; i < 26; ++i) {
        total_letters += freq[i];
        if (freq[i] > 0) ++distinct;
    }

    std::cout << "=== " << label << " ===\n";
    std::cout << "建树语料: " << corpus_path << (is_freq ? "（频数表）" : "（英文正文，仅统计 A-Z）") << "\n";
    std::cout << "字母种类: " << distinct << "，字母总数: " << total_letters << "\n";
    if (distinct == 0) {
        std::cout << "错误：语料中没有可编码的 A-Z 字母。\n\n";
        return;
    }

    mystl::binary_tree<char> bt;
    mystl::priority_queue<HuffItem, HuffCmp> pq;
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            int idx = bt.create_node(static_cast<char>('a' + i));
            pq.push(HuffItem{freq[i], idx});
        }
    }
    while (pq.size() > 1) {
        HuffItem a = pq.top(); pq.pop();
        HuffItem b = pq.top(); pq.pop();
        int idx = bt.create_node(0);
        bt.set_left(idx, a.node);
        bt.set_right(idx, b.node);
        pq.push(HuffItem{a.freq + b.freq, idx});
    }
    int root = pq.top().node;
    bt.set_root(root);

    std::string codes[26];
    mystl::stack<Frame> st;
    st.push(Frame{root, std::string()});
    bool single = (distinct == 1);
    while (!st.empty()) {
        Frame f = st.top();
        st.pop();
        const auto& nd = bt.node(f.node);
        if (nd.left < 0 && nd.right < 0) {
            int li = nd.value - 'a';
            codes[li] = single ? std::string("0") : f.code;
        } else {
            st.push(Frame{nd.right, f.code + "1"});
            st.push(Frame{nd.left, f.code + "0"});
        }
    }

    std::cout << "码表（字母 频数 码字）:\n";
    long long weighted_bits = 0;
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            std::cout << static_cast<char>('a' + i) << " " << freq[i] << " " << codes[i] << "\n";
            weighted_bits += 1LL * freq[i] * static_cast<long long>(codes[i].size());
        }
    }
    if (is_freq) {
        std::cout << "按频数表计算的全文加权码长: " << weighted_bits << " 位\n";
    }

    // 读取待编码文本
    std::string text;
    if (!text_spec.empty() && text_spec[0] == '@') {
        text = text_spec.substr(1);
    } else if (!read_file(text_spec, text)) {
        std::cout << "无法打开待编码文本文件: " << text_spec << "\n\n";
        return;
    }

    std::string filtered;
    for (char c : text) {
        if (std::isalpha(static_cast<unsigned char>(c))) {
            filtered.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
        }
    }
    std::string bits;
    for (char c : filtered) {
        int li = c - 'a';
        if (li < 0 || li >= 26 || codes[li].empty()) {
            std::cout << "错误：待编码文本包含码表未收录的字母 '" << c << "'。\n\n";
            return;
        }
        bits += codes[li];
    }
    std::cout << "待编码文本（过滤并转小写）: " << filtered << "\n";
    std::cout << "编码位串: " << bits << "\n";
    std::cout << "有效位数: " << bits.size() << "\n";

    std::string decoded;
    int cur = root;
    bool bad = false;
    for (char bit : bits) {
        const auto& nd = bt.node(cur);
        if (nd.left < 0 && nd.right < 0) {
            // 单字母语料：约定码字为 "0"，每读一个 0 就输出该字母，指针保持在根
            if (single && bit == '0') {
                decoded.push_back(nd.value);
                continue;
            }
            bad = true;
            break;
        }
        cur = (bit == '0') ? nd.left : nd.right;
        if (cur < 0) { bad = true; break; }
        const auto& cnode = bt.node(cur);
        if (cnode.left < 0 && cnode.right < 0) {
            decoded.push_back(cnode.value);
            cur = root;
        }
    }
    if (bad || (bits.size() > 0 && cur != root)) {
        std::cout << "解码错误：码串被截断或含非法位。\n\n";
        return;
    }
    std::cout << "解码文本: " << decoded << "\n";
    std::cout << "校验: " << (decoded == filtered ? "编码-解码一致" : "不一致") << "\n\n";
}

int main(int argc, char** argv) {
    if (argc == 1) {
        run_case("exp/exp2/data/tiny_aaabbc.txt", "@aaabbc", "aaabbc 自建自编");
        run_case("exp/exp2/data/avalon_frequencies.txt", "@Dream!", "演讲频数表 / Dream!");
        run_case("exp/exp2/data/training_letters.txt", "exp/exp2/data/training_letters.txt", "英文正文训练语料");
        return 0;
    }
    if (argc >= 3) {
        run_case(argv[1], argv[2], "自定义输入");
        return 0;
    }
    std::cerr << "用法: main 或 main <语料文件|频数表> <文本文件|@字面文本>\n";
    return 1;
}
