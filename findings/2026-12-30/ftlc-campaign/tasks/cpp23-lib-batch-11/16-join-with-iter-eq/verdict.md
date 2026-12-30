# 16-join-with-iter-eq — 判定: 支持

**特性**：operator==(join_with_view::iterator, join_with_view::iterator)（C++23）。**paper**：P2441R2。
**文档**：本地 cppreference cpp/ranges/join_with_view/iterator/operator_cmp.html ; ISO [range.join.with.iterator]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：hidden-friend iterator equality: outer_it_ == y.outer_it_ && inner_it_ == y.inner_it_ (ADL only)。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；eq/neq before and after ++, ranges::next == incremented, full scan n=8 over "ab-cd-ef", begin()!=end(); __cpp_lib_ranges_join_with=202202L all 3。

**判定：支持**
