# ============================================================
# 第 2 章 · 容器与数据结构
# 运行: python ch02_data.py
# ============================================================
import copy
from collections import deque, Counter


def section(title: str) -> None:
    print(f"\n===== {title} =====")


def main() -> None:
    # ---------- 2.1 list ----------
    section("2.1 list：动态数组")
    a = [1, 2, 3]
    a.append(4)
    a.extend([5, 6])
    a.insert(0, 99)
    print("增后:", a)
    a.remove(99)
    last = a.pop()
    first = a.pop(0)
    print("pop 尾部:", last, " pop 头部:", first, " 剩:", a)
    print("index(3) =", a.index(3), " count(3) =", a.count(3))
    a[0] = 100
    print("改后:", a)

    # 头部插入慢，deque 快
    q = deque([1, 2, 3])
    q.appendleft(0)
    q.append(4)
    print("deque popleft:", q.popleft(), " pop:", q.pop(), " 剩:", q)

    # ---------- 2.2 tuple ----------
    section("2.2 tuple：不可变序列")
    t = (1, 2, 3)
    print("t[0]=", t[0], " t[-1]=", t[-1], " len=", len(t))
    point = {(0, 0): "origin", (1, 2): "point"}
    print("tuple 当 dict key:", point[(0, 0)])
    weird = ([1, 2],)
    weird[0].append(3)
    print("tuple 内含 list 仍可改:", weird)
    x, y, z = t
    print("解包:", x, y, z)

    # ---------- 2.3 dict ----------
    section("2.3 dict：哈希表")
    cfg = {"model": "qwen2.5-1.5b", "max_len": 2048}
    print("get 存在:", cfg["model"])
    print("get 默认值:", cfg.get("temperature", 0.7))
    cfg["eager"] = True
    cfg.update({"gpu_util": 0.85})
    print("写后:", cfg)
    del cfg["eager"]
    print("pop:", cfg.pop("gpu_util", None))
    print("in:", "model" in cfg, "xx" in cfg)
    print("合并 |:", {"x": 1} | {"y": 2})

    words = ["a", "b", "a", "c", "a"]
    counts = {}
    for w in words:
        counts[w] = counts.get(w, 0) + 1
    print("手动计数:", counts)
    print("Counter:", Counter(words))

    # ---------- 2.4 set ----------
    section("2.4 set：去重与集合运算")
    s = {1, 2, 2, 3}
    print("set:", s)
    s2 = {2, 3, 4}
    print("并:", s | s2, " 交:", s & s2, " 差:", s - s2, " 对称差:", s ^ s2)
    a_set = {1, 2, 3}
    a_set.add(9)
    a_set.discard(1)
    print("add/discard 后:", a_set, " 子集判断:", a_set <= {2, 3, 9, 100})
    print("空集合:", type(set()), type({}))

    # ---------- 2.5 切片与解包 ----------
    section("2.5 切片与解包")
    arr = list(range(10))
    print("arr[2:5]  =", arr[2:5])
    print("arr[:3]   =", arr[:3])
    print("arr[7:]   =", arr[7:])
    print("arr[::2]  =", arr[::2])
    print("arr[::-1] =", arr[::-1])
    print("arr[8:2:-1] =", arr[8:2:-1])
    print("arr[-3:]  =", arr[-3:])
    b = [1, 2, 3, 4, 5]
    b[1:3] = [20, 30, 40]
    print("切片赋值:", b)

    first, *middle, last = [1, 2, 3, 4, 5]
    print("星号解包:", first, middle, last)
    *head, tail = [1, 2, 3, 4]
    print("星号解包2:", head, tail)

    def stats(nums):
        return sum(nums), min(nums), max(nums)

    total, lo, hi = stats([3, 1, 4])
    print("多返回值:", total, lo, hi)

    # ---------- 2.6 推导式 ----------
    section("2.6 推导式")
    squares = [x * x for x in range(6)]
    print("平方:", squares)
    evens = [x for x in range(10) if x % 2 == 0]
    print("偶数:", evens)
    labels = ["even" if x % 2 == 0 else "odd" for x in range(4)]
    print("条件表达式:", labels)
    pairs = [(i, j) for i in range(2) for j in range(3)]
    print("嵌套推导:", pairs)
    filtered = [(i, j) for i in range(3) for j in range(3) if i != j]
    print("嵌套+过滤:", filtered)
    matrix = [[0] * 3 for _ in range(2)]
    print("二维矩阵:", matrix)

    d = {"a": 1, "b": 2}
    print("字典推导:", {k: v * 2 for k, v in d.items()})
    print("字典反转:", {v: k for k, v in d.items()})
    print("集合推导:", {x % 3 for x in range(10)})

    gen = (x * x for x in range(1000000))
    print("生成器前三个:", next(gen), next(gen), next(gen), type(gen))
    print("sum 生成器:", sum(x * x for x in range(1000000)))

    # ---------- 2.7 迭代器与生成器 ----------
    section("2.7 迭代器与生成器")
    nums = [1, 2, 3]
    it = iter(nums)
    print("next:", next(it), next(it), next(it))
    print("耗尽后再 list:", list(it))

    def count_down(n):
        while n > 0:
            yield n
            n -= 1

    print("count_down:", list(count_down(5)))

    def fib():
        a, b = 0, 1
        while True:
            yield a
            a, b = b, a + b

    g = fib()
    print("fib 前 10:", [next(g) for _ in range(10)])

    # ---------- 2.8 深浅拷贝 ----------
    section("2.8 深浅拷贝")
    a2 = [[1, 2], [3, 4]]
    c2 = a2.copy()
    c2.append([5, 6])
    c2[0].append(99)
    print("浅拷贝后 a2 =", a2)
    print("浅拷贝后 c2 =", c2)

    d2 = copy.deepcopy(a2)
    d2[0].append(100)
    print("深拷贝后 a2 =", a2)
    print("深拷贝后 d2 =", d2)

    # ---------- 2.9 排序 ----------
    section("2.9 排序与 key")
    nums2 = [5, 2, 9, 1]
    print("sorted:", sorted(nums2))
    print("reverse:", sorted(nums2, reverse=True))
    print("原列表未变:", nums2)

    wlist = ["apple", "Banana", "cherry", "date"]
    print("默认:", sorted(wlist))
    print("按长度:", sorted(wlist, key=len))
    print("忽略大小写:", sorted(wlist, key=str.lower))

    students = [("alice", 90), ("bob", 95), ("carol", 90)]
    print("多关键字:", sorted(students, key=lambda s: (-s[1], s[0])))

    scores = {"alice": 90, "bob": 95, "carol": 88}
    print("按 value:", sorted(scores.items(), key=lambda kv: kv[1], reverse=True))

    prs = [(2, "b"), (1, "a"), (2, "a")]
    print("元组排序:", sorted(prs))
    print("按首元素降序:", sorted(prs, key=lambda p: p[0], reverse=True))

    print("\n第 2 章演示结束")


if __name__ == "__main__":
    main()
