# cppref 新 5 例 × 8 编译器 矩阵（2026-12-20）

文件：`cppref-new-examples-2026-12-20-matrix.tsv`（5 例 × 8 编译器，`-std=c++20 -fsyntax-only` 实测）。
共 40 格：39 格 rc=0，**1 格 rc=1**。

## 那 1 格 rc=1 是环境互斥，不是例子错误（实测根因）

- 格子：`suspend_always_example.cpp` × **clang13.0.1**。
- 报错：`/usr/include/c++/11/coroutine:334:2: error: "the coroutine header requires -fcoroutines"`。
- 根因：libstdc++-11 的 `<coroutine>` 用 `#if __cpp_impl_coroutine` 守卫，而 clang 13.0.1 只定义 `__cpp_coroutines`（TS）**不定义 `__cpp_impl_coroutine`**（实测 `-dM -E`：clang13=0, clang17=`201902L`）。
- 尝试过的开关全无效：`-fcoroutines`（clang13 报 unknown argument）、`-fcoroutines-ts`、`-std=c++2b` 均同错；`-Xclang -fcoroutines` 不改变宏。
- 结论：clang13 与 libstdc++-11 的 `<coroutine>` 互斥（clang13 自身 clang 未定义该宏）；同一文件在 clang17/22/23 与 GCC 11/14/15/16 全 rc=0。记 rc=1 如实，不改写成 0。

## 其他口径
- clang 列统一加 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11`（本机无 libstdc++-12 头，不加会假失败）。
