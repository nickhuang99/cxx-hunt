# p2502r2-std-generator — 判定: 支持

**特性**：P2502R2「std::generator: synchronous coroutine generator for ranges」+ P2787R0（C++23）
**为什么引入**：提供标准库的同步协程生成器 `std::generator<T>`（range），把 `co_yield` 与 ranges 体系打通（无需手写 promise_type），供 lazy 序列/递归遍历。cppreference `coroutine/generator.html`，[coro.generator]，feature_test `__cpp_lib_generator 202207L`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`std::generator<int> fib(5)` 输出 `0 1 1 2 3`，`std::generator<const int&> refs(vector<int>&)` 输出 `45`；三方 cc=0、run_rc=0、输出 `0 1 1 2 3 45` 逐字节相同（md5 aa42b8262e91521108f7befd030543c3）。

FTM 探针：ftlc **未定义** `__cpp_lib_generator`，gcc=202207L、clang=202207L → 属已知 #701（`<version>` 43 个宏缺失，open），不新开 issue。
**判定：支持**（功能三方一致；宏缺失记 #701）。
