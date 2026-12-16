// ============================================================
// 第 1 章 · 基础语法
// 编译: g++ -std=c++17 -Wall -Wextra -O2 ch01_basics.cpp -o ch01.exe
// ============================================================
#include <iostream>
#include <iomanip>
#include <climits>
#include <cstdint>
#include <string>

namespace {

void section(const char* title) {
    std::cout << "\n===== " << title << " =====\n";
}

}  // namespace

int main() {
    // ---------- 1.2 基本类型与字节数 ----------
    section("1.2 基本类型与字节数");
    std::cout << "bool      : " << sizeof(bool) << " 字节\n";
    std::cout << "char      : " << sizeof(char) << " 字节\n";
    std::cout << "short     : " << sizeof(short) << " 字节\n";
    std::cout << "int       : " << sizeof(int) << " 字节\n";
    std::cout << "long      : " << sizeof(long) << " 字节  (Windows 4 / Linux 8)\n";
    std::cout << "long long : " << sizeof(long long) << " 字节\n";
    std::cout << "float     : " << sizeof(float) << " 字节\n";
    std::cout << "double    : " << sizeof(double) << " 字节\n";
    std::cout << "int32_t   : " << sizeof(int32_t) << " 字节  (固定宽度，跨平台一致)\n";
    std::cout << "void*     : " << sizeof(void*) << " 字节  (指针，跟类型无关)\n";

    // ---------- 整数溢出 ----------
    section("整数溢出：不报错，只悄悄出错");
    const int kMaxInt = INT_MAX;
    volatile int vmax = kMaxInt;        // volatile 阻止编译器提前算出结果
    std::cout << "INT_MAX     = " << kMaxInt << "\n";
    std::cout << "INT_MAX + 1 = " << vmax + 1 << "  <- 溢出成负数\n";
    std::cout << "结论: 参数规模 / 字节数用 int64_t，int 只到 21 亿\n";

    // ---------- 1.3 四种初始化 ----------
    section("1.3 四种初始化与窄化");
    int a = 5;          // 拷贝初始化
    int b(5);           // 直接初始化
    int c{5};           // 列表初始化（推荐）
    int d = {5};        // 拷贝列表初始化
    int e{};            // 值初始化为 0
    std::cout << "a+b+c+d = " << a + b + c + d << "  e = " << e << "\n";

    int narrowed = 3.99;    // 合法，但悄悄丢掉小数部分
    std::cout << "int narrowed = 3.99  ->  " << narrowed << "   (静默丢精度)\n";
    // int bad{3.99};       // 取消注释：编译错误，花括号不允许窄化

    // ---------- 1.4 const / constexpr / auto ----------
    section("1.4 const / constexpr / auto");
    const int kMaxSeq = 2048;
    constexpr int kBatch = 8;
    constexpr int kTotal = kMaxSeq * kBatch;   // 编译期算好
    std::cout << "kMaxSeq=" << kMaxSeq << " kBatch=" << kBatch
              << " kTotal=" << kTotal << " (编译期常量)\n";

    auto i = 42;          // int
    auto dbl = 3.14;      // double
    auto f = 3.14f;       // float
    std::cout << "auto 推导: sizeof(i)=" << sizeof(i)
              << " sizeof(dbl)=" << sizeof(dbl)
              << " sizeof(f)=" << sizeof(f) << "\n";

    // ---------- 1.5 运算符与类型转换 ----------
    section("1.5 整数除法与隐式转换");
    const int x = 7, y = 2;
    std::cout << "7 / 2       = " << x / y << "   (整数除法，小数被丢弃)\n";
    std::cout << "7 % 2       = " << x % y << "   (取余)\n";
    std::cout << "7.0 / 2     = " << 7.0 / y << " (有一边是浮点就是浮点除法)\n";
    std::cout << "-7 / 2      = " << -7 / 2 << "  (向零取整，不是向下取整)\n";
    std::cout << "-7 % 2      = " << -7 % 2 << "  (余数符号跟着被除数)\n";
    std::cout << "static_cast<double>(7)/2 = " << static_cast<double>(x) / y << "\n";

    const bool flag = 42;          // 非零即真
    std::cout << "bool flag = 42  ->  " << flag << "\n";
    const unsigned int u = 0;
    std::cout << "unsigned 0 - 1 = " << u - 1 << "  <- 无符号下溢\n";

    // ---------- 1.6 控制流 ----------
    section("1.6 控制流");
    for (int k = 0; k < 10; ++k) {
        if (k == 3) continue;      // 跳过
        if (k == 7) break;         // 结束
        std::cout << k << " ";
    }
    std::cout << " <- for + continue + break\n";

    int op = 2;
    switch (op) {
        case 1: std::cout << "switch: 加法\n"; break;
        case 2: std::cout << "switch: 减法\n"; break;
        case 3:
        case 4: std::cout << "switch: 乘法或除法\n"; break;
        default: std::cout << "switch: 未知\n"; break;
    }

    int n = 5;
    std::cout << "while 倒序: ";
    while (n > 0) {
        std::cout << n << " ";
        --n;
    }
    std::cout << "\n";

    // 双重循环打印乘法表一角
    std::cout << "乘法表:\n";
    for (int r = 1; r <= 3; ++r) {
        for (int col = 1; col <= r; ++col) {
            std::cout << r * col << " ";
        }
        std::cout << "\n";
    }

    // ---------- 1.7 作用域与生命周期 ----------
    section("1.7 作用域与生命周期");
    {
        int inner = 100;
        std::cout << "内层作用域 inner = " << inner << "\n";
    }
    std::cout << "离开内层，inner 已销毁\n";

    static int counter = 0;        // 静态局部变量：只初始化一次
    for (int k = 0; k < 3; ++k) {
        static int calls = 0;      // 每次循环不会重置
        ++calls;
        ++counter;
        std::cout << "第 " << k + 1 << " 轮: calls=" << calls << " counter=" << counter << "\n";
    }
    std::cout << "结论: static 局部变量在数据段，只初始化一次\n";

    // ---------- 1.8 格式化输出 ----------
    section("1.8 格式化输出");
    const double pi = 3.14159265358979;
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "pi = " << pi << "\n";
    std::cout << std::setw(8) << 111 << std::setw(8) << 22 << "\n";

    std::cout << "\n第 1 章演示结束\n";
    return 0;
}
