# 05-range-reference-traits — 判定: 支持

**特性**：ranges::range_reference_t, range_const_reference_t, range_rvalue_reference_t, range_common_reference_t（C++23）。**paper**：P2278R4。
**文档**：本地 cppreference cpp/ranges/range_reference_t.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：element reference types of a range。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：3-way cc=0 run=0, same stdout md5 f8b0a4b2cfe69541b3c872274d4e4258 "sum=12 rref=1"; static_assert for vector<int>&, vector<string>&, prvalue transform_view (int / int); __cpp_lib_ranges ftlc 201911L (known #701).

**判定：支持**
