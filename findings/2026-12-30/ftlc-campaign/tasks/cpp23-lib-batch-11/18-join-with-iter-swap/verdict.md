# 18-join-with-iter-swap — 判定: 支持

**特性**：iter_swap(join_with_view::iterator, join_with_view::iterator)（C++23）。**paper**：P2441R2。
**文档**：本地 cppreference cpp/ranges/join_with_view/iterator/iter_swap.html ; ISO [range.join.with.iterator]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：ADL-friend CPO: ranges::iter_swap forwards to the inner iterators (swaps underlying elements)。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；swap 'a' (first element) with 'd' across inner ranges, then swap adjacent; both iterators are char& elements; before:ad after:da all=dbc-aef; __cpp_lib_ranges_join_with=202202L all 3。

**判定：支持**
