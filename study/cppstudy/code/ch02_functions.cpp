// ============================================================
// 第 2 章 · 函数与引用
// 编译: g++ -std=c++17 -Wall -Wextra -O2 ch02_functions.cpp -o ch02.exe
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <functional>

namespace {

void section(const char* title) {
    std::cout << "\n===== " << title << " =====\n";
}

}  // namespace

// ---------- 2.2 前置声明 ----------
int add(int a, int b);          // 声明：先告诉编译器有这么个函数

// ---------- 2.3 值传递：改不了外面 ----------
void swap_by_value(int a, int b) {
    int t = a;
    a = b;
    b = t;
    std::cout << "  函数内: a=" << a << " b=" << b << "\n";
}

// ---------- 2.4 引用传递：直接改原对象 ----------
void swap_by_ref(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

// ---------- 2.5 const 引用：零拷贝 + 只读 ----------
long long sum_all(const std::vector<int>& data) {
    long long s = 0;
    for (const auto& v : data) {
        s += v;
    }
    return s;
}

void append_zero(std::vector<int>& data) {
    data.push_back(0);
}

// ---------- 2.6 默认参数 ----------
void launch_config(const std::string& model = "qwen2.5-1.5b",
                   int max_len = 2048,
                   double gpu_util = 0.85,
                   bool enforce_eager = true) {
    std::cout << "  model=" << model << " max_len=" << max_len
              << " gpu_util=" << gpu_util
              << " enforce_eager=" << (enforce_eager ? "true" : "false") << "\n";
}

// ---------- 2.7 函数重载 ----------
void show(int x)                { std::cout << "  int:    " << x << "\n"; }
void show(double x)             { std::cout << "  double: " << x << "\n"; }
void show(const std::string& s) { std::cout << "  string: " << s << "\n"; }
void show(int a, int b)         { std::cout << "  2 ints: " << a << "," << b << "\n"; }

// ---------- 2.8 命名空间 ----------
namespace infra {
void log() { std::cout << "  [infra] log\n"; }
constexpr int kVersion = 1;
}  // namespace infra

namespace trainer {
void log() { std::cout << "  [trainer] log\n"; }
constexpr int kVersion = 2;
}  // namespace trainer

// ---------- 2.9 递归 ----------
long long factorial(int n) {
    if (n <= 1) return 1;              // 终止条件，必须有
    return n * factorial(n - 1);
}

long long fib_naive(int n, long long& calls) {
    ++calls;
    if (n <= 1) return n;
    return fib_naive(n - 1, calls) + fib_naive(n - 2, calls);
}

long long fib_iter(int n, long long& calls) {
    if (n <= 1) return n;
    long long a = 0, b = 1;
    for (int i = 2; i <= n; ++i) {
        ++calls;
        const long long c = a + b;
        a = b;
        b = c;
    }
    return b;
}

// ---------- 2.10 函数指针 / lambda / std::function ----------
using BinaryOp = int (*)(int, int);

int op_add(int a, int b) { return a + b; }
int op_mul(int a, int b) { return a * b; }

int apply(BinaryOp op, int x, int y) { return op(x, y); }

int main() {
    // 2.1 函数的解剖
    section("2.1 函数基本形态");
    std::cout << "  add(3, 4) = " << add(3, 4) << "  (声明在前，定义在后)\n";

    // 2.3 值传递
    section("2.3 值传递：参数是副本");
    int x = 1, y = 2;
    std::cout << "  调用前: x=" << x << " y=" << y << "\n";
    swap_by_value(x, y);
    std::cout << "  调用后: x=" << x << " y=" << y << "  <- 完全没变\n";

    // 2.4 引用传递
    section("2.4 引用传递：操作原对象");
    swap_by_ref(x, y);
    std::cout << "  引用交换后: x=" << x << " y=" << y << "\n";

    int origin = 10;
    int& alias = origin;               // alias 是 origin 的别名
    alias = 20;
    std::cout << "  引用改值: origin=" << origin
              << " 地址相同=" << (&origin == &alias) << "\n";

    // 2.5 const 引用
    section("2.5 const 引用");
    std::vector<int> data{1, 2, 3};
    std::cout << "  sum_all = " << sum_all(data) << "  (const& 零拷贝只读)\n";
    append_zero(data);
    std::cout << "  append 后 size = " << data.size() << "  (非 const& 可修改)\n";
    std::cout << "  const 引用能接字面量: " << [](const int& v) { return v * 2; }(21) << "\n";

    // 2.6 默认参数
    section("2.6 默认参数");
    launch_config();
    launch_config("llama3-8b");
    launch_config("llama3-8b", 4096, 0.9, false);

    // 2.7 重载
    section("2.7 函数重载");
    show(42);
    show(3.14);
    show(std::string("hello"));
    show(1, 2);

    // 2.8 命名空间
    section("2.8 命名空间");
    infra::log();
    trainer::log();
    std::cout << "  version: infra=" << infra::kVersion
              << " trainer=" << trainer::kVersion << "\n";

    // 2.9 递归
    section("2.9 递归 vs 迭代");
    std::cout << "  5! = " << factorial(5) << "\n";
    long long c1 = 0, c2 = 0;
    const long long f1 = fib_naive(25, c1);
    const long long f2 = fib_iter(25, c2);
    std::cout << "  fib_naive(25) = " << f1 << "  调用次数 " << c1 << "\n";
    std::cout << "  fib_iter (25) = " << f2 << "  调用次数 " << c2 << "\n";

    // 2.10 可调用对象
    section("2.10 函数指针 / lambda / std::function");
    std::cout << "  函数指针 add: " << apply(op_add, 3, 4) << "\n";
    std::cout << "  函数指针 mul: " << apply(op_mul, 3, 4) << "\n";

    auto lambda_add = [](int p, int q) { return p + q; };
    std::cout << "  lambda:       " << lambda_add(10, 20) << "\n";

    int base = 100;
    auto capture_val = [base](int v) { return v + base; };
    auto capture_ref = [&base](int v) { base += v; return base; };
    std::cout << "  值捕获:       " << capture_val(5) << "\n";
    std::cout << "  引用捕获后:   " << capture_ref(5) << " (base 已变)\n";
    std::cout << "  外部 base =   " << base << "\n";

    std::vector<std::function<int(int)>> ops;
    ops.push_back([](int v) { return v + 1; });
    ops.push_back([](int v) { return v * v; });
    int acc = 3;
    for (const auto& f_ : ops) {
        acc = f_(acc);
    }
    std::cout << "  std::function 链式: " << acc << "\n";

    std::cout << "\n第 2 章演示结束\n";
    return 0;
}

// ---------- 定义放在最后，验证前置声明 ----------
int add(int a, int b) {
    return a + b;
}
