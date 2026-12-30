// 实验一 表达式计算器
// 用两个自编栈（操作数栈 + 运算符栈）实现中缀表达式求值。
// 用法：main [输入文件]，默认读取 exp/exp1/data/expressions.txt；文件参数为 "-" 时从标准输入逐行读取。
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "stack.h"

struct EvalResult {
    bool ok = false;
    double value = 0.0;
    std::string error;
};

static int precedence(char op) {
    if (op == 'u') return 3; // 一元负号
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

static bool apply_top(mystl::stack<double>& nums, mystl::stack<char>& ops, std::string& err) {
    char op = ops.top();
    ops.pop();
    if (op == 'u') {
        if (nums.empty()) { err = "缺操作数或非法字符"; return false; }
        double a = nums.top();
        nums.pop();
        nums.push(-a);
        return true;
    }
    if (nums.size() < 2) { err = "缺操作数或非法字符"; return false; }
    double b = nums.top();
    nums.pop();
    double a = nums.top();
    nums.pop();
    switch (op) {
        case '+': nums.push(a + b); return true;
        case '-': nums.push(a - b); return true;
        case '*': nums.push(a * b); return true;
        case '/':
            if (b == 0.0) { err = "除零错误"; return false; }
            nums.push(a / b);
            return true;
        default:
            err = "缺操作数或非法字符";
            return false;
    }
}

static EvalResult evaluate(const std::string& line) {
    EvalResult res;
    mystl::stack<double> nums;
    mystl::stack<char> ops;
    std::size_t i = 0, n = line.size();
    bool expect_operand = true;
    bool seen_token = false;

    while (i < n) {
        char c = line[i];
        if (std::isspace(static_cast<unsigned char>(c))) { ++i; continue; }

        if (expect_operand) {
            if (c == '(') {
                ops.push('(');
                ++i;
                seen_token = true;
                continue;
            }
            if (c == '+' || c == '-') { // 正负号（一元）
                if (c == '-') ops.push('u');
                ++i;
                seen_token = true;
                continue;
            }
            if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
                std::size_t start = i;
                bool dot = false, digit = false;
                while (i < n && (std::isdigit(static_cast<unsigned char>(line[i])) || line[i] == '.')) {
                    if (line[i] == '.') {
                        if (dot) { res.error = "缺操作数或非法字符"; return res; }
                        dot = true;
                    } else {
                        digit = true;
                    }
                    ++i;
                }
                if (!digit) { res.error = "缺操作数或非法字符"; return res; }
                try {
                    double val = std::stod(line.substr(start, i - start));
                    nums.push(val);
                } catch (...) {
                    res.error = "缺操作数或非法字符";
                    return res;
                }
                expect_operand = false;
                seen_token = true;
                continue;
            }
            res.error = "缺操作数或非法字符";
            return res;
        }

        // 此处期待运算符或右括号
        if (c == ')') {
            while (!ops.empty() && ops.top() != '(') {
                if (!apply_top(nums, ops, res.error)) return res;
            }
            if (ops.empty()) { res.error = "括号不匹配"; return res; }
            ops.pop();
            ++i;
            seen_token = true;
            continue;
        }
        if (c == '+' || c == '-' || c == '*' || c == '/') {
            int p = precedence(c);
            while (!ops.empty() && ops.top() != '(' && precedence(ops.top()) >= p) {
                if (!apply_top(nums, ops, res.error)) return res;
            }
            ops.push(c);
            ++i;
            expect_operand = true;
            seen_token = true;
            continue;
        }
        res.error = "缺操作数或非法字符";
        return res;
    }

    if (!seen_token || expect_operand) {
        res.error = "缺操作数或非法字符";
        return res;
    }
    while (!ops.empty()) {
        if (ops.top() == '(') { res.error = "括号不匹配"; return res; }
        if (!apply_top(nums, ops, res.error)) return res;
    }
    if (nums.size() != 1) { res.error = "缺操作数或非法字符"; return res; }
    res.ok = true;
    res.value = nums.top();
    return res;
}

static std::string format_number(double v) {
    if (std::fabs(v) < 1e-12) v = 0.0;
    double rounded = std::round(v);
    if (std::fabs(v - rounded) < 1e-9) {
        std::ostringstream os;
        os << static_cast<long long>(rounded);
        return os.str();
    }
    std::ostringstream os;
    os.setf(std::ios::fixed);
    os.precision(6);
    os << v;
    std::string s = os.str();
    std::size_t end = s.find_last_not_of('0');
    if (end != std::string::npos && s[end] == '.') --end;
    return s.substr(0, end + 1);
}

int main(int argc, char** argv) {
    std::string path = (argc > 1) ? argv[1] : "exp/exp1/data/expressions.txt";
    std::ifstream file;
    std::istream* in = &std::cin;
    if (path != "-") {
        file.open(path);
        if (!file) {
            std::cerr << "无法打开输入文件: " << path << "\n";
            return 1;
        }
        in = &file;
    }
    std::string line;
    while (std::getline(*in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        EvalResult r = evaluate(line);
        if (r.ok) std::cout << format_number(r.value) << "\n";
        else std::cout << r.error << "\n";
    }
    return 0;
}
