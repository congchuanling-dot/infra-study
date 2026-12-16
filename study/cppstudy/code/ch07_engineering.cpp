// ============================================================
// 第 7 章 · 工程与性能
// 编译: g++ -std=c++17 -Wall -Wextra -O2 ch07_engineering.cpp -o ch07.exe
// 建议对比: 用 -O0 / -O2 / -O3 -march=native 各编译一次看差异
// ============================================================
#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <thread>
#include <string>

namespace {

void section(const char* title) {
    std::cout << "\n===== " << title << " =====\n";
}

using Clock = std::chrono::high_resolution_clock;

long long elapsed_ms(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration_cast<std::chrono::milliseconds>(b - a).count();
}

// ---------- AoS vs SoA ----------
struct ParticleAoS {
    float x, y, z;
    float vx, vy, vz;
};

// ---------- 矩阵乘法三个版本 ----------
using Matrix = std::vector<float>;

void matmul_naive(const Matrix& A, const Matrix& B, Matrix& C, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            float sum = 0.0f;
            for (int k = 0; k < n; ++k) {
                sum += A[i * n + k] * B[k * n + j];   // B 按列跳，缓存不友好
            }
            C[i * n + j] = sum;
        }
    }
}

void matmul_ikj(const Matrix& A, const Matrix& B, Matrix& C, int n) {
    std::fill(C.begin(), C.end(), 0.0f);
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            const float a = A[i * n + k];
            for (int j = 0; j < n; ++j) {
                C[i * n + j] += a * B[k * n + j];     // B/C 顺序访问
            }
        }
    }
}

void matmul_blocked(const Matrix& A, const Matrix& B, Matrix& C, int n, int bs) {
    std::fill(C.begin(), C.end(), 0.0f);
    for (int ii = 0; ii < n; ii += bs) {
        for (int kk = 0; kk < n; kk += bs) {
            for (int jj = 0; jj < n; jj += bs) {
                const int ie = std::min(ii + bs, n);
                const int ke = std::min(kk + bs, n);
                const int je = std::min(jj + bs, n);
                for (int i = ii; i < ie; ++i) {
                    for (int k = kk; k < ke; ++k) {
                        const float a = A[i * n + k];
                        for (int j = jj; j < je; ++j) {
                            C[i * n + j] += a * B[k * n + j];
                        }
                    }
                }
            }
        }
    }
}

double max_error(const Matrix& ref, const Matrix& got) {
    double e = 0.0;
    for (std::size_t i = 0; i < ref.size(); ++i) {
        e = std::max(e, static_cast<double>(std::fabs(ref[i] - got[i])));
    }
    return e;
}

}  // namespace

int main() {
    // ---------- 7.7 缓存友好：AoS vs SoA ----------
    section("7.7 AoS vs SoA（同样的算法，不同的内存布局）");
    const int N = 2000000;
    const int STEPS = 50;

    std::vector<ParticleAoS> aos(N, {0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 3.0f});
    std::vector<float> px(N, 0.0f), py(N, 0.0f), pz(N, 0.0f);
    std::vector<float> vx(N, 1.0f), vy(N, 2.0f), vz(N, 3.0f);

    // 测量 1：只读一个字段求和（SoA 的优势场景）
    volatile float keep = 0.0f;
    auto t1 = Clock::now();
    float sum_aos = 0.0f;
    for (int i = 0; i < N; ++i) sum_aos += aos[i].x;
    auto t2 = Clock::now();

    float sum_soa = 0.0f;
    for (int i = 0; i < N; ++i) sum_soa += px[i];
    auto t3 = Clock::now();

    std::cout << "  [只读 1 个字段] AoS: " << elapsed_ms(t1, t2) << " ms\n";
    std::cout << "  [只读 1 个字段] SoA: " << elapsed_ms(t2, t3) << " ms"
              << "   <- AoS 把 24 字节全载入却只用 4 字节\n";

    // 测量 2：读写全部字段（AoS 未必吃亏）
    auto t4 = Clock::now();
    for (int s = 0; s < STEPS; ++s) {
        for (int i = 0; i < N; ++i) {
            aos[i].x += aos[i].vx;
            aos[i].y += aos[i].vy;
            aos[i].z += aos[i].vz;
        }
    }
    auto t5 = Clock::now();

    for (int s = 0; s < STEPS; ++s) {
        for (int i = 0; i < N; ++i) {
            px[i] += vx[i];
            py[i] += vy[i];
            pz[i] += vz[i];
        }
    }
    auto t6 = Clock::now();

    std::cout << "  [读写全部字段]   AoS: " << elapsed_ms(t4, t5) << " ms\n";
    std::cout << "  [读写全部字段]   SoA: " << elapsed_ms(t5, t6) << " ms"
              << "   <- 6 条独立内存流，每步只碰 4 字节\n";
    keep = sum_aos + sum_soa;
    std::cout << "  （结果校验 " << keep << "）\n";
    std::cout << "  结论：两种场景下 SoA 都更快，但相差倍数与 CPU / 数据规模强相关。\n";
    std::cout << "        不要背结论，改改 N 和 STEPS 自己测一次。\n";

    // ---------- 7.8 矩阵乘法优化 ----------
    section("7.8 矩阵乘法：三种实现的性能差距");
    const int n = 512;
    Matrix A(static_cast<std::size_t>(n) * n);
    Matrix B(static_cast<std::size_t>(n) * n);
    for (std::size_t i = 0; i < A.size(); ++i) {
        A[i] = static_cast<float>(i % 7) * 0.1f;
        B[i] = static_cast<float>(i % 11) * 0.1f;
    }

    Matrix C1(A.size()), C2(A.size()), C3(A.size());

    auto m1_t1 = Clock::now();
    matmul_naive(A, B, C1, n);
    auto m1_t2 = Clock::now();

    matmul_ikj(A, B, C2, n);
    auto m2_t2 = Clock::now();

    matmul_blocked(A, B, C3, n, 32);
    auto m3_t2 = Clock::now();

    const long long ms1 = elapsed_ms(m1_t1, m1_t2);
    const long long ms2 = elapsed_ms(m1_t2, m2_t2);
    const long long ms3 = elapsed_ms(m2_t2, m3_t2);

    std::cout << "  naive  (ijk): " << ms1 << " ms\n";
    std::cout << "  ikj        : " << ms2 << " ms\n";
    std::cout << "  blocked(32): " << ms3 << " ms\n";
    std::cout << "  误差 ikj:     " << max_error(C1, C2) << "\n";
    std::cout << "  误差 blocked: " << max_error(C1, C3) << "\n";
    if (ms2 > 0 && ms3 > 0) {
        std::cout << "  加速比: " << static_cast<double>(ms1) / ms2 << "x / "
                  << static_cast<double>(ms1) / ms3 << "x\n";
    }
    std::cout << "  注意：实际数值取决于 CPU 和编译优化等级\n";

    // ---------- 7.8 多线程版本 ----------
    section("7.8 再加多线程（外层 i 切分）");
    const unsigned hw = std::max(1u, std::thread::hardware_concurrency());
    const int threads = static_cast<int>(std::min(hw, 4u));
    std::cout << "  使用线程数: " << threads << "（硬件并发 " << hw << "）\n";

    Matrix C4(A.size(), 0.0f);
    auto mt1 = Clock::now();
    {
        std::vector<std::thread> pool;
        const int chunk = (n + threads - 1) / threads;
        for (int t = 0; t < threads; ++t) {
            const int ib = t * chunk;
            const int ie = std::min(ib + chunk, n);
            if (ib >= ie) break;
            pool.emplace_back([&A, &B, &C4, n, ib, ie]() {
                const int bs = 32;
                for (int ii = ib; ii < ie; ii += bs) {
                    for (int kk = 0; kk < n; kk += bs) {
                        for (int jj = 0; jj < n; jj += bs) {
                            const int i_end = std::min(ii + bs, ie);
                            const int k_end = std::min(kk + bs, n);
                            const int j_end = std::min(jj + bs, n);
                            for (int i = ii; i < i_end; ++i) {
                                for (int k = kk; k < k_end; ++k) {
                                    const float a = A[i * n + k];
                                    for (int j = jj; j < j_end; ++j) {
                                        C4[i * n + j] += a * B[k * n + j];
                                    }
                                }
                            }
                        }
                    }
                }
            });
        }
        for (auto& th : pool) th.join();
    }
    auto mt2 = Clock::now();
    std::cout << "  blocked+threads: " << elapsed_ms(mt1, mt2) << " ms\n";
    std::cout << "  误差: " << max_error(C1, C4) << "\n";

    // ---------- 7.5 优化等级提示 ----------
    section("7.5 关于优化等级");
    std::cout << "  本次运行的编译优化等级会影响上面的所有耗时。\n";
    std::cout << "  建议自己对比：\n";
    std::cout << "    g++ -std=c++17 -O0 ch07_engineering.cpp -o ch07_o0.exe\n";
    std::cout << "    g++ -std=c++17 -O2 ch07_engineering.cpp -o ch07_o2.exe\n";
    std::cout << "    g++ -std=c++17 -O3 -march=native ch07_engineering.cpp -o ch07_o3.exe\n";

    // ---------- 7.6 gdb 提示 ----------
    section("7.6 调试提示");
    std::cout << "  崩溃定位四连：gdb .\\程序.exe  ->  run  ->  bt  ->  frame 0  ->  list\n";
    std::cout << "  必须用 -g -O0 编译，否则看不到行号和变量。\n";

    std::cout << "\n第 7 章演示结束\n";
    return 0;
}
