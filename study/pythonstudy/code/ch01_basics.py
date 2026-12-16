# ============================================================
# 第 1 章 · 语言基础
# 运行: python ch01_basics.py
# ============================================================


module_counter = 0       # 模块级变量（全局）


def inc_global() -> None:
    global module_counter
    module_counter += 1


def section(title: str) -> None:
    print(f"\n===== {title} =====")


def main() -> None:
    # ---------- 1.2 对象模型 ----------
    section("1.2 对象模型：变量是名字")
    a = [1, 2, 3]
    b = a
    print("a 和 b 是同一个对象:", a is b)
    print("id(a) == id(b):", id(a) == id(b))
    b.append(4)
    print("通过 b.append(4) 后 a =", a)

    c = a.copy()
    c.append(5)
    print("a =", a)
    print("c =", c)
    print("a is c:", a is c)

    x = 10
    y = x
    x = x + 1
    print("不可变类型：x =", x, " y =", y)

    s = "hello"
    t = s
    s += " world"
    print("字符串：s =", s, " t =", t)

    # ---------- 1.3 数字与运算符 ----------
    section("1.3 数字与运算符")
    print("7 / 2   =", 7 / 2)
    print("7 // 2  =", 7 // 2)
    print("7 % 2   =", 7 % 2)
    print("-7 // 2 =", -7 // 2)
    print("2 ** 10 =", 2 ** 10)
    print("10**30  =", 10 ** 30, type(10 ** 30))
    print("True + True =", True + True)
    print("0.1 + 0.2 =", 0.1 + 0.2, "== 0.3 ?", 0.1 + 0.2 == 0.3)
    import math
    print("math.isclose:", math.isclose(0.1 + 0.2, 0.3))

    # ---------- 1.4 字符串 ----------
    section("1.4 字符串与 f-string")
    s = "Hello, Python"
    print("s[0] =", s[0], " s[-1] =", s[-1], " s[:5] =", s[:5])
    print("s[::2] =", s[::2], " s[::-1] =", s[::-1])
    print("len =", len(s))
    print(s.upper(), "|", s.lower(), "|", s.replace("Python", "C++"))
    print("split:", s.split(","))
    print("join:", "-".join(["a", "b", "c"]))
    print("in:", "python" in s.lower(), " find:", s.find("Python"))

    model = "qwen2.5-1.5b"
    max_len = 2048
    util = 0.8547
    print(f"model={model} max_len={max_len}")
    print(f"两个长度拼一起: {len(model) + max_len}")
    print(f"gpu_util={util:.2f}")
    print(f"|{model:>15}|")
    print(f"|{model:<15}|")
    print(f"|{model:^15}|")
    print(f"{model=} {max_len=}")
    print(f"{1234567890:,}")
    print(f"{util:.1%}")

    # ---------- 1.5 None 与真值 ----------
    section("1.5 None 与真值判断")
    for v in [0, 1, "", "0", [], [0], {}, None, -1]:
        print(f"  {v!r:>8} -> {'真' if v else '假'}")

    # ---------- 1.6 控制流 ----------
    section("1.6 控制流")
    score = 85
    if score >= 90:
        grade = "A"
    elif score >= 80:
        grade = "B"
    elif score >= 60:
        grade = "C"
    else:
        grade = "D"
    print("grade:", grade, " level:", "pass" if score >= 60 else "fail")

    def describe(op):
        match op:
            case "+" | "add":
                return "加法"
            case "-" | "sub":
                return "减法"
            case _:
                return "未知"

    print(describe("add"), describe("sub"), describe("???"))

    print("range(5):", end=" ")
    for i in range(5):
        print(i, end=" ")
    print()
    print("range(2,10,3):", end=" ")
    for i in range(2, 10, 3):
        print(i, end=" ")
    print()
    print("倒序:", end=" ")
    for i in range(4, -1, -1):
        print(i, end=" ")
    print()
    print("enumerate:", end=" ")
    for idx, val in enumerate(["a", "b", "c"]):
        print(f"{idx}:{val}", end=" ")
    print()
    print("zip:", end=" ")
    for p, q in zip([1, 2, 3], ["x", "y", "z"]):
        print(f"{p}{q}", end=" ")
    print()

    for i in range(10):
        if i == 3:
            continue
        if i == 7:
            break
        print(i, end=" ")
    print()

    target = 8
    for i in range(10):
        if i == target:
            print("找到了", i)
            break
    else:
        print("没找到")

    # ---------- 1.7 函数与参数 ----------
    section("1.7 函数与参数")
    def greet(name, greeting="hello"):
        print(f"{greeting}, {name}")

    greet("tom")
    greet("tom", "hi")
    greet(greeting="hey", name="tom")

    def total(*nums):
        print(f"收到 {len(nums)} 个: {nums} -> 和 {sum(nums)}")

    total(1, 2)
    total(1, 2, 3, 4)
    total(*[1, 2, 3])

    def show_config(**kwargs):
        for k, v in kwargs.items():
            print(f"  {k} = {v}")

    show_config(model="qwen2.5-1.5b", max_len=2048, eager=True)
    show_config(**{"model": "llama3", "max_len": 4096})

    def bad_append(v, lst=[]):
        lst.append(v)
        return lst

    print("bad :", bad_append(1))
    print("      ", bad_append(2))
    print("      ", bad_append(3))

    def good_append(v, lst=None):
        if lst is None:
            lst = []
        lst.append(v)
        return lst

    print("good:", good_append(1), good_append(2), good_append(3))

    # ---------- 1.8 作用域 ----------
    section("1.8 作用域 LEGB")
    gx = "全局"

    def outer():
        gx = "外层"

        def inner():
            gx = "内层"
            print("inner 看到:", gx)

        inner()
        print("outer 看到:", gx)

    outer()
    print("模块看到:", gx)

    inc_global()
    inc_global()
    print("global 改模块变量: module_counter =", module_counter)

    counter = [0]          # 函数内改外层变量（main 是函数）

    def inc2():
        nonlocal counter
        counter[0] += 1

    inc2()
    inc2()
    print("闭包改外层: counter =", counter[0])

    def make_counter():
        n = 0

        def step():
            nonlocal n
            n += 1
            return n

        return step

    c = make_counter()
    print("闭包计数器:", c(), c(), c())

    def make_multiplier(k):
        def mul(v):
            return v * k

        return mul

    print("闭包乘法:", make_multiplier(2)(10), make_multiplier(3)(10))

    print("\n第 1 章演示结束")


if __name__ == "__main__":
    main()
