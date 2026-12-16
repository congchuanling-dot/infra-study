// ============================================================
// 第 4 章 · 类与对象
// 编译: g++ -std=c++17 -Wall -Wextra -O2 ch04_oop.cpp -o ch04.exe
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <stdexcept>

namespace {

void section(const char* title) {
    std::cout << "\n===== " << title << " =====\n";
}

}  // namespace

// ---------- 4.2 封装 ----------
class Account {
public:
    explicit Account(double balance) : balance_(balance) {
        if (balance < 0.0) throw std::invalid_argument("balance must be >= 0");
    }

    void deposit(double amount) {
        if (amount <= 0.0) return;
        balance_ += amount;
    }

    bool withdraw(double amount) {
        if (amount <= 0.0 || amount > balance_) return false;
        balance_ -= amount;
        return true;
    }

    double balance() const { return balance_; }     // const 成员函数

private:
    double balance_;
};

// ---------- 4.5 构造 / 析构顺序 ----------
class Tracer {
public:
    explicit Tracer(std::string name) : name_(std::move(name)) {
        std::cout << "  [构造] " << name_ << "\n";
    }
    ~Tracer() {
        std::cout << "  [析构] " << name_ << "\n";
    }

private:
    std::string name_;
};

// ---------- 4.6 深拷贝：手写三件套 ----------
class IntArray {
public:
    explicit IntArray(int n) : n_(n), data_(new int[n]()) {}

    IntArray(const IntArray& other) : n_(other.n_), data_(new int[other.n_]) {
        for (int i = 0; i < n_; ++i) data_[i] = other.data_[i];
        std::cout << "  [拷贝构造] 深拷贝 " << n_ << " 个元素\n";
    }

    IntArray& operator=(const IntArray& other) {
        if (this == &other) {                           // 自赋值保护
            std::cout << "  [拷贝赋值] 自赋值，安全返回\n";
            return *this;
        }
        std::cout << "  [拷贝赋值]\n";
        int* fresh = new int[other.n_];                 // 先申请，成功后再释放旧的
        for (int i = 0; i < other.n_; ++i) fresh[i] = other.data_[i];
        delete[] data_;
        data_ = fresh;
        n_ = other.n_;
        return *this;
    }

    ~IntArray() { delete[] data_; }

    int& operator[](int i) { return data_[i]; }
    const int& operator[](int i) const { return data_[i]; }
    int size() const { return n_; }

private:
    int n_;
    int* data_;
};

// ---------- 4.9 运算符重载 ----------
class Vec2 {
public:
    Vec2(double x = 0.0, double y = 0.0) : x_(x), y_(y) {}

    Vec2 operator+(const Vec2& o) const { return Vec2(x_ + o.x_, y_ + o.y_); }
    Vec2& operator+=(const Vec2& o) { x_ += o.x_; y_ += o.y_; return *this; }
    bool operator==(const Vec2& o) const { return x_ == o.x_ && y_ == o.y_; }

    friend std::ostream& operator<<(std::ostream& os, const Vec2& v) {
        return os << "(" << v.x_ << ", " << v.y_ << ")";
    }

private:
    double x_, y_;
};

// ---------- 4.10 继承与多态 ----------
class Layer {
public:
    explicit Layer(std::string name) : name_(std::move(name)) {}
    virtual ~Layer() = default;                      // 虚析构：基类指针 delete 时正确

    virtual void forward(float* data, int n) = 0;    // 纯虚：派生类必须实现
    virtual std::string describe() const {            // 普通虚函数：可选覆盖
        return "Layer(" + name_ + ")";
    }

private:
    std::string name_;
};

class ScaleLayer : public Layer {
public:
    explicit ScaleLayer(float k) : Layer("scale"), k_(k) {}
    void forward(float* data, int n) override {
        for (int i = 0; i < n; ++i) data[i] *= k_;
    }
    std::string describe() const override {
        return "ScaleLayer(x" + std::to_string(k_) + ")";
    }

private:
    float k_;
};

class BiasLayer : public Layer {
public:
    explicit BiasLayer(float b) : Layer("bias"), b_(b) {}
    void forward(float* data, int n) override {
        for (int i = 0; i < n; ++i) data[i] += b_;
    }

private:
    float b_;
};

int main() {
    // 4.2 封装
    section("4.2 封装与不变式");
    Account acc(100.0);
    acc.deposit(50.0);
    std::cout << "  存 50 后余额: " << acc.balance() << "\n";
    std::cout << "  取 30 成功? " << acc.withdraw(30.0)
              << " 余额 " << acc.balance() << "\n";
    std::cout << "  取 999 成功? " << acc.withdraw(999.0) << "\n";
    std::cout << "  private 成员外部无法访问，不变式由成员函数维护\n";

    // 4.5 构造 / 析构顺序
    section("4.5 构造与析构顺序（后构造先析构）");
    {
        Tracer outer("outer");
        {
            Tracer inner("inner");
            std::cout << "  在块内部\n";
        }
        std::cout << "  离开内层块\n";
    }
    std::cout << "  离开外层块\n";

    // 4.6 深拷贝
    section("4.6 深拷贝 vs 浅拷贝");
    IntArray a(3);
    a[0] = 1; a[1] = 2; a[2] = 3;

    IntArray b = a;                  // 拷贝构造
    b[0] = 999;
    std::cout << "  a: " << a[0] << " " << a[1] << " " << a[2] << "\n";
    std::cout << "  b: " << b[0] << " " << b[1] << " " << b[2] << "  (互不影响)\n";

    IntArray c(2);
    c = a;                           // 拷贝赋值
    c = c;                           // 自赋值，必须安全
    std::cout << "  c 拷贝自 a: " << c[0] << " " << c[1] << " " << c[2] << "\n";

    // 4.9 运算符重载
    section("4.9 运算符重载");
    Vec2 v1(1, 2), v2(3, 4);
    std::cout << "  v1 + v2  = " << v1 + v2 << "\n";
    std::cout << "  v1 == v2 = " << (v1 == v2) << "\n";
    v1 += v2;
    std::cout << "  v1 += v2 -> " << v1 << "\n";

    // 4.10 继承与多态
    section("4.10 继承、虚函数、多态");
    std::vector<std::unique_ptr<Layer>> pipeline;
    pipeline.push_back(std::make_unique<ScaleLayer>(2.0f));
    pipeline.push_back(std::make_unique<BiasLayer>(1.0f));

    float data[4] = {1.0f, 2.0f, 3.0f, 4.0f};
    std::cout << "  初始: ";
    for (float v : data) std::cout << v << " ";
    std::cout << "\n";

    for (const auto& layer : pipeline) {
        layer->forward(data, 4);
        std::cout << "  " << layer->describe() << " -> ";
        for (float v : data) std::cout << v << " ";
        std::cout << "\n";
    }

    // 4.7 零法则
    section("4.7 零法则：用 vector 代替手写五个函数");
    struct Simple {
        std::vector<int> data;
    };
    Simple s1{{1, 2, 3}};
    Simple s2 = s1;                  // 编译器生成的拷贝 = 正确深拷贝
    s2.data[0] = 100;
    std::cout << "  s1[0]=" << s1.data[0] << " s2[0]=" << s2.data[0]
              << "  (vector 自动深拷贝，无需手写)\n";

    std::cout << "\n第 4 章演示结束\n";
    return 0;
}
