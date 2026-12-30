# 03-range-adaptor-closure — 判定: 支持

**特性**：range_adaptor_closure (user closure object: pipe + composition)（C++23）。**paper**：P2387R3。
**文档**：本地 cppreference cpp/ranges/range_adaptor_closure.html ; ISO [range.adaptor.object]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：let a user unary function object be a range adaptor closure: R | C == C(R), C | D composes。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；cppreference Slice example (designated init, constexpr): sv1/sv2/slice_and_drop static_asserts; runtime composed closure over string_view; views::drop|views::take; __cpp_lib_ranges=201911L ftlc vs 202302L gcc/clang (known #701 FTM)。

**判定：支持**
