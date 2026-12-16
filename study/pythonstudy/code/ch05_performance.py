# ============================================================
# 第 5 章 · 执行模型、GIL 与性能
# 运行: python ch05_performance.py
# ============================================================
import time
import timeit
import threading
import multiprocessing as mp
import asyncio
import cProfile
import pstats
import io


def section(title: str) -> None:
    print(f"\n===== {title} =====")


# ---------- CPU 密集型任务 ----------
def cpu_task(n: int) -> int:
    total = 0
    for i in range(n):
        total += i * i
    return total


# ---------- IO 密集型任务（用 sleep 模拟网络/磁盘等待） ----------
def io_task(seconds: float = 0.2) -> None:
    time.sleep(seconds)


# ---------- 多进程 worker ----------
def _mp_worker(n: int) -> int:
    return cpu_task(n)


# ---------- 异步任务 ----------
async def async_task(seconds: float = 0.2) -> None:
    await asyncio.sleep(seconds)


async def run_async_tasks(count: int) -> None:
    await asyncio.gather(*(async_task() for _ in range(count)))


def main() -> None:
    # ---------- 5.1 字节码与 GIL ----------
    section("5.1 解释执行：Python 运行的是什么")
    import dis

    def add(a: int, b: int) -> int:
        return a + b

    print("add 的字节码：")
    dis.dis(add)

    # ---------- 5.2 纯 Python 循环 vs 内置函数 ----------
    section("5.2 纯 Python 循环 vs C 实现的 sum")
    n = 2_000_000
    t_loop = timeit.timeit(
        "total = 0\nfor i in range(n): total += i",
        globals={"n": n},
        number=1,
    )
    t_builtin = timeit.timeit("sum(range(n))", globals={"n": n}, number=1)
    print(f"for 循环:  {t_loop * 1000:8.2f} ms")
    print(f"sum():     {t_builtin * 1000:8.2f} ms")
    print(f"sum 快约 {t_loop / t_builtin:.1f} 倍")
    print("原因：for 循环每轮都在执行 Python 字节码；sum 在 C 层循环")

    # ---------- 5.3 GIL：CPU 密集时多线程不提速 ----------
    section("5.3 GIL：CPU 密集任务，多线程不提速")
    work = 4_000_000
    serial = cpu_task(work * 4)

    t0 = time.perf_counter()
    for _ in range(4):
        cpu_task(work)
    t_serial = time.perf_counter() - t0

    t0 = time.perf_counter()
    threads = [threading.Thread(target=cpu_task, args=(work,)) for _ in range(4)]
    for th in threads:
        th.start()
    for th in threads:
        th.join()
    t_thread = time.perf_counter() - t0

    print(f"串行 4 次:      {t_serial * 1000:7.1f} ms")
    print(f"4 线程并行:     {t_thread * 1000:7.1f} ms")
    print(f"（串行结果校验 {serial}）")
    print("多线程没变快，甚至更慢：GIL 让同一时刻只有一个线程执行字节码")

    # ---------- 5.4 多进程：绕过 GIL ----------
    section("5.4 多进程：绕过 GIL，真正并行")
    t0 = time.perf_counter()
    with mp.Pool(processes=4) as pool:
        pool.map(_mp_worker, [work] * 4)
    t_proc = time.perf_counter() - t0
    print(f"4 进程并行:     {t_proc * 1000:7.1f} ms")
    print(f"比串行快约 {t_serial / t_proc:.2f} 倍（进程间通信有开销，CPU 核越少加速越有限）")

    # ---------- 5.5 IO 密集：多线程有效 ----------
    section("5.5 IO 密集任务：多线程有效，asyncio 更轻")
    count = 5
    t0 = time.perf_counter()
    for _ in range(count):
        io_task()
    t_io_serial = time.perf_counter() - t0

    t0 = time.perf_counter()
    threads = [threading.Thread(target=io_task) for _ in range(count)]
    for th in threads:
        th.start()
    for th in threads:
        th.join()
    t_io_thread = time.perf_counter() - t0

    t0 = time.perf_counter()
    asyncio.run(run_async_tasks(count))
    t_io_async = time.perf_counter() - t0

    print(f"串行 sleep 5×0.2s:  {t_io_serial * 1000:7.1f} ms")
    print(f"5 线程:             {t_io_thread * 1000:7.1f} ms")
    print(f"asyncio:            {t_io_async * 1000:7.1f} ms")
    print("等待时线程会释放 GIL，所以多线程和异步都有效")

    # ---------- 5.6 cProfile 性能剖析 ----------
    section("5.6 cProfile：找出瓶颈函数")
    pr = cProfile.Profile()
    pr.enable()
    cpu_task(200_000)
    sum(range(100_000))
    pr.disable()

    s = io.StringIO()
    pstats.Stats(pr, stream=s).sort_stats("cumulative").print_stats(5)
    print(s.getvalue())

    # ---------- 5.7 字符串拼接 ----------
    section("5.7 字符串拼接：+= vs join")
    parts = [str(i) for i in range(50_000)]

    t0 = time.perf_counter()
    s1 = ""
    for p in parts:
        s1 += p
    t_plus = time.perf_counter() - t0

    t0 = time.perf_counter()
    s2 = "".join(parts)
    t_join = time.perf_counter() - t0

    print(f"+= 拼接:  {t_plus * 1000:7.2f} ms")
    print(f"join:     {t_join * 1000:7.2f} ms")
    print(f"join 快约 {t_plus / max(t_join, 1e-9):.1f} 倍，长度一致: {len(s1) == len(s2)}")

    # ---------- 5.8 内存基础 ----------
    section("5.8 对象与内存基础")
    import sys
    a = 1000
    b = 1000
    print(f"int 对象大小: {sys.getsizeof(a)} 字节")
    print(f"list [1,2,3] 大小: {sys.getsizeof([1, 2, 3])} 字节（只算 list 本身，不含元素）")
    print(f"dict 空表大小: {sys.getsizeof({})} 字节，填 100 项后: {sys.getsizeof({i: i for i in range(100)})} 字节")

    # ---------- 5.9 循环里用推导式 ----------
    section("5.9 列表推导式 vs for + append")
    n = 500_000

    t0 = time.perf_counter()
    out = []
    for i in range(n):
        out.append(i * 2)
    t_append = time.perf_counter() - t0

    t0 = time.perf_counter()
    out2 = [i * 2 for i in range(n)]
    t_comp = time.perf_counter() - t0

    print(f"for+append: {t_append * 1000:7.2f} ms")
    print(f"推导式:     {t_comp * 1000:7.2f} ms")
    print(f"推导式快约 {t_append / max(t_comp, 1e-9):.1f} 倍，结果一致: {out == out2}")

    print("\n第 5 章演示结束")


if __name__ == "__main__":
    main()
