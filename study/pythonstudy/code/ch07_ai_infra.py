# ============================================================
# 第 7 章 · 衔接 AI Infra
# 本文件不依赖 torch，用 NumPy 演示「训练闭环」的数学本质；
# 文中的 PyTorch 版本在页面里，需要先在 WSL2 装 torch。
# 运行: python ch07_ai_infra.py
# ============================================================
import numpy as np


def section(title: str) -> None:
    print(f"\n===== {title} =====")


def main() -> None:
    section("7.1 用 NumPy 手写一个最小训练闭环")
    # 目标：拟合 y = 3x + 2
    rng = np.random.default_rng(0)
    x = rng.uniform(-1, 1, size=(64, 1))
    y = 3.0 * x + 2.0 + rng.normal(scale=0.1, size=(64, 1))

    # 参数初始化
    w = 0.0
    b = 0.0
    lr = 0.1

    print("开始训练（y = wx + b）")
    for step in range(1, 101):
        # 前向
        y_pred = w * x + b
        # 损失：MSE
        loss = ((y_pred - y) ** 2).mean()
        # 手动反向传播：dL/dw = 2*mean((y_pred-y)*x)，dL/db = 2*mean(y_pred-y)
        dw = 2 * ((y_pred - y) * x).mean()
        db = 2 * (y_pred - y).mean()
        # 更新
        w -= lr * dw
        b -= lr * db

        if step in (1, 10, 50, 100):
            print(f"  step {step:3d}: loss={loss:.4f}  w={w:.3f}  b={b:.3f}")

    print(f"最终参数: w={w:.3f}（真实 3.0），b={b:.3f}（真实 2.0）")

    section("7.2 自回归采样：从概率到 token")
    # 模拟模型输出的 logits -> softmax -> 采样
    logits = np.array([1.2, 0.4, -0.1, 2.0, 0.3])
    def softmax(v):
        e = np.exp(v - v.max())
        return e / e.sum()

    probs = softmax(logits)
    print("logits:", logits)
    print("probs :", np.round(probs, 4))

    rng = np.random.default_rng(42)
    sampled = rng.choice(len(logits), size=8, p=probs)   # 按概率采样 8 次
    print("采样结果:", sampled)
    print("greedy（取最大）:", int(np.argmax(logits)))

    section("7.3 TopK / TopP 采样（LLM 解码的核心）")
    def top_k_filter(logits_, k):
        idx = np.argsort(logits_)[-k:]
        mask = np.full_like(logits_, -np.inf, dtype=float)
        mask[idx] = logits_[idx]
        return mask

    def top_p_filter(logits_, p):
        order = np.argsort(logits_)[::-1]
        sorted_logits = logits_[order]
        sorted_probs = softmax(sorted_logits)
        cum = np.cumsum(sorted_probs)
        cutoff = cum > p
        cutoff[0] = False
        filtered = logits_.copy()
        filtered[order[cutoff]] = -np.inf
        return filtered

    print("原始 probs:", np.round(softmax(logits), 4))
    print("top_k=2 probs:", np.round(softmax(top_k_filter(logits, 2)), 4))
    print("top_p=0.8 probs:", np.round(softmax(top_p_filter(logits, 0.8)), 4))

    section("7.4 KV Cache 的直觉（为什么推理越来越快）")
    # 分解 attention 计算：没有缓存时每一步都要重算全部 K；有缓存只算新 token
    T_ctx = 1024
    D = 64
    q = rng.normal(size=(D,))
    K = rng.normal(size=(T_ctx, D))

    without_cache = K @ q                  # 1024 次点积
    with_cache = np.concatenate([K[:-1], K[-1:]], axis=0) @ q   # 实际上只增量算最后一行
    print(f"无缓存：每步计算 {T_ctx} 个点积")
    print(f"有缓存：每步只算 1 个新 token，然后拼接历史 K/V")
    print("（vLLM 的 PagedAttention 就是把这个 K/V 存成分页的显存块）")
    print("结果长度校验:", without_cache.shape, with_cache.shape)

    section("7.5 推理服务指标：TTFT / TPOT / 吞吐")
    # 用时间戳模拟一次生成
    t_start = 0.000
    first_token = 0.120        # 首 token 时间
    total_tokens = 20
    total_time = first_token + (total_tokens - 1) * 0.015

    ttft = first_token
    tpot = (total_time - first_token) / (total_tokens - 1)
    throughput = total_tokens / total_time

    print(f"TTFT  = {ttft * 1000:.0f} ms（首个 token 延迟，用户感知的“响应速度”）")
    print(f"TPOT  = {tpot * 1000:.1f} ms/token（之后每个 token 的间隔）")
    print(f"吞吐  = {throughput:.1f} tokens/s")
    print("面试/评测时这三个指标要比单说'多快'准确得多")

    section("7.6 你的下一步")
    print("1) 在 WSL2 里建 venv，装 torch + transformers（CPU 版即可）")
    print("2) 跑通页面里的最小线性回归训练闭环（PyTorch 版）")
    print("3) 用 FastAPI 起一个 /generate 接口，返回模型输出")
    print("4) 用 vLLM 起服务，用 Python 客户端调用，测 TTFT/TPOT")
    print("5) 回到你的 TeamServe 项目，把这些拼起来")

    print("\n第 7 章演示结束")


if __name__ == "__main__":
    main()
