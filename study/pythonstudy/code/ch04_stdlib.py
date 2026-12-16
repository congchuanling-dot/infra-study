# ============================================================
# 第 4 章 · 工程化
# 运行: python ch04_stdlib.py
# ============================================================
import functools
import itertools
import json
import logging
import time
import argparse
from collections import Counter, defaultdict, namedtuple, deque
from dataclasses import dataclass
from pathlib import Path
from typing import Callable, Iterable, Optional, TypedDict, Union


def section(title: str) -> None:
    print(f"\n===== {title} =====")


# ---------- 4.4 装饰器 ----------
def log_calls(func):
    @functools.wraps(func)
    def wrapper(*args, **kwargs):
        print(f"调用 {func.__name__}({args}, {kwargs})")
        result = func(*args, **kwargs)
        print(f"  -> 返回 {result}")
        return result

    return wrapper


@log_calls
def add(a, b):
    """两数相加"""
    return a + b


@functools.lru_cache(maxsize=None)
def fib(n):
    return n if n < 2 else fib(n - 1) + fib(n - 2)


# ---------- 4.5 类型注解 ----------
def typed_apply(fn: Callable[[int], int], x: int) -> int:
    return fn(x)


class Request(TypedDict):
    prompt: str
    max_tokens: int


@dataclass
class Config:
    model: str = "qwen2.5-1.5b"
    max_len: int = 2048
    tags: list = None  # 简单演示；正式用 field(default_factory=list)


def main() -> None:
    # ---------- 4.3 __main__ 与 argparse ----------
    section("4.3 __main__ 与 argparse")
    print("当前模块名 __name__ =", __name__)
    p = argparse.ArgumentParser()
    p.add_argument("--model", default="qwen2.5-1.5b")
    p.add_argument("--max-len", type=int, default=2048)
    args = p.parse_args([])          # 传空列表：避免被外部参数干扰
    print("args.model =", args.model, " args.max_len =", args.max_len)

    # ---------- 4.4 装饰器 ----------
    section("4.4 装饰器")
    add(1, 2)
    print("函数名还是:", add.__name__)
    print("文档还在:", add.__doc__)
    print("fib(60) =", fib(60))
    print("缓存信息:", fib.cache_info())

    def repeat(times):
        def decorator(func):
            @functools.wraps(func)
            def wrapper(*args, **kwargs):
                for _ in range(times):
                    result = func(*args, **kwargs)
                return result

            return wrapper

        return decorator

    @repeat(3)
    def say():
        return "hi"

    print("带参装饰器:", say())

    # ---------- 4.5 类型注解 ----------
    section("4.5 类型注解")
    print(typed_apply(lambda x: x * 2, 21))
    req: Request = {"prompt": "hi", "max_tokens": 128}
    print(req)
    cfg = Config()
    print(cfg)

    # ---------- 4.6 pathlib 与 json ----------
    section("4.6 pathlib 与 json")
    cwd = Path.cwd()
    print("当前目录:", cwd)
    data_dir = cwd / "data" / "train.txt"
    print("路径:", data_dir)
    print("文件名:", data_dir.name, " 后缀:", data_dir.suffix, " 父目录:", data_dir.parent.name)
    print("存在吗:", data_dir.exists())

    tmp = cwd / "_pathlib_demo.tmp"
    tmp.write_text("hello\n世界\n", encoding="utf-8")
    print("读到:", tmp.read_text(encoding="utf-8").splitlines())
    print("py 文件数:", len(list(cwd.glob("*.py"))))
    tmp.unlink()

    data = {
        "model": "qwen2.5-1.5b",
        "max_len": 2048,
        "eager": True,
        "tags": ["lora", "eval"],
        "meta": None,
    }
    s = json.dumps(data, ensure_ascii=False)
    print("dumps:", s)
    print(json.dumps(data, indent=2, ensure_ascii=False))
    obj = json.loads(s)
    print("loads:", obj["model"], obj["tags"])

    jp = cwd / "_json_demo.json"
    jp.write_text(json.dumps(data, indent=2, ensure_ascii=False), encoding="utf-8")
    loaded = json.loads(jp.read_text(encoding="utf-8"))
    print("从文件读回:", loaded["max_len"])
    jp.unlink()

    # ---------- 4.7 collections 与 itertools ----------
    section("4.7 collections")
    c = Counter("abracadabra")
    print(c.most_common(3))
    print("c['a'] =", c["a"], " c['z'] =", c["z"])

    groups = defaultdict(list)
    for word in ["apple", "avocado", "banana", "blueberry"]:
        groups[word[0]].append(word)
    print(dict(groups))

    counts = defaultdict(int)
    for ch in "hello":
        counts[ch] += 1
    print(dict(counts))

    Point = namedtuple("Point", ["x", "y"])
    pt = Point(3, 4)
    print(pt.x, pt.y, pt[0], pt)

    dq = deque([1, 2, 3], maxlen=3)
    dq.append(4)
    print(dq)
    dq.appendleft(0)
    print(dq)

    section("4.7 itertools")
    for i in itertools.count(10, step=5):
        if i > 25:
            break
        print(i, end=" ")
    print()
    print(list(itertools.product([1, 2], ["a", "b"])))
    print(list(itertools.permutations([1, 2, 3], 2)))
    print(list(itertools.combinations([1, 2, 3], 2)))
    print(list(itertools.chain([1, 2], [3, 4], [5])))

    data_g = [("a", 1), ("a", 2), ("b", 3), ("b", 4)]
    for key, group in itertools.groupby(data_g, key=lambda t: t[0]):
        print(key, list(group))

    print(list(itertools.islice(itertools.count(), 5)))

    # ---------- 4.8 logging ----------
    section("4.8 logging")
    logging.basicConfig(
        level=logging.INFO,
        format="%(asctime)s [%(levelname)s] %(name)s: %(message)s",
        datefmt="%H:%M:%S",
    )
    logger = logging.getLogger("ch04")
    logger.debug("这条不会显示")
    logger.info("服务启动")
    logger.warning("显存使用率偏高")
    try:
        1 / 0
    except ZeroDivisionError:
        logger.exception("捕获异常")

    print("\n第 4 章演示结束")


if __name__ == "__main__":
    main()
