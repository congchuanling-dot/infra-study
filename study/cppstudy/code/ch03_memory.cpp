// ============================================================
// 第 3 章 · 内存与指针
// 编译: g++ -std=c++17 -Wall -Wextra -O2 ch03_memory.cpp -o ch03.exe
// ============================================================
#include <iostream>
#include <cstdint>
#include <string>

namespace {

void section(const char* title) {
    std::cout << "\n===== " << title << " =====\n";
}

}  // namespace

// 全局变量：数据段 / BSS 段
int g_initialized = 10;       // 数据段
int g_uninitialized;          // BSS 段（自动清零）

// RAII 演示：析构函数自动释放
class IntBuffer {
public:
    explicit IntBuffer(int n) : n_(n), data_(new int[n]()) {
        std::cout << "  [构造] 申请 " << n_ << " 个 int（" << n_ * 4 << " 字节）\n";
    }
    ~IntBuffer() {
        delete[] data_;
        std::cout << "  [析构] 自动释放\n";
    }
    IntBuffer(const IntBuffer&) = delete;              // 禁止拷贝，避免双主
    IntBuffer& operator=(const IntBuffer&) = delete;

    int& operator[](int i) { return data_[i]; }
    int size() const { return n_; }

private:
    int n_;
    int* data_;
};

int main() {
    // ---------- 3.1 内存分区 ----------
    section("3.1 变量都在哪块内存");
    const int local = 20;
    static int static_local = 30;
    int* heap = new int(40);

    std::cout << "代码段 main 地址   : " << reinterpret_cast<const void*>(&main) << "\n";
    std::cout << "数据段 g_initialized: " << static_cast<void*>(&g_initialized) << "\n";
    std::cout << "BSS 段 g_uninit     : " << static_cast<void*>(&g_uninitialized) << "\n";
    std::cout << "数据段 static_local : " << static_cast<void*>(&static_local) << "\n";
    std::cout << "堆   (heap 指向)    : " << static_cast<void*>(heap) << "\n";
    std::cout << "栈   (local)        : " << static_cast<const void*>(&local) << "\n";
    std::cout << "未初始化全局值      : " << g_uninitialized << "  (BSS 自动清零)\n";
    delete heap;
    heap = nullptr;

    // ---------- 3.3 指针基础 ----------
    section("3.3 指针基础");
    int value = 42;
    int* p = &value;
    std::cout << "value = " << value << "\n";
    std::cout << "&value = " << static_cast<void*>(&value) << "\n";
    std::cout << "p      = " << static_cast<void*>(p) << "  (同一个地址)\n";
    std::cout << "*p     = " << *p << "  (解引用)\n";
    *p = 100;
    std::cout << "改 *p 后 value = " << value << "\n";
    std::cout << "sizeof(p) = " << sizeof(p) << " 字节（指针大小与指向类型无关）\n";

    // ---------- 3.4 nullptr ----------
    section("3.4 nullptr");
    int* null_ptr = nullptr;
    std::cout << "空指针判空: " << (null_ptr == nullptr) << "\n";
    std::cout << "解引用空指针会崩溃，所以用前必须判空\n";

    // ---------- 3.5 指针算术 ----------
    section("3.5 指针算术：单位是元素个数");
    int arr[5] = {10, 20, 30, 40, 50};
    int* pa = arr;
    std::cout << "sizeof(arr) = " << sizeof(arr) << " 字节（5 个 int）\n";
    std::cout << "pa      = " << static_cast<void*>(pa) << "\n";
    std::cout << "pa + 1  = " << static_cast<void*>(pa + 1) << "  (前进 4 字节)\n";

    char* pc = reinterpret_cast<char*>(arr);
    std::cout << "pc      = " << static_cast<void*>(pc) << "\n";
    std::cout << "pc + 1  = " << static_cast<void*>(pc + 1) << "  (前进 1 字节)\n";

    std::cout << "arr[2]=" << arr[2] << "  *(arr+2)=" << *(arr + 2)
              << "  *(2+arr)=" << *(2 + arr) << "  (三种写法等价)\n";

    int sum = 0;
    for (const int* q = arr; q != arr + 5; ++q) {
        sum += *q;
    }
    std::cout << "指针遍历求和 = " << sum << "\n";

    // ---------- 3.6 数组退化 ----------
    section("3.6 数组退化");
    // 参数写成 int a[5] 也会退化成 int*，sizeof 拿不到数组大小
    auto size_by_ptr = [](int* a) { return sizeof(a); };
    // 传数组的引用才能保留长度信息
    auto size_by_ref = [](int (&a)[5]) { return sizeof(a); };

    std::cout << "main 里 sizeof(arr)          = " << sizeof(arr) << " 字节\n";
    std::cout << "参数为 int* 时 sizeof         = " << size_by_ptr(arr)
              << " 字节  <- 已退化成指针\n";
    std::cout << "参数为 int(&)[5] 时 sizeof    = " << size_by_ref(arr) << " 字节\n";
    std::cout << "结论: 函数收到数组必须额外传长度，或者直接用 std::vector\n";

    // ---------- 3.7 堆：new / delete ----------
    section("3.7 堆分配");
    int* one = new int(7);
    std::cout << "*one = " << *one << "\n";
    delete one;
    one = nullptr;                     // 好习惯：删除后置空，防止悬垂

    const int n = 5;
    int* many = new int[n]();          // 空括号 = 全部初始化为 0
    for (int i = 0; i < n; ++i) many[i] = i * i;
    std::cout << "动态数组: ";
    for (int i = 0; i < n; ++i) std::cout << many[i] << " ";
    std::cout << "\n";
    delete[] many;                     // 数组必须用 delete[]
    many = nullptr;

    // ---------- 3.9 RAII ----------
    section("3.9 RAII：让析构函数负责释放");
    {
        IntBuffer buf(4);
        for (int i = 0; i < buf.size(); ++i) buf[i] = (i + 1) * 10;
        std::cout << "  buf[2] = " << buf[2] << "\n";
    }                                  // 不需要 delete，析构自动执行
    std::cout << "  作用域结束，内存已归还\n";

    // ---------- 3.10 const 与指针 ----------
    section("3.10 const 与指针的四种组合");
    int aa = 1, bb = 2;

    const int* p1 = &aa;               // 指向常量的指针：不能改 *p1
    p1 = &bb;                          // 但能改指向
    std::cout << "const int* p1: *p1=" << *p1 << " (可改指向，不可改值)\n";

    int* const p2 = &aa;               // 常量指针：不能改指向
    *p2 = 10;
    std::cout << "int* const p2: *p2=" << *p2 << " (可改值，不可改指向)\n";

    const int* const p3 = &aa;         // 都不能改
    std::cout << "const int* const p3: *p3=" << *p3 << " (都不能改)\n";

    // ---------- 引用 vs 指针 ----------
    section("3.11 引用 vs 指针");
    int num = 5;
    int& ref = num;                    // 引用：必须初始化，不能改绑
    int* ptr = &num;                   // 指针：可以改指向，可以为空
    std::cout << "ref=" << ref << " *ptr=" << *ptr << " 地址相同=" << (&ref == ptr) << "\n";

    std::cout << "\n第 3 章演示结束\n";
    return 0;
}
