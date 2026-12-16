# ============================================================
# 第 6 章 · NumPy 与向量化
# 运行: python ch06_numpy.py   （需要 numpy，已装 2.1.2）
# ============================================================
import time
import numpy as np


def section(title: str) -> None:
    print(f"\n===== {title} =====")


def main() -> None:
    # ---------- 6.1 创建数组 ----------
    section("6.1 创建 ndarray")
    a = np.array([1, 2, 3, 4], dtype=np.float32)
    print("a:", a, " dtype:", a.dtype, " shape:", a.shape, " ndim:", a.ndim)
    print("nbytes:", a.nbytes, "字节（4 个 float32）")

    print("zeros((2,3)):\n", np.zeros((2, 3)))
    print("ones((2,2)):\n", np.ones((2, 2)))
    print("arange(0, 10, 3):", np.arange(0, 10, 3))
    print("linspace(0, 1, 5):", np.linspace(0, 1, 5))

    rng = np.random.default_rng(42)
    print("随机 (2,2):\n", np.round(rng.normal(size=(2, 2)), 3))

    # ---------- 6.2 dtype 与内存 ----------
    section("6.2 dtype 决定内存与速度")
    for dt in (np.int8, np.int32, np.int64, np.float16, np.float32, np.float64):
        arr = np.zeros(1000, dtype=dt)
        print(f"  {dt.__name__:8} 每元素 {arr.itemsize} 字节，1000 个 = {arr.nbytes} 字节")

    # ---------- 6.3 shape 与 stride ----------
    section("6.3 shape 与 stride：同一块内存的两种看法")
    x = np.arange(6, dtype=np.int32)
    m = x.reshape(2, 3)
    print("x 的 shape:", x.shape, " stride:", x.strides)
    print("m 的 shape:", m.shape, " stride:", m.strides)
    print("m =\n", m)
    print("m 和 x 共享内存吗:", np.shares_memory(x, m))

    mt = m.T
    print("m.T shape:", mt.shape, " stride:", mt.strides)
    print("m.T 也共享内存吗:", np.shares_memory(m, mt))
    print("m.T 的“连续”吗:", mt.flags["C_CONTIGUOUS"])

    # 不是所有 reshape 都能零拷贝
    y = np.array([1, 2, 3, 4, 5, 6, 7, 8])
    print("reshape 后共享:", np.shares_memory(y, y.reshape(2, 4)))
    try:
        z = y.reshape(3, 3)
    except ValueError as e:
        print("无法 reshape 3x3:", e)

    # ---------- 6.4 视图 vs 拷贝 ----------
    section("6.4 切片是视图，不是拷贝")
    base = np.arange(10)
    view = base[2:5]                 # 视图
    copy_ = base[2:5].copy()         # 拷贝
    view[0] = 99
    copy_[1] = 88
    print("base   :", base)
    print("view   :", view, " (修改会影响 base)")
    print("copy_  :", copy_, " (不影响 base)")
    print("base 也变了？ base[2] =", base[2])

    # ---------- 6.5 向量化 vs Python 循环 ----------
    section("6.5 向量化：同样的计算，快多少倍")
    n = 1_000_000
    py_list = list(range(n))
    np_arr = np.arange(n, dtype=np.float64)

    t0 = time.perf_counter()
    py_result = [i * i + 1 for i in py_list]
    t_py = time.perf_counter() - t0

    t0 = time.perf_counter()
    np_result = np_arr * np_arr + 1
    t_np = time.perf_counter() - t0

    print(f"Python 列表推导式: {t_py * 1000:8.2f} ms")
    print(f"NumPy 向量化:      {t_np * 1000:8.2f} ms")
    print(f"快 {t_py / t_np:.1f} 倍")
    print("前三个结果一致:", list(np_result[:3]) == [float(v) for v in py_result[:3]])

    # 对比内存
    import sys
    print(f"Python list 内存约 {sys.getsizeof(py_list) / 1024 / 1024:.1f} MB（指针）+ int 对象")
    print(f"NumPy 数组内存    {np_arr.nbytes / 1024 / 1024:.1f} MB")

    # ---------- 6.6 广播 ----------
    section("6.6 广播 broadcast")
    a = np.arange(6).reshape(2, 3)
    b = np.array([10, 20, 30])
    print("a =\n", a)
    print("a + b =\n", a + b)
    print("形状 (2,3) + (3,) -> 自动扩展为 (2,3)")

    col = np.array([[1], [2]])
    print("(2,3) + (2,1) -> (2,3):\n", a + col)

    # 归一化：典型的广播用法
    data = np.array([[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]])
    mean = data.mean(axis=0)
    std = data.std(axis=0)
    print("每列均值:", mean)
    print("标准化后:\n", np.round((data - mean) / std, 3))

    # ---------- 6.7 布尔索引与筛选 ----------
    section("6.7 布尔索引与 where")
    arr = np.array([5, 2, 8, 1, 9, 3])
    mask = arr > 4
    print("mask:", mask)
    print("arr[mask]:", arr[mask])
    print("arr[arr % 2 == 1]:", arr[arr % 2 == 1])
    print("where:", np.where(arr > 4, arr, 0))
    print("clip:", np.clip(arr, 2, 8))
    print("sum/mean/max:", arr.sum(), arr.mean(), arr.max())

    # ---------- 6.8 矩阵运算 ----------
    section("6.8 矩阵运算：注意 @ 和 * 的区别")
    A = np.array([[1.0, 2.0], [3.0, 4.0]])
    B = np.array([[5.0, 6.0], [7.0, 8.0]])
    print("A * B（逐元素）:\n", A * B)
    print("A @ B（矩阵乘）:\n", A @ B)
    print("A.T（转置）:\n", A.T)
    print("A 的逆:\n", np.round(np.linalg.inv(A), 3))
    print("特征值:", np.round(np.linalg.eigvals(A), 3))

    # ---------- 6.9 Softmax：AI 里最常用的公式 ----------
    section("6.9 向量化实现 softmax（数值稳定版）")
    logits = np.array([2.0, 1.0, 0.1], dtype=np.float64)
    shifted = logits - logits.max()          # 减去最大值防溢出
    exp = np.exp(shifted)
    probs = exp / exp.sum()
    print("logits:", logits)
    print("softmax:", np.round(probs, 4))
    print("和为 1:", np.isclose(probs.sum(), 1.0))

    # ---------- 6.10 性能：矩阵乘法 ----------
    section("6.10 矩阵乘法性能：@ vs Python 三重循环")
    n = 200
    rng2 = np.random.default_rng(0)
    M1 = rng2.random((n, n))
    M2 = rng2.random((n, n))

    t0 = time.perf_counter()
    C_np = M1 @ M2
    t_np_mat = time.perf_counter() - t0

    # Python 三重循环只算小规模，太大太慢
    small = 80
    S1 = M1[:small, :small]
    S2 = M2[:small, :small]
    t0 = time.perf_counter()
    C_py = [[0.0] * small for _ in range(small)]
    for i in range(small):
        for k in range(small):
            aik = S1[i][k]
            for j in range(small):
                C_py[i][j] += aik * S2[k][j]
    t_py_mat = time.perf_counter() - t0

    print(f"NumPy @ ({n}x{n}):        {t_np_mat * 1000:8.2f} ms")
    print(f"Python 三重循环 ({small}x{small}): {t_py_mat * 1000:8.2f} ms")
    print(f"若按同规模估算，NumPy 快至少 {t_py_mat / max(t_np_mat, 1e-9):.0f} 倍（规模不同，仅作量级参考）")

    # ---------- 6.11 聚合与轴向 ----------
    section("6.11 axis 的含义")
    m2 = np.array([[1, 2, 3], [4, 5, 6]])
    print("m2 =\n", m2)
    print("sum():        ", m2.sum())
    print("sum(axis=0):  ", m2.sum(axis=0), " <- 按列求和，结果长度=列数")
    print("sum(axis=1):  ", m2.sum(axis=1), " <- 按行求和，结果长度=行数")
    print("mean(axis=1): ", m2.mean(axis=1))
    print("argmax(axis=1):", m2.argmax(axis=1))

    print("\n第 6 章演示结束")


if __name__ == "__main__":
    main()
