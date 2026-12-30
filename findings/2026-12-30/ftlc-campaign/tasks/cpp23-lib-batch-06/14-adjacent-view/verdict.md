# 14-adjacent-view — 判定: 支持

**特性**：views::adjacent / adjacent_view<N>（C++23）。**paper**：P2321R2。
**文档**：本地 cppreference cpp/ranges/adjacent_view.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：tuples of N consecutive elements。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：3-way cc=0 run=0, same stdout md5 d2484c56d753d30cabb6862f0ac55429 "3: 10+20 20+30 30+40 | a3=2 102030 203040 | empty=1 idx1=20,30"; static_assert range_reference_t == tuple<int&,int&>, range_value_t == tuple<int,int>; adjacent<5> over 2 elements empty; probe adjacent<1> OK; __cpp_lib_ranges_zip=202110L all 3.

**判定：支持**
