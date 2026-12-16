// ============================================================
// 第 5 章 · STL 标准库
// 编译: g++ -std=c++17 -Wall -Wextra -O2 ch05_stl.cpp -o ch05.exe
// ============================================================
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <map>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <numeric>
#include <sstream>
#include <utility>
#include <queue>
#include <functional>

namespace {

void section(const char* title) {
    std::cout << "\n===== " << title << " =====\n";
}

void print(const std::vector<int>& v) {
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

}  // namespace

int main() {
    // ---------- 5.2 vector ----------
    section("5.2 vector 基本操作");
    std::vector<int> v{5, 2, 8, 1, 9, 3};
    std::cout << "初始:            "; print(v);
    std::cout << "size=" << v.size() << "  capacity=" << v.capacity() << "\n";

    v.push_back(7);
    std::cout << "push_back(7):    "; print(v);
    std::cout << "front=" << v.front() << " back=" << v.back() << "\n";
    std::cout << "v[2]=" << v[2] << " at(2)=" << v.at(2) << "\n";
    v.pop_back();
    v.erase(v.begin());
    std::cout << "pop + erase 首:  "; print(v);

    // ---------- 5.2 扩容规律 ----------
    section("5.2 扩容规律：capacity 翻倍");
    std::vector<int> grow;
    for (int i = 0; i < 10; ++i) {
        grow.push_back(i);
        std::cout << "  push " << i << " -> size=" << grow.size()
                  << " cap=" << grow.capacity() << "\n";
    }
    std::vector<int> reserved;
    reserved.reserve(10);
    for (int i = 0; i < 10; ++i) reserved.push_back(i);
    std::cout << "  reserve(10) 后 cap=" << reserved.capacity() << "（只扩容一次）\n";

    // ---------- 5.3 erase-remove 惯用法 ----------
    section("5.3 删除满足条件的元素（erase-remove）");
    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8};
    nums.erase(std::remove_if(nums.begin(), nums.end(),
                              [](int x) { return x % 2 == 0; }),
               nums.end());
    std::cout << "删掉偶数后: "; print(nums);

    // 更推荐：it = v.erase(it) 的写法
    std::vector<int> nums2{1, 2, 3, 4, 5, 6};
    for (auto it = nums2.begin(); it != nums2.end(); ) {
        if (*it % 2 == 0) it = nums2.erase(it);
        else ++it;
    }
    std::cout << "迭代器版本: "; print(nums2);

    // ---------- 5.4 string ----------
    section("5.4 string");
    std::string s = "hello";
    s += ", world";
    std::cout << "s = " << s << "  size=" << s.size() << "\n";
    std::cout << "find(\"world\") = " << s.find("world") << "\n";
    std::cout << "找不到时 == npos: " << (s.find("xyz") == std::string::npos) << "\n";
    std::cout << "substr(0,5) = " << s.substr(0, 5) << "\n";
    std::cout << "stoi(\"123\") + 1 = " << std::stoi("123") + 1 << "\n";

    // ---------- 5.6 map / unordered_map ----------
    section("5.6 map 与 unordered_map");
    std::map<std::string, int> ordered;
    ordered["b"] = 2;
    ordered["a"] = 1;
    ordered["c"] = 3;
    std::cout << "map（按 key 排序）: ";
    for (const auto& [key, val] : ordered) std::cout << key << "=" << val << " ";
    std::cout << "\n";

    std::unordered_map<std::string, int> hashed;
    hashed["b"] = 2;
    hashed["a"] = 1;
    hashed["c"] = 3;
    std::cout << "unordered_map（顺序不保证）: ";
    for (const auto& kv : hashed) std::cout << kv.first << "=" << kv.second << " ";
    std::cout << "\n";

    // 查询的正确姿势
    std::cout << "find(\"a\") 是否命中: " << (ordered.find("a") != ordered.end()) << "\n";
    std::cout << "find(\"zzz\") 是否命中: " << (ordered.find("zzz") != ordered.end()) << "\n";
    std::cout << "注意：不要用 m[key] 判断存在，它会插入新元素\n";

    // ---------- 5.6 set ----------
    section("5.6 set：去重 + 有序");
    std::vector<int> dup{5, 3, 5, 1, 3, 9};
    std::set<int> uniq(dup.begin(), dup.end());
    std::cout << "去重排序后: ";
    for (int x : uniq) std::cout << x << " ";
    std::cout << "\n";

    // ---------- 5.8 算法库 ----------
    section("5.8 常用算法");
    std::vector<int> algo{5, 2, 8, 1, 9, 3};
    std::sort(algo.begin(), algo.end());
    std::cout << "sort:        "; print(algo);

    std::sort(algo.begin(), algo.end(), std::greater<int>());
    std::cout << "sort desc:   "; print(algo);

    auto it = std::find(algo.begin(), algo.end(), 8);
    std::cout << "find(8) 下标: " << (it - algo.begin()) << "\n";
    std::cout << "count_if(>5): "
              << std::count_if(algo.begin(), algo.end(), [](int x) { return x > 5; }) << "\n";
    std::cout << "accumulate:  " << std::accumulate(algo.begin(), algo.end(), 0LL) << "\n";
    std::cout << "max: " << *std::max_element(algo.begin(), algo.end())
              << "  min: " << *std::min_element(algo.begin(), algo.end()) << "\n";

    std::transform(algo.begin(), algo.end(), algo.begin(), [](int x) { return x * 2; });
    std::cout << "transform*2: "; print(algo);

    std::reverse(algo.begin(), algo.end());
    std::cout << "reverse:     "; print(algo);
    std::cout << "is_sorted:   " << std::is_sorted(algo.begin(), algo.end()) << "\n";

    // ---------- 5.9 lambda 捕获 ----------
    section("5.9 lambda 捕获方式");
    int base = 10;
    auto by_value = [base]() { return base; };
    auto by_ref = [&base]() { return base; };
    base = 99;
    std::cout << "值捕获（快照）: " << by_value() << "\n";
    std::cout << "引用捕获（实时）: " << by_ref() << "\n";

    int counter = 0;
    auto mutable_lambda = [counter]() mutable { return ++counter; };
    std::cout << "mutable 两次调用: " << mutable_lambda() << " " << mutable_lambda() << "\n";
    std::cout << "外部 counter 不受影响: " << counter << "\n";

    // ---------- 5.10 pair / optional ----------
    section("5.10 pair");
    std::vector<std::pair<int, std::string>> pairs{{2, "b"}, {1, "a"}, {2, "a"}};
    std::sort(pairs.begin(), pairs.end());       // pair 自带字典序
    std::cout << "排序后: ";
    for (const auto& [k, val] : pairs) std::cout << "(" << k << "," << val << ") ";
    std::cout << "\n";

    // ---------- 5.11 实战：词频统计 TopK ----------
    section("5.11 实战：词频统计与 TopK");
    const std::string text =
        "the quick brown fox jumps over the lazy dog "
        "the dog barks and the fox runs";

    std::unordered_map<std::string, int> freq;
    std::istringstream iss(text);
    std::string word;
    while (iss >> word) {
        ++freq[word];
    }
    std::cout << "不同单词数: " << freq.size() << "\n";

    std::vector<std::pair<std::string, int>> items(freq.begin(), freq.end());
    std::sort(items.begin(), items.end(), [](const auto& l, const auto& r) {
        if (l.second != r.second) return l.second > r.second;
        return l.first < r.first;
    });

    std::cout << "Top 5:\n";
    for (std::size_t i = 0; i < 5 && i < items.size(); ++i) {
        std::cout << "  " << i + 1 << ". " << std::setw(6) << std::left
                  << items[i].first << " x " << items[i].second << "\n";
    }

    // ---------- TopK 用堆 ----------
    std::vector<int> raw{5, 1, 9, 3, 7, 2, 8, 6, 4, 0};
    std::priority_queue<int, std::vector<int>, std::greater<int>> min_heap;
    const int k = 3;
    for (int x : raw) {
        if (static_cast<int>(min_heap.size()) < k) {
            min_heap.push(x);
        } else if (x > min_heap.top()) {
            min_heap.pop();
            min_heap.push(x);
        }
    }
    std::cout << "TopK(3) 用小顶堆: ";
    std::vector<int> top;
    while (!min_heap.empty()) {
        top.push_back(min_heap.top());
        min_heap.pop();
    }
    std::sort(top.begin(), top.end(), std::greater<int>());
    print(top);

    std::cout << "\n第 5 章演示结束\n";
    return 0;
}
