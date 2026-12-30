# 01-assume_aligned — std::assume_aligned

- **判定**：**DIFF**（case.cpp 三方一致；负向探针 assume_aligned_nonpow2.cpp 三方不一 → 已归 **known #1300**，不重报）
- **页面/规范**：cppreference 本地 `memory/assume_aligned.html`（`constexpr T* assume_aligned(T* ptr);` since C++20）；规范：ISO C++20 [ptr.align]；提案 P1007R3
- **为什么引入**：把「这段内存至少按 N 对齐」告知优化器；N 必须是 2 的幂（Mandates），返回同一指针、不抛（[ptr.align]/5-8）；典型用途是给手工对齐缓冲区 / 自定义 allocator 的 hot loop 提供对齐保证。
- **用例**（`case.cpp`）：alignas(64) 缓冲区 → `<64>` 返回同一指针且地址 64 对齐、noexcept、decltype 为 `int*`、const 重载保持 `const int*`、读回元素值、`__cpp_lib_assume_aligned=201811L`（三方同）。
- **实测**：case.cpp 三方 cc=0 run=0 md5 5f91fbdd5c659ab393655353b2ec5bf7 一致（`same=1 align64=1 val=3|const=1 cv=1|ftm=201811|`）。
- **备注**：**额外探针 `assume_aligned_nonpow2.cpp`（DIFF，已归 known #1300，不重报）**：`std::assume_aligned<3>(&x)` 违反 [ptr.align]/5（N 非 2 的幂，gcc/clang 各报 static assertion failed: has_single_bit），ftlc cc=0 且跑出 `1`——`src/rt/prelude/memory.hpp:901` 只是 `return p;` 无任何校验。这与既有 open issue **#1300**「C++20: std::assume_aligned accepts a non-power-of-two N (missing Mandates check, [ptr.align])」（2026-12-30 04:03Z nickhuang99，GitHub API 现查命中）同一缺陷，归并不重报。主判 **支持**（正常路径三方一致）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
