# 01-from-range — 判定: 支持

**特性**：std::from_range / std::from_range_t（C++23）。**paper**：P1206R7。
**文档**：本地 cppreference cpp/ranges/from_range.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：range constructor tag for containers。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：3-way cc=0 run=0, same stdout md5 871d6d693089bb272e4f12f04b1f62a2 "4 2 4 abc 1 1 4 30"; vector/string from_range with filter/transform views, empty range, from_range_t{}; probes: list/deque/set/map from_range 3-way identical "3 3 3 2 4 abcd"; __cpp_lib_containers_ranges UNDEF in ftlc vs 202202L gcc/clang (known #701).

**判定：支持**
