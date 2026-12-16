# ============================================================
# 第 3 章 · 类与对象
# 运行: python ch03_oop.py
# ============================================================
import sys
import time
from abc import ABC, abstractmethod
from contextlib import contextmanager
from dataclasses import dataclass, field, asdict, FrozenInstanceError


def section(title: str) -> None:
    print(f"\n===== {title} =====")


# ---------- 3.1 基本类 ----------
class Tensor:
    dtype = "float32"

    def __init__(self, data, shape=None):
        self.data = list(data)
        self.shape = shape or (len(self.data),)

    def sum(self):
        return sum(self.data)

    def __repr__(self):
        return f"Tensor(shape={self.shape}, dtype={self.dtype})"

    def __str__(self):
        return f"Tensor{self.shape}"


# ---------- 3.2 property ----------
class Temperature:
    def __init__(self, celsius=0.0):
        self._celsius = 0.0
        self.celsius = celsius

    @property
    def celsius(self):
        return self._celsius

    @celsius.setter
    def celsius(self, value):
        if value < -273.15:
            raise ValueError("低于绝对零度")
        self._celsius = value


# ---------- 3.3 继承 ----------
class Layer:
    def __init__(self, name):
        self.name = name

    def forward(self, x):
        raise NotImplementedError

    def describe(self):
        return f"Layer({self.name})"


class ScaleLayer(Layer):
    def __init__(self, factor):
        super().__init__("scale")
        self.factor = factor

    def forward(self, x):
        return [v * self.factor for v in x]

    def describe(self):
        return f"ScaleLayer(x{self.factor})"


class BiasLayer(Layer):
    def __init__(self, bias):
        super().__init__("bias")
        self.bias = bias

    def forward(self, x):
        return [v + self.bias for v in x]


class BaseKernel(ABC):
    @abstractmethod
    def run(self, x):
        ...


class MyKernel(BaseKernel):
    def run(self, x):
        return x


# ---------- 3.4 dunder ----------
class Dataset:
    def __init__(self, samples):
        self.samples = list(samples)

    def __len__(self):
        return len(self.samples)

    def __getitem__(self, idx):
        return self.samples[idx]

    def __iter__(self):
        for s in self.samples:
            yield s

    def __repr__(self):
        return f"Dataset({self.samples})"


class Vec2:
    def __init__(self, x, y):
        self.x, self.y = x, y

    def __add__(self, other):
        return Vec2(self.x + other.x, self.y + other.y)

    def __eq__(self, other):
        return isinstance(other, Vec2) and self.x == other.x and self.y == other.y

    def __repr__(self):
        return f"Vec2({self.x}, {self.y})"


# ---------- 3.5 __call__ ----------
class Scale:
    def __init__(self, factor):
        self.factor = factor

    def __call__(self, x):
        return x * self.factor

    def forward(self, x):
        return x * self.factor


# ---------- 3.6 dataclass ----------
@dataclass
class LaunchConfig:
    model: str = "qwen2.5-1.5b"
    max_len: int = 2048
    gpu_util: float = 0.85
    eager: bool = True
    tags: list = field(default_factory=list)


@dataclass(frozen=True)
class Point:
    x: int
    y: int


# ---------- 3.8 上下文管理器 ----------
class Timer:
    def __init__(self, name="block"):
        self.name = name

    def __enter__(self):
        self.start = time.perf_counter()
        print(f"[{self.name}] 开始")
        return self

    def __exit__(self, exc_type, exc_val, exc_tb):
        elapsed = time.perf_counter() - self.start
        print(f"[{self.name}] 结束，耗时 {elapsed * 1000:.2f} ms")
        return False


@contextmanager
def timer_ctx(name):
    start = time.perf_counter()
    try:
        yield
    finally:
        print(f"[{name}] {(time.perf_counter() - start) * 1000:.2f} ms")


# ---------- 3.9 slots ----------
class NormalPoint:
    def __init__(self, x, y):
        self.x = x
        self.y = y


class SlottedPoint:
    __slots__ = ("x", "y")

    def __init__(self, x, y):
        self.x = x
        self.y = y


# ---------- 3.7 异常 ----------
def safe_div(a, b):
    try:
        return a / b
    except ZeroDivisionError as e:
        print(f"除零错误: {e}")
        return None
    except TypeError as e:
        print(f"类型错误: {e}")
        return None
    finally:
        print("  无论如何都会执行")


class InferenceError(Exception):
    pass


def main() -> None:
    section("3.1 类的基本形态")
    t = Tensor([1, 2, 3])
    print(t)
    print(repr(t))
    print(t.sum(), t.shape, Tensor.dtype, t.dtype)

    section("3.2 属性与 property")
    temp = Temperature(25)
    print(temp.celsius)
    temp.celsius = 30
    print(temp.celsius)
    try:
        temp.celsius = -300
    except ValueError as e:
        print("拦截:", e)

    section("3.3 继承与多态")
    layers = [ScaleLayer(2.0), BiasLayer(1.0)]
    x = [1.0, 2.0, 3.0]
    for layer in layers:
        x = layer.forward(x)
        print(f"{layer.describe():18} -> {x}")
    print(isinstance(ScaleLayer(2), Layer), isinstance(ScaleLayer(2), BiasLayer))
    print("抽象类子类实例化:", MyKernel().run(5))

    section("3.4 dunder 方法")
    ds = Dataset(["a", "b", "c"])
    print(len(ds), ds[0], ds[-1])
    print(list(ds))
    print(ds)
    print(ds[0:2])
    v = Vec2(1, 2) + Vec2(3, 4)
    print(v, v == Vec2(4, 6))

    section("3.5 __call__")
    s = Scale(3)
    print(s(5), s.forward(5), callable(s), callable(42))

    section("3.6 dataclass")
    cfg = LaunchConfig()
    print(cfg)
    print(cfg == LaunchConfig())
    print(LaunchConfig(model="llama3-8b", max_len=4096).model)
    print(asdict(cfg))
    p = Point(1, 2)
    print(p, hash(p))
    try:
        p.x = 10
    except FrozenInstanceError as e:
        print("frozen 拦截:", type(e).__name__)

    section("3.7 异常处理")
    print(safe_div(10, 2))
    print(safe_div(10, 0))
    print(safe_div(10, "a"))
    try:
        raise InferenceError("OOM: 显存不够")
    except InferenceError as e:
        print("自定义异常:", e)
    try:
        1 / 0
    except Exception as e:
        print("兜底:", type(e).__name__, e)

    section("3.8 with 与上下文管理器")
    with Timer("计算") as _:
        total = sum(i * i for i in range(200000))
        print("  sum =", total)
    try:
        with Timer("会抛异常"):
            raise RuntimeError("boom")
    except RuntimeError as e:
        print("捕获:", e)
    with timer_ctx("列表求和"):
        sum(range(1000000))

    section("3.9 __slots__ 与内存")
    p1 = NormalPoint(1, 2)
    p2 = SlottedPoint(1, 2)
    print("普通对象本体:", sys.getsizeof(p1), "字节 + __dict__:", sys.getsizeof(p1.__dict__), "字节")
    print("slots 对象本体:", sys.getsizeof(p2), "字节（没有 __dict__）")
    p1.z = 3
    print("普通对象可动态加属性:", p1.z)
    try:
        p2.z = 3
    except AttributeError as e:
        print("slots 拦截:", e)

    import tracemalloc
    n = 200000
    tracemalloc.start()
    a = [NormalPoint(i, i) for i in range(n)]
    normal_mem = tracemalloc.get_traced_memory()[0]
    tracemalloc.stop()
    del a

    tracemalloc.start()
    b = [SlottedPoint(i, i) for i in range(n)]
    slot_mem = tracemalloc.get_traced_memory()[0]
    tracemalloc.stop()
    del b
    print(f"{n} 个普通对象: {normal_mem / 1024 / 1024:.1f} MB")
    print(f"{n} 个 slots 对象: {slot_mem / 1024 / 1024:.1f} MB")

    print("\n第 3 章演示结束")


if __name__ == "__main__":
    main()
