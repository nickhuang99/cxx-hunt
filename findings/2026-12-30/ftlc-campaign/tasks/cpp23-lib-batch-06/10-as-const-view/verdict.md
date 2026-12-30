# 10-as-const-view — 判定: 支持

**特性**：views::as_const / as_const_view（C++23）。**paper**：P2278R4。
**文档**：本地 cppreference cpp/ranges/as_const_view.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：view a range as const without copying。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：3-way cc=0 run=0, same stdout md5 a9819bb50703d9ac603255be0b1a4d94 "sum=6 s=a n=3"; static_assert range_reference_t == const int&, constant_range on as_const / const vector / span; __cpp_lib_ranges_as_const=202311L all 3.

**判定：支持**
