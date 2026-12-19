# cppref 第二轮 5 例 × 8 编译器 矩阵（2026-12-20）

文件：`cppref-new-examples-2026-12-20-matrix-batch2.tsv`（5 例 × 8 编译器，`-std=c++20 -fsyntax-only` 实测）。
40 格：39 rc=0，1 格 rc=1。

## 那 1 格 rc=1
- 格子：`suspend_never_example.cpp` × clang13.0.1，报错 `libstdc++-11 <coroutine>: the coroutine header requires -fcoroutines`。
- 根因与 suspend_always 相同（实测 `-dM -E`）：clang13 不定义 `__cpp_impl_coroutine`（clang17 定义为 201902L）；`-fcoroutines`/`-fcoroutines-ts`/`-std=c++2b` 均无效。同文件在 clang17/22/23 与 GCC 11/14/15/16 全 rc=0。
- 不改例子迎合，如实记 rc=1。

## 口径
clang 列统一加 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11`。
