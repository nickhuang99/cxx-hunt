# 11-enumerate-view — 判定: DIFF

**特性**：views::enumerate / enumerate_view（C++23）。**paper**：P2164R9。
**文档**：本地 cppreference cpp/ranges/enumerate_view.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：(index, value) pairs view。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：main case 3-way cc=0 run=0 same md5 f79b213243eb0a8492c707c6464029d2 "0a 1b 2c | 0:0 1:2 2:4 | 2 99 n=3". DIFF (probe_enumerate_common_range.cpp / min/repro_enumerate_common_range.cpp): enumerate_view over filter_view (non-sized forward base) common_range ftlc=1 vs gcc=clang=0 — per [range.enumerate.view] end() returns sentinel unless forward_range && common_range && sized_range; prelude ranges.hpp:1128-1136 always returns iterator. __cpp_lib_ranges_enumerate=202302L all 3. -> dedup-search.txt, issue-draft.md.

**DIFF 材料**：最小复现（`min/repro_*.cpp` 或 `probe_*.cpp`）、GitHub 查重记录 `dedup-search.txt`、`issue-draft.md`。

**判定：DIFF**
