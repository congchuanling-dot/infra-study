// ============================================================
// 第 6 章 · 现代 C++
// 编译: g++ -std=c++17 -Wall -Wextra -O2 ch06_modern.cpp -o ch06.exe
// ============================================================
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace {

void section(const char* title) {
    std::cout << "\n===== " << title << " =====\n";
}

}  // namespace

// ---------- 6.2 unique_ptr：独占所有权 ----------
class Tensor {
public:
    explicit Tensor(int n) : n_(n), data_(new float[n]()) {
        std::cout << "  [构造] Tensor(" << n_ << ")\n";
    }
    ~Tensor() {
        delete[] data_;
        std::cout << "  [析构] Tensor(" << n_ << ")\n";
    }
    Tensor(const Tensor&) = delete;                 // unique_ptr 也不需要它能拷贝
    Tensor& operator=(const Tensor&) = delete;

    void fill(float v) { for (int i = 0; i < n_; ++i) data_[i] = v; }
    float first() const { return data_[0]; }

private:
    int n_;
    float* data_;
};

// ---------- 6.5 移动语义 ----------
class Buffer {
public:
    explicit Buffer(int n) : n_(n), data_(new int[n]()) {
        std::cout << "  [构造] n=" << n_ << "\n";
    }

    Buffer(const Buffer& o) : n_(o.n_), data_(new int[o.n_]) {
        for (int i = 0; i < n_; ++i) data_[i] = o.data_[i];
        std::cout << "  [拷贝构造] 深拷贝 " << n_ << " 个 int\n";
    }

    // 移动构造：偷指针，源对象置空。noexcept 必须加，否则 vector 不敢用
    Buffer(Buffer&& o) noexcept : n_(o.n_), data_(o.data_) {
        o.n_ = 0;
        o.data_ = nullptr;
        std::cout << "  [移动构造] 偷走指针（O(1)）\n";
    }

    Buffer& operator=(Buffer&& o) noexcept {
        if (this != &o) {
            delete[] data_;
            n_ = o.n_;
            data_ = o.data_;
            o.n_ = 0;
            o.data_ = nullptr;
            std::cout << "  [移动赋值]\n";
        }
        return *this;
    }

    ~Buffer() { delete[] data_; }

    int size() const { return n_; }

private:
    int n_;
    int* data_;
};

// ---------- 6.7 函数模板 ----------
template <typename T>
T my_max(const T& a, const T& b) {
    return a > b ? a : b;
}

// ---------- 6.7 类模板 ----------
template <typename T>
class Stack {
    static_assert(!std::is_pointer<T>::value, "Stack 不允许裸指针类型");

public:
    void push(const T& v) { data_.push_back(v); }
    void push(T&& v) { data_.push_back(std::move(v)); }

    T pop() {
        if (data_.empty()) throw std::out_of_range("pop from empty stack");
        T v = std::move(data_.back());
        data_.pop_back();
        return v;
    }

    const T& top() const {
        if (data_.empty()) throw std::out_of_range("top from empty stack");
        return data_.back();
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }

private:
    std::vector<T> data_;
};

// ---------- 6.10 异常 + RAII ----------
class Guard {
public:
    explicit Guard(const char* name) : name_(name) {
        std::cout << "  获取 " << name_ << "\n";
    }
    ~Guard() { std::cout << "  释放 " << name_ << "\n"; }

private:
    const char* name_;
};

void do_work(bool should_throw) {
    Guard file("file");
    Guard lock("mutex");
    std::cout << "  干活中\n";
    if (should_throw) {
        throw std::runtime_error("干活失败");
    }
}

// ---------- 6.8 constexpr ----------
constexpr long long factorial(int n) {
    long long r = 1;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

constexpr bool is_prime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
}

static_assert(factorial(5) == 120, "factorial 计算错误");
static_assert(is_prime(97), "97 应该是质数");
static_assert(!is_prime(100), "100 不应该是质数");

// ---------- 6.10 optional ----------
std::optional<int> find_index(const std::vector<int>& v, int target) {
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (v[i] == target) return static_cast<int>(i);
    }
    return std::nullopt;
}

int main() {
    // 6.2 unique_ptr
    section("6.2 unique_ptr：独占所有权，自动释放");
    {
        auto t = std::make_unique<Tensor>(1024);
        t->fill(1.5f);
        std::cout << "  first = " << t->first() << "\n";
    }
    std::cout << "  离开作用域，自动析构\n";

    auto p1 = std::make_unique<int>(42);
    auto p2 = std::move(p1);                       // 只能移动，不能拷贝
    std::cout << "  move 后 *p2 = " << *p2
              << "  p1 为空: " << (p1 == nullptr) << "\n";

    // 6.3 shared_ptr
    section("6.3 shared_ptr：引用计数");
    auto sp1 = std::make_shared<int>(7);
    std::cout << "  创建后计数: " << sp1.use_count() << "\n";
    {
        auto sp2 = sp1;
        std::cout << "  拷贝后计数: " << sp1.use_count() << "\n";
    }
    std::cout << "  离开作用域后计数: " << sp1.use_count() << "\n";

    std::weak_ptr<int> wp = sp1;                   // weak 不增加计数
    std::cout << "  weak_ptr 建立后计数: " << sp1.use_count() << "\n";
    if (auto locked = wp.lock()) {
        std::cout << "  lock() 拿到值: " << *locked << "\n";
    }

    // 6.4 / 6.5 移动语义
    section("6.4 移动语义：搬家而不是复印");
    Buffer buf_a(100);
    std::cout << "  拷贝 buf_b = buf_a:\n";
    Buffer buf_b = buf_a;
    std::cout << "  移动 buf_c = std::move(buf_a):\n";
    Buffer buf_c = std::move(buf_a);
    std::cout << "  buf_a.size()=" << buf_a.size()
              << "  buf_c.size()=" << buf_c.size() << "\n";
    std::cout << "  移动赋值:\n";
    buf_b = std::move(buf_c);
    std::cout << "  buf_b.size()=" << buf_b.size()
              << "  buf_c.size()=" << buf_c.size() << "\n";

    // 6.6 RVO
    section("6.6 返回值优化（RVO）");
    auto make_vec = []() {
        std::vector<int> tmp(5, 7);
        return tmp;                                // 不会拷贝也不会移动
    };
    auto result = make_vec();
    std::cout << "  result.size() = " << result.size() << "（零拷贝返回）\n";

    // 6.7 模板
    section("6.7 模板");
    std::cout << "  my_max(3, 5) = " << my_max(3, 5) << "\n";
    std::cout << "  my_max(2.5, 1.5) = " << my_max(2.5, 1.5) << "\n";
    std::cout << "  my_max(string) = "
              << my_max(std::string("abc"), std::string("abd")) << "\n";

    Stack<int> si;
    si.push(1);
    si.push(2);
    std::cout << "  Stack<int> top=" << si.top() << " pop=" << si.pop()
              << " size=" << si.size() << "\n";

    Stack<std::string> ss;
    ss.push("hello");
    std::cout << "  Stack<string> top=" << ss.top() << "\n";

    try {
        Stack<int> empty;
        empty.pop();
    } catch (const std::exception& e) {
        std::cout << "  空栈 pop 异常: " << e.what() << "\n";
    }

    // 6.10 异常 + RAII
    section("6.10 异常与 RAII（无 finally）");
    try {
        do_work(true);
    } catch (const std::exception& e) {
        std::cout << "  捕获: " << e.what() << "\n";
    }
    std::cout << "  注意：抛异常时 file 和 mutex 都被自动释放了\n";

    // 6.11 constexpr
    section("6.11 constexpr 编译期计算");
    std::cout << "  factorial(5) = " << factorial(5) << "\n";
    std::cout << "  is_prime(97) = " << is_prime(97) << "\n";
    constexpr int kSize = static_cast<int>(factorial(4));
    int compile_time_array[kSize] = {};
    std::cout << "  用 constexpr 做数组大小: " << sizeof(compile_time_array) / sizeof(int) << "\n";

    // 6.10 optional
    section("6.10 optional：可能没有值");
    std::vector<int> vec{10, 20, 30};
    if (auto idx = find_index(vec, 20)) {
        std::cout << "  找到 20，下标 " << *idx << "\n";
    }
    std::cout << "  99 的下标: " << find_index(vec, 99).value_or(-1) << "（value_or 默认值）\n";

    std::cout << "\n第 6 章演示结束\n";
    return 0;
}
