# 02-cartesian-product-view — 判定: 支持

**特性**：std::ranges::views::cartesian_product / cartesian_product_view (adaptor)（C++23）。**paper**：P2374R4 / P2540R1。
**文档**：本地 cppreference cpp/ranges/cartesian_product_view.html ; ISO [range.cartesian]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：N-fold Cartesian product of ranges as a single view (multi-dimensional iteration)。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；2/3/1-range products, heterogeneous (array/vector/string), indexing it[3], end()-1, rev | reverse, empty range, static_assert range_size_t==unsigned long; __cpp_lib_ranges_cartesian_product=202207L all 3。

**判定：支持**
